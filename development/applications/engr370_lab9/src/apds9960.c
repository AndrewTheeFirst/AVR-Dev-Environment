#include "apds9960_register_map.h"
#include "apds9960.h"
#include "twi/avr_twi.h"
#include <stdlib.h>

static int _verify_device_id(void){
    uint8_t device_id;
    twi_read(ADXL9960_ADDR, ID, &device_id);
    return EXPECTED_ID != device_id;
}

int init_apds9960(void){
    if (_verify_device_id()){
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

void configure_proximity(struct proximity_config prox_cfg){
    uint8_t reg;

    twi_read(ADXL9960_ADDR, PPULSE, &reg);
    if (prox_cfg.pulse_width < 4){
        reg |= (prox_cfg.pulse_width << PULSE__PPLEN);
    }
    if (prox_cfg.pulse_count < 64){
        reg |= (prox_cfg.pulse_width << PULSE__PPULSE);
    }
    twi_write(ADXL9960_ADDR, PPULSE, reg);

    twi_read(ADXL9960_ADDR, CONTROL, &reg);
    if (prox_cfg.gain < 4){
        reg |= (prox_cfg.gain << CONTROL__PGAIN);
    }
    if (prox_cfg.drive_strength < 4){
        reg |= (prox_cfg.drive_strength << CONTROL__LDRIVE);
    }
    twi_write(ADXL9960_ADDR, CONTROL, reg);

    twi_read(ADXL9960_ADDR, CONFIG2, &reg);
    if (prox_cfg.current_boost < 4){
        reg |= (prox_cfg.current_boost << CONFIG2__LEDBOOST);
    }
    twi_write(ADXL9960_ADDR, CONFIG2, reg);
}

int enable_proximity(void){
    uint8_t reg;
    if (twi_read(ADXL9960_ADDR, ENABLE, &reg) < 0){
        // handle error
        return EXIT_FAILURE;
    }
    reg |= (1 << ENABLE__PON) | (1 << ENABLE__PEN); // Ensure device is powered on, Enable Proximity
    if (twi_write(ADXL9960_ADDR, ENABLE, reg) < 0){
        // handle error
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

int get_proximity_adc(void){
    uint8_t adc;
    twi_read(ADXL9960_ADDR, PDATA, &adc);
    return adc;
}