#define F_CPU 16000000UL

#include <avr/io.h>
#include "serial.h"
#include "util/delay.h"
#include <stdlib.h>
#include <string.h>

#define ZERO_CALIBRATION_T_OS 267

#define TEMPERATURE
// #define VOLTMETER_0
// #define VOLTMETER_1

#if defined(VOLTMETER_0) || defined(VOLTMETER_1)
    #define SETUP enable_voltmeter
    #define PRINT print_voltage
#else
    #define SETUP enable_temperature_sensor
    #define PRINT print_temperature
#endif

void enable_temperature_sensor(void){
    // ADC Channel 8 (Temperature), Internal 1.1V Reference
    ADMUX = (0b1000 << MUX0) | (1 << REFS0) | (1 << REFS1); 

    // Trigger Source = Free running mode
    ADCSRB = 0;

    // Enable ADC, Start Conversions, Auto Trigger, Clock Div 128 -> 125kHz
    ADCSRA = (1 << ADEN) | (1 << ADSC) | (1 << ADATE) | (1 << ADPS0) | (1 << ADPS1) | (1 << ADPS2);
}

int16_t _get_temperature(void){
    int16_t temp_in_c = (ADC - ZERO_CALIBRATION_T_OS); // (((ADCH << 8) | ADCL) - T_OS) / k
    return temp_in_c * 9 / 5 + 32;
}

void print_temperature(void){
    printf("Temperature=%d*C", _get_temperature());
}

void _setup_adc_timer(void){
    // 16,000,000 Hz / (1024 * (1 + 3124)) = 5 Hz = 0.2ms, 16-bit Timer/Counter1 Required
    OCR1A = 3124;
    TCCR1B = (1 << WGM12) | (1 << CS12) | (1 << CS10); // CTC, ClkDiv=1024
}

void enable_voltmeter(void){
    // ADC Channel 3 (PC3), AVcc Reference (~5V)
    ADMUX = (0b0011 << MUX0) | (1 << REFS0);
#ifdef VOLTMETER_0
    // Trigger Source = Free running mode
    ADCSRB = 0;
#elif defined(VOLTMETER_1)
    // Trigger Source = Timer/Counter1 Compare Match B
    ADCSRB = (1 << ADTS2) | (1 << ADTS0);
    _setup_adc_timer();
#endif
    // Enable ADC, Start Conversions, Auto Trigger, Clock Div 128 -> 125kHz
    ADCSRA = (1 << ADEN) | (1 << ADSC) | (1 << ADATE) | (1 << ADPS0) | (1 << ADPS1) | (1 << ADPS2);
}

float _get_voltage(void){
    return (float)(ADC * 5) / 1024;
}

void print_voltage(void){
    char buf[16];
    float voltage = _get_voltage();
    memset(buf, 0, sizeof(buf));
    printf("Voltage=%sV\n", dtostrf(voltage, 5, 3, buf));
}

int main(void){
    SETUP();
    while (1){
        PRINT();
        _delay_ms(200);
    }
    return 0;
}