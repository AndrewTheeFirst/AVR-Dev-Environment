#include "adxl345.h"
#include "stdlib.h"
#include "spi/avr_spi.h"
#include <avr/interrupt.h>

#define READ (1 << 7)       // Set to Read, Clear to Write
#define WRITE 0             // Set to Read, Clear to Write
#define MULTI_B (1 << 6)    // Set for Successive Read / Write 

#define MEASURE     D3
#define FULL_RES    D3
#define SINGLE_TAP  D6
#define DOUBLE_TAP  D5
#define TAP_X       D2
#define TAP_Y       D1
#define TAP_Z       D0

struct adxl345_context adxl345_ctx;

static int _verify_device_id(void){
    uint8_t device_id;
    spi_read(DEVID | READ, &device_id);
    return EXPECTED_DEVID != device_id;
}

int init_adxl(void){
    enable_spi(SPI_MODE_3);
    if (_verify_device_id()){
        return EXIT_FAILURE;
    }
    adxl345_ctx.measurement_enabled = false;
    adxl345_ctx.single_tap_enabled = false;
    adxl345_ctx.double_tap_enabled = false;
    return EXIT_SUCCESS;
}

void enable_measurement(void){
    uint8_t reg;
    // Enable Full Resolution
    spi_read(DATA_FORMAT | READ, &reg);
    reg |= (1 << FULL_RES);
    spi_write(DATA_FORMAT | WRITE, reg);

    // Enable Axis Measurements
    spi_read(POWER_CTL | READ, &reg);
    reg |= (1 << MEASURE);
    spi_write(POWER_CTL | WRITE, reg);
    adxl345_ctx.measurement_enabled = true;
}

void disable_measurement(void){
    uint8_t data;
    spi_read(POWER_CTL | READ, &data);
    data &= ~(1 << D3); // Clear Measure Bit
    spi_write(POWER_CTL | WRITE, data);
    adxl345_ctx.measurement_enabled = false;
}

void update_adxl345_context(void){
    uint8_t data;
    spi_read_no_cs_release(DATAX0 | READ | MULTI_B, &data);
    adxl345_ctx.x = data;
    spi_read_no_reg_cs_release(&data);
    adxl345_ctx.x |= (uint16_t)data << 8;

    spi_read_no_reg_cs_release(&data);
    adxl345_ctx.y = data;
    spi_read_no_reg_cs_release(&data);
    adxl345_ctx.y |= (uint16_t)data << 8;

    spi_read_no_reg_cs_release(&data);
    adxl345_ctx.z = data;
    spi_read_no_reg_cs_release(&data);
    adxl345_ctx.z |= (uint16_t)data << 8;

    spi_cs_release();
}

void configure_tap(struct tap_detection_config tap_cfg){
    spi_write(THRESH_TAP | WRITE, tap_cfg.tap_threshold);
    spi_write(DUR | WRITE, tap_cfg.duration);
    spi_write(Latent | WRITE, tap_cfg.latency);
    spi_write(Window | WRITE, tap_cfg.window);
    spi_write(THRESH_ACT | WRITE, tap_cfg.activity_threshold);
}

void enable_single_tap(void){
    uint8_t reg;
    // Send interrupt to INT1 PIN
    spi_read(INT_MAP | READ, &reg);
    reg &= ~(1 << SINGLE_TAP); 
    spi_write(INT_MAP | WRITE, reg);

    // Trigger INT0 on Rising Edge
    EICRA |= (1 << ISC01) | (1 << ISC00);
    // Enable AVR INT0 Interrupt
    EIMSK |= (1 << INT0);

    // Enable Single Tap Interrupts
    spi_write(TAP_AXES | WRITE, (1 << TAP_X) | (1 << TAP_Y) | (1 << TAP_Z));
    spi_read(INT_ENABLE | READ, &reg);
    reg |= (1 << SINGLE_TAP);
    spi_write(INT_ENABLE | WRITE, reg);
    adxl345_ctx.single_tap_enabled = true;
}

void disable_single_tap(void){
    uint8_t reg;
    // Enable Single Tap Interrupts
    spi_read(INT_ENABLE | READ, &reg);
    reg &= ~(1 << SINGLE_TAP);
    spi_write(INT_ENABLE | WRITE, reg);
    adxl345_ctx.single_tap_enabled = false;

    // Disable AVR INT0 Interrupt
    EIMSK &= ~(1 << INT0);
}

void enable_double_tap(void){
    uint8_t reg;
    // Send interrupt to INT2 PIN
    spi_read(INT_MAP | READ, &reg);
    reg |= (1 << DOUBLE_TAP); 
    spi_write(INT_MAP | WRITE, reg);

    // Trigger INT1 on Rising Edge
    EICRA |= (1 << ISC11) | (1 << ISC10);
    // Enable AVR INT1 Interrupt
    EIMSK |= (1 << INT1);

    // Enable Double Tap Interrupts
    spi_write(TAP_AXES | WRITE, (1 << TAP_X) | (1 << TAP_Y) | (1 << TAP_Z));
    spi_read(INT_ENABLE | READ, &reg);
    reg |= (1 << DOUBLE_TAP);
    spi_write(INT_ENABLE | WRITE, reg);
    adxl345_ctx.double_tap_enabled = true;
}

void disable_double_tap(void){
    uint8_t reg;
    // Enable Double Tap Interrupts
    spi_read(INT_ENABLE | READ, &reg);
    reg &= ~(1 << DOUBLE_TAP);
    spi_write(INT_ENABLE | WRITE, reg);
    adxl345_ctx.double_tap_enabled = false;

    // Disable AVR INT1 Interrupt
    EIMSK &= ~(1 << INT1);
}

void clear_interrupts(void){
    uint8_t reg;
    spi_read(INT_SOURCE | READ, &reg);
}

