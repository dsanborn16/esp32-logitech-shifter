/*
 * ESP32 Logitech Shifter Bluetooth Adapter
 * 
 * Converts a Logitech G27/G29/G920 shifter into a standalone Bluetooth HID gamepad
 * that can be used in racing games without requiring the Logitech wheel.
 * 
 * The shifter connects via DB9 connector and the ESP32 reads the gear positions
 * and buttons, then transmits them as a Bluetooth gamepad to the PC.
 */

#include <Arduino.h>
#include <BleGamepad.h>
#include "config.h"

BleGamepad bleGamepad(BT_DEVICE_NAME, BT_DEVICE_MANUFACTURER, BT_BATTERY_LEVEL);

// Current gear state
int currentGear = 0;  // 0 = Neutral, 1-6 = Gears, -1 = Reverse
int lastGear = -99;   // Track last gear to detect changes

// Button states
bool button1State = false;
bool button2State = false;
bool lastButton1State = false;
bool lastButton2State = false;

// Timing for debouncing
unsigned long lastDebounceTime = 0;

// Function to read the shifter position from the DB9 connector
int readShifterPosition() {
  // Read the 4 data pins (these form a binary pattern for gear detection)
  bool d1 = digitalRead(PIN_DATA_1);
  bool d2 = digitalRead(PIN_DATA_2);
  bool d3 = digitalRead(PIN_DATA_3);
  bool d4 = digitalRead(PIN_DATA_4);
  
  // Read analog positions for X and Y axes
  int xPos = analogRead(PIN_SHIFTER_X);
  int yPos = analogRead(PIN_SHIFTER_Y);
  
  // Logitech shifter binary patterns for gear detection
  // Pattern: D4 D3 D2 D1
  int pattern = (d4 << 3) | (d3 << 2) | (d2 << 1) | d1;
  
  // Check if in neutral (center position)
  if (xPos > NEUTRAL_THRESHOLD_MIN && xPos < NEUTRAL_THRESHOLD_MAX &&
      yPos > NEUTRAL_THRESHOLD_MIN && yPos < NEUTRAL_THRESHOLD_MAX) {
    return 0; // Neutral
  }
  
  // Detect gear based on binary pattern and position
  // These patterns are specific to the Logitech shifter wiring
  switch(pattern) {
    case 0b0001: return 1;  // 1st gear
    case 0b0010: return 2;  // 2nd gear
    case 0b0100: return 3;  // 3rd gear
    case 0b0011: return 4;  // 4th gear
    case 0b0101: return 5;  // 5th gear
    case 0b0110: return 6;  // 6th gear
    case 0b1000: return -1; // Reverse
    default: return 0;      // Neutral/Unknown
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 Logitech Shifter Bluetooth Adapter");
  Serial.println("Starting...");
  
  // Configure data pins as inputs with pull-up resistors
  pinMode(PIN_DATA_1, INPUT_PULLUP);
  pinMode(PIN_DATA_2, INPUT_PULLUP);
  pinMode(PIN_DATA_3, INPUT_PULLUP);
  pinMode(PIN_DATA_4, INPUT_PULLUP);
  
  // Configure button pins
  pinMode(PIN_BUTTON_1, INPUT_PULLUP);
  pinMode(PIN_BUTTON_2, INPUT_PULLUP);
  
  // Configure analog pins for shifter position
  pinMode(PIN_SHIFTER_X, INPUT);
  pinMode(PIN_SHIFTER_Y, INPUT);
  
  // Start BLE Gamepad
  bleGamepad.begin();
  Serial.println("Bluetooth gamepad started");
  Serial.println("Waiting for connection...");
}

void loop() {
  if (bleGamepad.isConnected()) {
    // Read current states
    int gear = readShifterPosition();
    button1State = !digitalRead(PIN_BUTTON_1);  // Inverted because of pullup
    button2State = !digitalRead(PIN_BUTTON_2);
    
    // Debounce gear changes
    if (gear != lastGear) {
      unsigned long currentTime = millis();
      if (currentTime - lastDebounceTime > DEBOUNCE_DELAY) {
        lastDebounceTime = currentTime;
        currentGear = gear;
        
        // Map gears to gamepad buttons (buttons 1-7)
        // Button 1 = 1st gear, Button 2 = 2nd gear, etc.
        // Button 7 = Reverse
        for (int i = 1; i <= 6; i++) {
          bleGamepad.release(i);
        }
        bleGamepad.release(7); // Reverse button
        
        if (currentGear > 0 && currentGear <= 6) {
          bleGamepad.press(currentGear);
          Serial.printf("Gear: %d\n", currentGear);
        } else if (currentGear == -1) {
          bleGamepad.press(7);
          Serial.println("Gear: R");
        } else {
          Serial.println("Gear: N");
        }
        
        lastGear = currentGear;
      }
    }
    
    // Handle shifter buttons (mapped to buttons 8 and 9)
    if (button1State != lastButton1State) {
      if (button1State) {
        bleGamepad.press(8);
        Serial.println("Button 1 pressed");
      } else {
        bleGamepad.release(8);
      }
      lastButton1State = button1State;
    }
    
    if (button2State != lastButton2State) {
      if (button2State) {
        bleGamepad.press(9);
        Serial.println("Button 2 pressed");
      } else {
        bleGamepad.release(9);
      }
      lastButton2State = button2State;
    }
    
  } else {
    // Not connected - blink status or wait
    delay(500);
    Serial.println("Waiting for Bluetooth connection...");
  }
  
  delay(10);  // Small delay for stability
}
