#include <stdint.h>

struct proximity_config{
    // pulse
    uint8_t pulse_count;
    uint8_t pulse_width;
    // control
    uint8_t gain;
    uint8_t drive_strength;
    // config2
    uint8_t current_boost;
};

int init_apds9960(void);

void configure_proximity(struct proximity_config prox_cfg);
int enable_proximity(void);
int get_proximity_adc(void);