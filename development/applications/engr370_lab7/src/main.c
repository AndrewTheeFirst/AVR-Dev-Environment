#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#define COIL_ORG (1 << PIN0)
#define COIL_YEL (1 << PIN1)
#define COIL_PIN (1 << PIN2)
#define COIL_BLU (1 << PIN3)

#define NUM_STEPS 8

#define COILS_STEP1 (COIL_ORG)
#define COILS_STEP2 ((COIL_ORG) | (COIL_YEL))
#define COILS_STEP3 (COIL_YEL)
#define COILS_STEP4 ((COIL_YEL) | (COIL_PIN))
#define COILS_STEP5 ((COIL_PIN))
#define COILS_STEP6 ((COIL_PIN) | (COIL_BLU))
#define COILS_STEP7 (COIL_BLU)
#define COILS_STEP8 ((COIL_BLU) | (COIL_ORG))

#define DISABLE_COILS PORTB  &= (~(COIL_ORG | COIL_YEL | COIL_PIN | COIL_BLU))
#define SET_COIL_STEP(coil_step) PORTB = coil_step;

#define BUTTON1_PRESSED (~PINC & (1 << PINC0))
#define BUTTON2_PRESSED (~PINC & (1 << PINC1))
#define BUTTON3_PRESSED (~PINC & (1 << PINC2))

#define PART_1 1
#define PART_2 0
#define PART_3 0

const uint8_t coil_steps[] = {
    COILS_STEP1,
    COILS_STEP2,
    COILS_STEP3,
    COILS_STEP4,
    COILS_STEP5,
    COILS_STEP6,
    COILS_STEP7,
    COILS_STEP8
};

enum spin_state{
    SPIN_CLOCKWISE          = 1,
    SPIN_COUTNER_CLOCKWISE  = -1,
    SPIN_STOPPED            = 0
};

volatile enum spin_state spin = SPIN_STOPPED;

void setup_timer(void){
    TCCR0A  = (1 << WGM01);     // CTC Mode
    OCR0A   = 124;              // 16Mhz / (256 * (124 + 1)) -> 500Hz -> 2ms
    TIMSK0  = (1 << OCIE0A);    // Enable Compare Match A
    TCCR0B  = (1 << CS02);      // Clock Div = 256, Start Timer
}

void setup_buttons(void){
    DDRC   &= ~((1 << DDC0) | (1 << DDC1)   | (1 << DDC2));     // Set BUTTONS as INPUT 
    PORTC  |= (1 << PORTC0) | (1 << PORTC1) | (1 << PORTC2);    // Enable Pull-ups

    PCMSK1  = (1 << PCINT8) | (1 << PCINT9) | (1 << PCINT10);   // Enable Pin Interrupts
    PCICR   = (1 << PCIE1);                                     // Enable Port Interrupt
    sei();                                                      // Enable Interrupts
}

void setup_coils(void){
    DDRB |= COIL_ORG | COIL_YEL | COIL_PIN | COIL_BLU;  // Set as OUTPUT
    DISABLE_COILS;                                      // Set Coils Low
}

void spin_coil(enum spin_state spin){
    static uint8_t current_coil_step = 0;
    if (!spin){
        DISABLE_COILS;
        return;
    }
    SET_COIL_STEP(coil_steps[current_coil_step]);
    current_coil_step = (current_coil_step + spin) & (NUM_STEPS - 1);
}

#define NUM_SPINS 200

int main(void){
    setup_buttons();
    setup_coils();
#if PART_3
    setup_timer();
#endif
    while (1){
#if PART_1
        if (spin != SPIN_STOPPED){
            for (uint8_t i = 0; i < NUM_SPINS; i++){
                spin_coil(spin);
                _delay_ms(2);
            }
            DISABLE_COILS; // Disable coils when idle
            spin = SPIN_STOPPED;
        }
#elif PART_2
        spin_coil(spin);
        _delay_ms(2);
#endif
    }
    return 0;
}

ISR(PCINT1_vect){
    if (BUTTON1_PRESSED)        spin = SPIN_CLOCKWISE;
    else if (BUTTON2_PRESSED)   spin = SPIN_COUTNER_CLOCKWISE;
    else if (BUTTON3_PRESSED)   spin = SPIN_STOPPED;
    return;
}

ISR(TIMER0_COMPA_vect){
    spin_coil(spin);
}