#define I2C_SDA = 33;
#define I2C_SCL = 22;

// ---------------------------
// WiFi Configuration
// ---------------------------
#define AP_SSID "OpenChess"
#define AP_PASSWORD "chess123"
#define AP_PORT 80

// Your WiFi Network Credentials (can also be set via web interface)
#define SECRET_SSID "YOUR ROUTER SSID"
#define SECRET_PASS "YOUR ROUTER PASSWORD"

// Pin mapping
#define LED_PIN -1

// Shift Register (74HC595) Pins

// Pin 10 (SRCLR') 5V = don't clear the register
// Pin 13 (OE') GND = always enabled
// Pin 11 (SRCLK) GPIO = Shift Register Clock
#define SR_CLK_PIN -1
// Pin 12 (RCLK) GPIO = Latch Clock
#define SR_LATCH_PIN -1
// Pin 14 (SER) GPIO = Serial data input
#define SR_SER_DATA_PIN -1

#define ROW_PIN_0 -1
#define ROW_PIN_1 -1
#define ROW_PIN_2 -1
#define ROW_PIN_3 -1
#define ROW_PIN_4 -1
#define ROW_PIN_5 -1
#define ROW_PIN_6 -1
#define ROW_PIN_7 -1

#define TOUCH_PIN -1