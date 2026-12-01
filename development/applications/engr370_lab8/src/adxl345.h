#ifndef _ADXL345_H
#define _ADXL345_H

#include <stdint.h>

#define DEVID 0x00              // Device ID
// 0x01 - 0x1C : Reserved - do not access
#define THRESH_TAP      0x1D    // Tap threshold
#define OFSX            0x1E    // X-axis offset
#define OFSY            0x1F    // Y-axis offset
#define OFSZ            0x20    // Z-axis offset
#define DUR             0x21    // Tap duration
#define Latent          0x22    // Tap latency
#define Window          0x23    // Tap window
#define THRESH_ACT      0x24    // Activity threshold
#define THRESH_INACT    0x25    // Inactivity threshold
#define TIME_INACT      0x26    // Inactivity time
#define ACT_INACT_CTL   0x27    // Axis enable control for activity and inactivity detection
#define THRESH_FF       0x28    // Free-fall threshold
#define TIME_FF         0x29    // Free-fall time
#define TAP_AXES        0x2A    // Axis control for single tap/double tap
#define ACT_TAP_STATUS  0x2B    // Source of single tap/double tap
#define BW_RATE         0x2C    // Data rate and power mode control
#define POWER_CTL       0x2D    // Power-saving features control
#define INT_ENABLE      0x2E    // Interrupt enable control
#define INT_MAP         0x2F    // Interrupt mapping control
#define INT_SOURCE      0x30    // Source of interrupts
#define DATA_FORMAT     0x31    // Data format control
#define DATAX0          0x32    // X-Axis Data 0
#define DATAX1          0x33    // X-Axis Data 1
#define DATAY0          0x34    // Y-Axis Data 0
#define DATAY1          0x35    // Y-Axis Data 1
#define DATAZ0          0x36    // Z-Axis Data 0
#define DATAZ1          0x37    // Z-Axis Data 1
#define FIFO_CTL        0x38    // FIFO control
#define FIFO_STATUS     0x39    // FIFO status

#define D0 0
#define D1 1
#define D2 2
#define D3 3
#define D4 4
#define D5 5
#define D6 6
#define D7 7

#define EXPECTED_DEVID 0b11100101

struct adxl345_context{
    bool measurement_enabled;
    int16_t x;
    int16_t y;
    int16_t z;
    bool single_tap_enabled;
    bool double_tap_enabled;
};

struct tap_detection_config{
    uint8_t tap_threshold;
    uint8_t duration;
    uint8_t latency;
    uint8_t window;
    uint8_t activity_threshold
};

extern struct adxl345_context adxl345_ctx;

int init_adxl(void);

void enable_measurement(void);
void disable_measurement(void);

void update_adxl345_context(void);

// Tap configuration should be called before enabling single / double tap.
void configure_tap(struct tap_detection_config tap_cfg);

void enable_single_tap(void);
void disable_single_tap(void);

void enable_double_tap(void);
void disable_double_tap(void);

void clear_interrupts(void);

#endif // _ADXL345_H