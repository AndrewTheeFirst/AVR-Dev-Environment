#define F_CPU 16000000UL

#include <avr/io.h>
#include <stdlib.h>
#include "apds9960.h"
#include "serial.h"

int main(void){
    init_apds9960();
    configure_proximity((struct proximity_config)
        {
            .current_boost  = 0,
            .drive_strength = 0,
            .gain           = 2,
            .pulse_count    = 7,
            .pulse_width    = 1,
        }
    );
    enable_proximity();
    while(1){
        printf("APDS9960 ADC: %d\n", get_proximity_adc());
    }
    return EXIT_SUCCESS;
}