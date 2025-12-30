# ESP32 Logitech Shifter Bluetooth Adapter

Convert your Logitech G27/G29/G920 racing wheel shifter into a standalone Bluetooth HID gamepad that works with PC racing games - no wheel required!

## Features

- ✅ Standalone Bluetooth connectivity - use your shifter without the Logitech wheel
- ✅ All 7 gears supported (1-6 + Reverse)
- ✅ Both shifter buttons functional
- ✅ Acts as a standard HID gamepad - compatible with most racing games
- ✅ Low latency wireless connection
- ✅ Easy to build with common components

## What You Need

### Hardware
- ESP32 DevKit board (any variant with Bluetooth)
- Logitech G27, G29, or G920 shifter
- DB9 male connector (to connect to shifter's DB9 port)
- Jumper wires
- USB cable for power (or use a battery pack)

### Software
- [PlatformIO](https://platformio.org/) (recommended) or Arduino IDE
- This repository

## How It Works

The Logitech shifter uses a DB9 connector with digital pins that create binary patterns for each gear position, plus two buttons. The ESP32 reads these signals and translates them into Bluetooth HID gamepad button presses that your PC recognizes as a game controller.

**Gear Mapping:**
- Gears 1-6 → Gamepad Buttons 1-6
- Reverse → Gamepad Button 7
- Red Button → Gamepad Button 8
- Black Button → Gamepad Button 9

## Setup Instructions

### 1. Wiring

See [WIRING.md](WIRING.md) for detailed wiring instructions and diagrams.

### 2. Software Installation

#### Using PlatformIO (Recommended)

```bash
# Clone this repository
git clone https://github.com/yourusername/esp32-logitech-shifter.git
cd esp32-logitech-shifter

# Open in PlatformIO (VS Code)
# Or build and upload from command line:
pio run --target upload
pio device monitor
```

#### Using Arduino IDE

1. Install the ESP32 board support in Arduino IDE
2. Install the `ESP32-BLE-Gamepad` library from Library Manager
3. Open `src/main.cpp` in Arduino IDE
4. Select your ESP32 board and port
5. Click Upload

### 3. Configuration

Edit [include/config.h](include/config.h) if you need to change:
- Pin assignments
- Bluetooth device name
- Gear detection thresholds
- Debounce settings

### 4. Pairing with PC

1. Upload the code to your ESP32
2. Power on the ESP32
3. On your PC, go to Bluetooth settings
4. Look for "Logitech Shifter BT" and pair
5. The device will appear as a game controller in Windows

### 5. Game Configuration

In your racing game:
1. Go to controller settings
2. Map the shifter buttons to gear changes
3. You can use sequential mode (buttons 8/9 for up/down) or H-pattern mode (buttons 1-7)

## Supported Games

This adapter works with any PC game that supports standard HID gamepads, including:
- Assetto Corsa / Assetto Corsa Competizione
- iRacing
- BeamNG.drive
- Euro Truck Simulator 2 / American Truck Simulator
- Dirt Rally / Dirt Rally 2.0
- Project Cars 2
- F1 series
- And many more!

## Troubleshooting

**Shifter not detected:**
- Check all wiring connections
- Verify pin assignments in config.h match your wiring
- Check Serial Monitor for debug output

**Wrong gears detected:**
- Adjust the binary patterns in the `readShifterPosition()` function
- Check that data pins are properly pulled up
- Verify DB9 pinout matches your shifter model

**Bluetooth won't connect:**
- Ensure ESP32 has power
- Check that Bluetooth is enabled on your PC
- Try removing and re-pairing the device
- Check Serial Monitor for connection status

**Lag or missed inputs:**
- Reduce the delay in the main loop
- Adjust DEBOUNCE_DELAY in config.h
- Ensure ESP32 is close to PC (within 10m)

## Pin Configuration

Default pin assignments (can be changed in config.h):

| Shifter Signal | ESP32 Pin | Description |
|----------------|-----------|-------------|
| Data 1 | GPIO 13 | Gear detection bit 1 |
| Data 2 | GPIO 12 | Gear detection bit 2 |
| Data 3 | GPIO 14 | Gear detection bit 3 |
| Data 4 | GPIO 27 | Gear detection bit 4 |
| Button 1 | GPIO 26 | Red button |
| Button 2 | GPIO 25 | Black button |
| Shifter X | GPIO 33 | X-axis position (analog) |
| Shifter Y | GPIO 32 | Y-axis position (analog) |

## License

MIT License - feel free to modify and use for your own projects!

## Contributing

Pull requests welcome! If you have improvements or support for additional shifters, please contribute.

## Credits

Built with:
- [ESP32-BLE-Gamepad](https://github.com/lemmingDev/ESP32-BLE-Gamepad) library
- [PlatformIO](https://platformio.org/)

## Support

If you encounter issues:
1. Check the troubleshooting section above
2. Review the Serial Monitor output
3. Open an issue on GitHub with details

Happy shifting! 🏎️
