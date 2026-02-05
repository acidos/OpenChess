#include <Arduino.h>

// ---------------------------
// 5V Setup with Level Shifter
// ---------------------------
// ESP32 (3.3V) pins -> Level Shifter LV -> Level Shifter HV -> 74HC595 (5V)
//
// Wiring Checklist:
// 1. 74HC595 VCC (Pin 16) -> 5V
// 2. 74HC595 SRCLR/MR (Pin 10) -> 5V (CRITICAL! Do not use 3.3V here)
// 3. 74HC595 OE (Pin 13) -> GND
// 4. Level Shifter HV -> 5V
// 5. Level Shifter LV -> 3.3V
// 6. GNDs -> All Common

#define SR_CLK_PIN 19       
#define SR_LATCH_PIN 21     
#define SR_SER_DATA_PIN 23  

// Pattern: Walking bit to detect ghosting
const uint8_t dataArray[] = {
    0b00000001, 
    0b00000010,
//    0b00000100, 
//    0b00001000
}; 

const int dataArrayLength = sizeof(dataArray) / sizeof(dataArray[0]);

// Optimized for MOSFET Level Shifters
// These shifters have a "slow" rise time due to pull-up resistors.
// We must hold the signal longer to ensure it reaches 5V.
void levelShifterShiftOut(uint8_t data) {
    digitalWrite(SR_LATCH_PIN, LOW);
    delayMicroseconds(20); 

    // MSBFIRST loop
    for (int i = 7; i >= 0; i--) {
        // 1. Prepare Clock LOW
        digitalWrite(SR_CLK_PIN, LOW);
        delayMicroseconds(100); // Wait for line to fully discharge to 0V
        
        // 2. Set Data
        int val = (data & (1 << i)) ? HIGH : LOW;
        digitalWrite(SR_SER_DATA_PIN, val);
        delayMicroseconds(100); // Wait for Data to stabilize through shifter

        // 3. Pulse Clock HIGH
        digitalWrite(SR_CLK_PIN, HIGH);
        delayMicroseconds(100); // CRITICAL: Wait for resistor to pull line to 5V
        
        // 4. Drop Clock LOW
        digitalWrite(SR_CLK_PIN, LOW);
    }

    // Latch Output
    digitalWrite(SR_LATCH_PIN, HIGH);
    delayMicroseconds(50);
    digitalWrite(SR_LATCH_PIN, LOW);
}

void setup2() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("ESP32 5V Level Shifter Mode");

    pinMode(SR_SER_DATA_PIN, OUTPUT);
    pinMode(SR_CLK_PIN, OUTPUT);
    pinMode(SR_LATCH_PIN, OUTPUT);

    // Initial States
    digitalWrite(SR_LATCH_PIN, LOW);
    digitalWrite(SR_CLK_PIN, LOW);
    digitalWrite(SR_SER_DATA_PIN, LOW);
    
    levelShifterShiftOut(0x00);
}

void loop2() {
    for (int i = 0; i < dataArrayLength; i++) {
        levelShifterShiftOut(dataArray[i]);
        delay(500); 
    }
}