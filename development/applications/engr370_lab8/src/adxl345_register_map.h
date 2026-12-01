#define DEVID 0x00              // Device ID
// 0x01 - 0x1C : Reserved - do not access
#define THRESH_TAP      0x1D    // Tap threshold
#define OFSX            0x1E    // X-axis offset
#define OFSY            0x1F    // Y-axis offset
#define OFSZ            0x20    // Z-axis offset
#define DUR             0x21    // Tap duration
#define Latent          0x22    // Tap latency
#define Window          0x23    // Tap window
#define THRESH_ACT      0x24    // Activity threshold
#define THRESH_INACT    0x25    // Inactivity threshold
#define TIME_INACT      0x26    // Inactivity time
#define ACT_INACT_CTL   0x27    // Axis enable control for activity and inactivity detection
#define THRESH_FF       0x28    // Free-fall threshold
#define TIME_FF         0x29    // Free-fall time
#define TAP_AXES        0x2A    // Axis control for single tap/double tap
#define ACT_TAP_STATUS  0x2B    // Source of single tap/double tap
#define BW_RATE         0x2C    // Data rate and power mode control
#define POWER_CTL       0x2D    // Power-saving features control
#define INT_ENABLE      0x2E    // Interrupt enable control
#define INT_MAP         0x2F    // Interrupt mapping control
#define INT_SOURCE      0x30    // Source of interrupts
#define DATA_FORMAT     0x31    // Data format control
#define DATAX0          0x32    // X-Axis Data 0
#define DATAX1          0x33    // X-Axis Data 1
#define DATAY0          0x34    // Y-Axis Data 0
#define DATAY1          0x35    // Y-Axis Data 1
#define DATAZ0          0x36    // Z-Axis Data 0
#define DATAZ1          0x37    // Z-Axis Data 1
#define FIFO_CTL        0x38    // FIFO control
#define FIFO_STATUS     0x39    // FIFO status

#define D0 0
#define D1 1
#define D2 2
#define D3 3
#define D4 4
#define D5 5
#define D6 6
#define D7 7

#define MEASURE     D3
#define FULL_RES    D3
#define SINGLE_TAP  D6
#define DOUBLE_TAP  D5
#define TAP_X       D2
#define TAP_Y       D1
#define TAP_Z       D0

#define EXPECTED_DEVID 0b11100101