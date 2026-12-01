#ifndef _AVR_SPI_H
#define _AVR_SPI_H

#include <stdint.h>
#include <avr/io.h>

#define SPI_SUCCESS 0
#define SPI_FAILURE 1

#define SPI_PORT    PORTB
#define SPI_DDR     DDRB

#define CS      (1 << PIN1)
#define MOSI    (1 << PIN3)
#define MISO    (1 << PIN4)
#define SCK     (1 << PIN5)



enum spi_mode{
    SPI_MODE_0 = 0,
    SPI_MODE_1 = (1 << CPHA),
    SPI_MODE_2 = (1 << CPOL),
    SPI_MODE_3 = (1 << CPOL) | (1 << CPHA)
};

void enable_spi(enum spi_mode mode);

// NOTE: required read byte for particular chip MUST be included to succeed
int spi_read(uint8_t raddr, uint8_t *data);

// Requires manual CS release
int spi_read_no_cs_release(uint8_t raddr, uint8_t *data);

int spi_read_no_reg_cs_release(uint8_t *data);

void spi_cs_release(void);

// NOTE: required write byte for particular chip MUST be included to succeed
int spi_write(uint8_t waddr, uint8_t data);
#endif // _AVR_SPI_H