#ifndef CONFIG_H
#define CONFIG_H

// Logitech G27/G29 Shifter Pin Configuration
// The shifter has 8 signal pins + ground

// Data pins (shifter position detection)
#define PIN_DATA_1    GPIO_NUM_13  // D1
#define PIN_DATA_2    GPIO_NUM_12  // D2
#define PIN_DATA_3    GPIO_NUM_14  // D3
#define PIN_DATA_4    GPIO_NUM_27  // D4

// Button pins
#define PIN_BUTTON_1  GPIO_NUM_26  // Red button
#define PIN_BUTTON_2  GPIO_NUM_25  // Black button

// Shifter control pins
#define PIN_SHIFTER_X GPIO_NUM_33  // Shifter X axis (left-right)
#define PIN_SHIFTER_Y GPIO_NUM_32  // Shifter Y axis (forward-back)

// Bluetooth Device Configuration
#define BT_DEVICE_NAME "Logitech Shifter BT"
#define BT_DEVICE_MANUFACTURER "DIY ESP32"
#define BT_BATTERY_LEVEL 100

// Gear detection thresholds (analog values)
#define NEUTRAL_THRESHOLD_MIN 1800
#define NEUTRAL_THRESHOLD_MAX 2200

// Debounce settings
#define DEBOUNCE_DELAY 50  // milliseconds

#endif
