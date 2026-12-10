# LPG Gas Leakage Detection & Auto Shut-off System 

An Arduino-based safety system that monitors gas/smoke level and temperature and automatically closes the cylinder valve when either crosses a safe limit. Built for both household and industrial use.

## Features
- Continuous gas/smoke monitoring with an MQ-2 sensor
- Temperature monitoring
- Automatic valve shut-off when a limit is crossed
- Buzzer, red LED and on-screen alert message
- 16x2 LCD showing live gas and temperature values (useful for industrial monitoring)
- Latched alert: the valve reopens only after a manual reset, and only if readings are back to normal
- Live values on the Serial Monitor

## How it works
1. The MQ-2 sensor and the temperature sensor are read continuously (10-sample average).
2. Values are shown on the LCD.
3. If gas level or temperature crosses its limit for 3 readings in a row, the system enters ALERT mode.
4. In ALERT mode the Arduino closes the valve, sounds the buzzer, lights the red LED and shows the alert on the LCD.
5. After the situation is safe, pressing the reset button reopens the valve.

## Components
| Component | Purpose |
|---|---|
| Arduino Uno | Controller |
| MQ-2 gas/smoke sensor | Detects LPG / smoke |
| 16x2 I2C LCD | Displays live values and alerts |
| Servo motor | Closes / opens the valve |
| Buzzer, 2 LEDs, push button | Alarm, status, reset |

## Pin connections
| Part | Arduino pin |
|---|---|
| MQ-2 AO | A0 |
| LM35 OUT | A1 |
| Servo signal | D9 |
| Buzzer | D8 |
| Red LED / Green LED | D7 / D6 |
| Reset button | D4 to GND |
| LCD SDA / SCL | A4 / A5 |

## Setup
1. Install the Arduino IDE.
2. Go to Sketch > Include Library > Manage Libraries, search "LiquidCrystal I2C" (Frank de Brabander) and install it.
3. Open `code/LPG_Gas_Leak_Detector/LPG_Gas_Leak_Detector.ino`.
4. Select Tools > Board > Arduino Uno and the correct Port, then click Upload.
5. Open Tools > Serial Monitor at 9600 baud to see live values.

## Calibration (important)
Every MQ-2 sensor reads a little differently, so set your own limit.
1. Let the sensor warm up, then note the Gas value in clean air on the Serial Monitor.
2. Set `GAS_THRESHOLD` to roughly that value + 150, then re-upload.
3. Test only in an open, ventilated place with an unlit gas lighter: press the gas release (no flame) near the sensor and confirm the value rises above the threshold.
4. For the temperature limit, set `TEMP_THRESHOLD` low (about 32 C) and warm the sensor with your fingers to test, then set it back to 50 C.

## Safety note
This is a learning prototype and not a certified safety device. Never test with an open flame or a real gas leak.

## Future improvements
- SMS / mobile app notifications (GSM module or ESP8266 with Blynk)
- Exhaust fan control
- Data logging

## Images
![Circuit](images/circuit.png)

## Author
Golda Stephe G S · ECE, St. Joseph's Institute of Technology, Chennai
