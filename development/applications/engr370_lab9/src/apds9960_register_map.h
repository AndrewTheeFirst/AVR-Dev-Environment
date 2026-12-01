#define ADXL9960_ADDR   0x39

// Register Map

#define ENABLE          0x80 // R/W     Enable states and interrupts                    RESET_VAL=0x00
#define ATIME           0x81 // R/W     ADC integration time                            RESET_VAL=0xFF
#define WTIME           0x83 // R/W     Wait time (non-gesture)                         RESET_VAL=0xFF
#define AILTL           0x84 // R/W     ALS interrupt low threshold low byte            RESET_VAL=--
#define AILTH           0x85 // R/W     ALS interrupt low threshold high byte           RESET_VAL=--
#define AIHTL           0x86 // R/W     ALS interrupt high threshold low byte           RESET_VAL=0x00
#define AIHTH           0x87 // R/W     ALS interrupt high threshold high byte          RESET_VAL=0x00
#define PILT            0x89 // R/W     Proximity interrupt low threshold               RESET_VAL=0x00
#define PIHT            0x8B // R/W     Proximity interrupt high threshold              RESET_VAL=0x00
#define PERS            0x8C // R/W     Interrupt persistence filters (non-gesture)     RESET_VAL=0x00
#define CONFIG1         0x8D // R/W     Configuration register one                      RESET_VAL=0x40
#define PPULSE          0x8E // R/W     Proximity pulse count and length                RESET_VAL=0x40
#define CONTROL         0x8F // R/W     Gain control                                    RESET_VAL=0x00
#define CONFIG2         0x90 // R/W     Configuration register two                      RESET_VAL=0x01
#define ID              0x92 // R       Device ID                                       RESET_VAL=ID
#define STATUS          0x93 // R       Device status                                   RESET_VAL=0x00
#define CDATAL          0x94 // R       Low byte of clear channel data                  RESET_VAL=0x00
#define CDATAH          0x95 // R       High byte of clear channel data                 RESET_VAL=0x00
#define RDATAL          0x96 // R       Low byte of red channel data                    RESET_VAL=0x00
#define RDATAH          0x97 // R       High byte of red channel data                   RESET_VAL=0x00
#define GDATAL          0x98 // R       Low byte of green channel data                  RESET_VAL=0x00
#define GDATAH          0x99 // R       High byte of green channel data                 RESET_VAL=0x00
#define BDATAL          0x9A // R       Low byte of blue channel data                   RESET_VAL=0x00
#define BDATAH          0x9B // R       High byte of blue channel data                  RESET_VAL=0x00
#define PDATA           0x9C // R       Proximity data                                  RESET_VAL=0x00
#define POFFSET_UR      0x9D // R/W     Proximity offset for UP and RIGHT photodiodes   RESET_VAL=0x00
#define POFFSET_DL      0x9E // R/W     Proximity offset for DOWN and LEFT photodiodes  RESET_VAL=0x00
#define CONFIG3         0x9F // R/W     Configuration register three                    RESET_VAL=0x00
#define GPENTH          0xA0 // R/W     Gesture proximity enter threshold               RESET_VAL=0x00
#define GEXTH           0xA1 // R/W     Gesture exit threshold                          RESET_VAL=0x00
#define GCONF1          0xA2 // R/W     Gesture configuration one                       RESET_VAL=0x00
#define GCONF2          0xA3 // R/W     Gesture configuration two                       RESET_VAL=0x00
#define GOFFSET_U       0xA4 // R/W     Gesture UP offset register                      RESET_VAL=0x00
#define GOFFSET_D       0xA5 // R/W     Gesture DOWN offset register                    RESET_VAL=0x00
#define GOFFSET_L       0xA7 // R/W     Gesture LEFT offset register                    RESET_VAL=0x00
#define GOFFSET_R       0xA9 // R/W     Gesture RIGHT offset register                   RESET_VAL=0x00
#define GPULSE          0xA6 // R/W     Gesture pulse count and length                  RESET_VAL=0x40
#define GCONF3          0xAA // R/W     Gesture configuration three                     RESET_VAL=0x00
#define GCONF4          0xAB // R/W     Gesture configuration four                      RESET_VAL=0x00
#define GFLVL           0xAE // R       Gesture FIFO level                              RESET_VAL=0x00
#define GSTATUS         0xAF // R       Gesture status                                  RESET_VAL=0x00
#define IFORCE          0xE4 // W (1)   Force interrupt                                 RESET_VAL=0x00
#define PICLEAR         0xE5 // W (1)   Proximity interrupt clear                       RESET_VAL=0x00
#define CICLEAR         0xE6 // W (1)   ALS clear channel interrupt clear               RESET_VAL=0x00
#define AICLEAR         0xE7 // W (1)   All non-gesture interrupts clear                RESET_VAL=0x00
#define GFIFO_U         0xFC // R       Gesture FIFO UP value                           RESET_VAL=0x00
#define GFIFO_D         0xFD // R       Gesture FIFO DOWN value                         RESET_VAL=0x00
#define GFIFO_L         0xFE // R       Gesture FIFO LEFT value                         RESET_VAL=0x00
#define GFIFO_R         0xFF // R       Gesture FIFO RIGHT value                        RESET_VAL=0x00

#define EXPECTED_ID     0xAB // Part number identification: APDS-9960

// Proximity Control Subset

#define ENABLE__PON         0
#define ENABLE__PEN         2
#define ENABLE__PIEN        5

#define PULSE__PPULSE       0
#define PULSE__PPLEN        6

#define CONTROL__PGAIN      2
#define CONTROL__LDRIVE     6

#define CONFIG2__PSIEN      7
#define CONFIG2__LEDBOOST   4