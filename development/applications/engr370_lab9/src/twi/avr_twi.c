#define F_CPU 16000000UL

#include "avr_twi.h"
#include <avr/io.h>
#include "util/twi.h"

#define TWI_BEGIN_TRANSMISSION ((1 << TWINT) | (1 << TWEN))
#define TWI_SEND_START()  TWCR = TWI_BEGIN_TRANSMISSION | (1 << TWSTA)
#define TWI_SEND_STOP()   TWCR = TWI_BEGIN_TRANSMISSION | (1 << TWSTO)
#define TWI_SPIN_WAIT() do {} while ((TWCR & (1 << TWINT)) == 0)

// Spin wait for Status
// Check Status
// Return on error
#define TWI_SPIN_AND_EXPECT_STATUS(status, error_code)  \
    do {                                                \
        TWI_SPIN_WAIT();                                \      
        if (TW_STATUS != status){                       \
            TWI_SEND_STOP();                            \
            return ( error_code );                      \
        }                                               \
    }                                                   \
    while(0)

#define TWI_WRITE_ADDR(addr)    (((addr) << 1) | TW_WRITE)
#define TWI_READ_ADDR(addr)     (((addr) << 1) | TW_READ)

int twi_read(uint8_t dev_addr, uint8_t dev_data_reg_addr, uint8_t *dev_data){
    /* 
    First writes a register addressq    
    Then writes an i2c transaction that reads the data
    */
    TWI_SEND_START(); // Send start condition, begin transmission
    TWI_SPIN_AND_EXPECT_STATUS(TW_START, -1);

    TWDR = TWI_WRITE_ADDR(dev_addr); // Send the address of device to be written
    TWCR = TWI_BEGIN_TRANSMISSION;
    TWI_SPIN_AND_EXPECT_STATUS(TW_MT_SLA_ACK, -2);

    TWDR = dev_data_reg_addr;       // Send address of the data register
    TWCR = TWI_BEGIN_TRANSMISSION;  // Begin transmission
    TWI_SPIN_AND_EXPECT_STATUS(TW_MT_DATA_ACK, -3);

    TWCR = TWI_BEGIN_TRANSMISSION | (1 << TWSTA); // Send a repeated start condition
    TWI_SPIN_AND_EXPECT_STATUS(TW_REP_START, -4);

    TWDR = TWI_READ_ADDR(dev_addr); // Send the address of device + Read bit
    TWCR = TWI_BEGIN_TRANSMISSION;  // Begin transmission
    TWI_SPIN_AND_EXPECT_STATUS(TW_MR_SLA_ACK, -5);

    // Receive data and NAK the peripheral (dont send anything else)
    TWCR = TWI_BEGIN_TRANSMISSION;
    TWI_SPIN_AND_EXPECT_STATUS(TW_MR_DATA_NACK, -6);

    *dev_data = TWDR;
    TWI_SEND_STOP(); // Send STOP condition (and pray it worked)
    return 0;
}

int twi_write(uint8_t dev_addr, uint8_t dev_data_reg_addr, uint8_t dev_data){
    TWI_SEND_START(); // Send start condition, begin transmission
    TWI_SPIN_AND_EXPECT_STATUS(TW_START, -1);

    TWDR = TWI_WRITE_ADDR(dev_addr);    // Send the address of device to be written
    TWCR = TWI_BEGIN_TRANSMISSION;      // Begin transmission
    TWI_SPIN_AND_EXPECT_STATUS(TW_MT_SLA_ACK, -2);

    TWDR = dev_data_reg_addr;       // Send address of the data register
    TWCR = TWI_BEGIN_TRANSMISSION;  // Begin transmission
    TWI_SPIN_AND_EXPECT_STATUS(TW_MT_DATA_ACK, -3);

    TWCR = dev_data; // Send data
    TWI_SPIN_WAIT();
    TWI_SPIN_AND_EXPECT_STATUS(TW_MR_DATA_ACK, -4);

    TWI_SEND_STOP(); // Send STOP condition
    return 0;
}