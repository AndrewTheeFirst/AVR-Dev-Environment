#include <stdint.h>
#include <avr/io.h>
#include "avr_spi.h"

#define ACQUIRE_CS SPI_PORT &= ~CS
#define RELEASE_CS SPI_PORT |= CS
#define SPI_FINSH_TRSMSN do {} while (!(SPSR & (1 << SPIF)))

void enable_spi(enum spi_mode mode){
    SPCR = (1 << SPE) | (1 << MSTR) | mode;
    SPI_DDR |= MOSI | CS | SCK;
    SPI_DDR &= ~MISO;
    RELEASE_CS;
}

// NOTE: required read byte for particular chip MUST be included to succeed
int spi_read(uint8_t raddr, uint8_t *data){
    ACQUIRE_CS;
    SPDR = raddr;
    SPI_FINSH_TRSMSN;
    SPDR = 0;
    SPI_FINSH_TRSMSN;
    *data = SPDR;
    RELEASE_CS;
    return SPI_SUCCESS;
}

int spi_read_no_cs_release(uint8_t raddr, uint8_t *data){
    ACQUIRE_CS;
    SPDR = raddr;
    SPI_FINSH_TRSMSN;
    SPDR = 0;
    SPI_FINSH_TRSMSN;
    *data = SPDR;
    return SPI_SUCCESS;
}

int spi_read_no_reg_cs_release(uint8_t *data){
    ACQUIRE_CS;
    SPDR = 0;
    SPI_FINSH_TRSMSN;
    *data = SPDR;
    return SPI_SUCCESS;
}

void spi_cs_release(void){
    RELEASE_CS;
}

// NOTE: required write byte for particular chip MUST be included to succeed
int spi_write(uint8_t waddr, uint8_t data){
    ACQUIRE_CS;
    SPDR = waddr;
    SPI_FINSH_TRSMSN;
    SPDR = data;
    SPI_FINSH_TRSMSN;
    RELEASE_CS;
    return SPI_SUCCESS;
}