# Wiring Guide: Logitech Shifter to ESP32

## DB9 Connector Pinout

The Logitech G27/G29/G920 shifter uses a DB9 (9-pin D-subminiature) connector. Here's the pinout:

```
DB9 Male Connector (looking at pins):
     5 4 3 2 1
      9 8 7 6

Pin 1: Data 1 (D1)
Pin 2: Data 2 (D2)
Pin 3: Data 3 (D3)
Pin 4: Data 4 (D4)
Pin 5: Not used
Pin 6: Ground (GND)
Pin 7: Red Button
Pin 8: Black Button
Pin 9: +5V Power (optional, not used in this project)
```

## ESP32 Connection Diagram

### Required Connections

| Shifter DB9 Pin | Wire Color* | ESP32 Pin | Notes |
|-----------------|-------------|-----------|-------|
| Pin 1 (D1) | White | GPIO 13 | Data bit 1 |
| Pin 2 (D2) | Blue | GPIO 12 | Data bit 2 |
| Pin 3 (D3) | Green | GPIO 14 | Data bit 3 |
| Pin 4 (D4) | Yellow | GPIO 27 | Data bit 4 |
| Pin 6 (GND) | Black | GND | Ground |
| Pin 7 (Btn1) | Red | GPIO 26 | Red button |
| Pin 8 (Btn2) | Brown | GPIO 25 | Black button |

\* Wire colors are approximate and may vary

### Analog Position Sensing (Optional but Recommended)

For better gear detection, connect analog position sensors:

| Signal | ESP32 Pin | Notes |
|--------|-----------|-------|
| X-axis | GPIO 33 (ADC1_CH5) | Left-right position |
| Y-axis | GPIO 32 (ADC1_CH4) | Forward-back position |

**Note:** These require opening the shifter to access the potentiometers. If you're using a detached shifter cable, these may already be available. Without these, the code will rely solely on the digital data pins.

## Step-by-Step Wiring Instructions

### What You'll Need
- DB9 male connector (solder or screw terminal type)
- 8+ jumper wires or ribbon cable
- Soldering iron and solder (for permanent connections)
- Multimeter (helpful for testing)
- Heat shrink tubing (optional, for insulation)

### Instructions

1. **Cut and Strip the Shifter Cable (Alternative Method)**
   - If you don't want to use a DB9 connector, you can cut the shifter cable
   - Strip the outer sheath to expose the internal wires
   - Strip about 5mm from each wire end
   - Use a multimeter to identify which wire corresponds to each DB9 pin

2. **Using a DB9 Connector (Recommended Method)**
   - Get a DB9 male breakout board or connector
   - Solder jumper wires to the appropriate pins
   - Use heat shrink to insulate each connection

3. **Connect to ESP32**
   - Connect each signal wire to the corresponding ESP32 GPIO pin
   - **IMPORTANT:** Connect ground (Pin 6) first
   - Use internal pull-up resistors (configured in code) for all digital inputs
   - Double-check all connections before powering on

4. **Secure the Connections**
   - Use hot glue or zip ties to provide strain relief
   - Consider using a project box to house the ESP32

## Visual Wiring Diagram

```
Logitech Shifter (DB9)              ESP32 DevKit
┌─────────────────┐                 ┌──────────────┐
│   5 4 3 2 1     │                 │              │
│    9 8 7 6      │                 │         3V3  │
│                 │                 │         GND ─┼─────┐
│ Pin 1 (D1) ─────┼─────────────────┼─ GPIO13      │     │
│ Pin 2 (D2) ─────┼─────────────────┼─ GPIO12      │     │
│ Pin 3 (D3) ─────┼─────────────────┼─ GPIO14      │     │
│ Pin 4 (D4) ─────┼─────────────────┼─ GPIO27      │     │
│ Pin 6 (GND)─────┼─────────────────┼─ GND         │     │
│ Pin 7 (Red) ────┼─────────────────┼─ GPIO26      │     │
│ Pin 8 (Blk) ────┼─────────────────┼─ GPIO25      │     │
│                 │                 │              │     │
│ (Optional)      │                 │              │     │
│ X-axis ─────────┼─────────────────┼─ GPIO33      │     │
│ Y-axis ─────────┼─────────────────┼─ GPIO32      │     │
└─────────────────┘                 └──────────────┘     │
                                          │               │
                                          └───────────────┘
                                               Common GND
```

## Testing Your Connections

### Using a Multimeter

Before connecting to the ESP32:

1. **Continuity Test:**
   - Set multimeter to continuity mode
   - Check each wire from DB9 to your connector end
   - Ensure no shorts between adjacent pins

2. **Resistance Test:**
   - Measure resistance between data pins and ground
   - With shifter in neutral, should be high resistance (pull-up)
   - Press buttons to verify they short to ground

### After Connecting to ESP32

1. Upload the code
2. Open Serial Monitor (115200 baud)
3. Move shifter through all gears
4. Press both buttons
5. Verify correct gear detection in Serial Monitor

## Safety Notes

⚠️ **Important:**
- The Logitech shifter operates at 5V, but ESP32 is 3.3V
- The digital pins are tolerant because they're pulled up internally
- Do NOT connect the +5V from the shifter to the ESP32 3.3V pin
- Always connect ground first, disconnect last
- Double-check wiring before applying power

## Troubleshooting Wiring Issues

**No response from shifter:**
- Check ground connection
- Verify all data pins are connected
- Test continuity with multimeter

**Wrong gears detected:**
- Data pins might be swapped
- Check pin assignments in config.h
- Use Serial Monitor to see raw values

**Intermittent connection:**
- Check for loose wires
- Add strain relief
- Solder connections instead of using jumpers

**Buttons not working:**
- Verify button pins are connected
- Check pull-up resistor configuration
- Test buttons with multimeter for continuity

## Advanced: Opening the Shifter for Analog Access

If you want to access the X/Y potentiometers inside the shifter:

1. Remove the shifter top plate screws
2. Carefully lift the mechanism cover
3. Locate the two potentiometers (usually 10kΩ)
4. Solder wires to the wiper (middle pin) of each pot
5. Connect to ESP32 analog pins (GPIO 32, GPIO 33)
6. Connect pot grounds to common ground
7. Reassemble carefully

**Note:** This will give you much more precise gear detection, especially for detecting neutral position.

## Need Help?

If you're having wiring issues:
1. Take clear photos of your setup
2. Document what you've tried
3. Open an issue on GitHub
4. Include Serial Monitor output

## Reference Images

For detailed photos and diagrams:
- [Logitech Shifter Teardown Guide](https://www.isrtv.com/forums/topic/13189-diy-shifter-interface-with-h-pattern-sequential/)
- Search for "Logitech G27 shifter pinout" for community diagrams

---

**Ready to wire it up? Good luck and happy racing! 🏎️**
