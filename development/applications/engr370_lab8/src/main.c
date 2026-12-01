#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "adxl345.h"
#include "stdlib.h"
#include "serial.h"

extern struct adxl345_context adxl345_ctx;

int main(void){
    if (init_adxl()){
        printf("Verify Device ID Failed.\n");
        return EXIT_FAILURE;
    }
    configure_tap((struct tap_detection_config)
        {
            .tap_threshold = 0x30,
            .duration = 0x10,
            .latency = 0x20,
            .window = 0x80,
            .activity_threshold = 0x30
        }
    );
    sei();
    enable_single_tap();
    enable_double_tap();
    enable_measurement();
    while(1){
        update_adxl345_context();
        printf("ACC <x, y, x> : <%d, %d, %d>",
            adxl345_ctx.x,
            adxl345_ctx.y,
            adxl345_ctx.z
        );
        _delay_ms(250);
    }
    return EXIT_SUCCESS;
}

ISR(INT0_vect){
    printf("Single Tap Detected\n");
    clear_interrupts();
}

ISR(INT1_vect){
    printf("Double Tap Detected\n");
    clear_interrupts();
}