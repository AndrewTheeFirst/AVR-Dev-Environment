#ifndef _AVR_TWI_H
#define _AVR_TWI_H 

#include <stdint.h>

int twi_read(uint8_t dev_addr, uint8_t dev_data_reg_addr, uint8_t *dev_data);

int twi_write(uint8_t dev_addr, uint8_t dev_data_reg_addr, uint8_t dev_data);

#endif