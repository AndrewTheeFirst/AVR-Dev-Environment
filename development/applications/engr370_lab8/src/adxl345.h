#ifndef _ADXL345_H
#define _ADXL345_H

#include <stdint.h>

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