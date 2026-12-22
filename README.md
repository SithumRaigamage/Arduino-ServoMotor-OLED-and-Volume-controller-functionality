# Arduino Servo Control with Potentiometer and OLED Display

Turn a potentiometer to set a servo motor's angle (0–180°). A 128×64 SSD1306
OLED shows the live angle in large digits, the raw potentiometer value, the
pot position as a percentage, and a progress bar.

## Features

- **Smooth, jitter-free movement**: the pot reading is smoothed with a moving average and filtered by a deadband.
- **Efficient display**: the screen redraws only when something changes.
- **Fault tolerant**: if the OLED is missing or miswired, the servo keeps working and an error is printed to Serial.
- **Easy to tune**: angle limits, smoothing and refresh rates are constants at the top of the sketch.

## Hardware

| Component | Qty |
|---|---|
| Arduino Uno / Nano (or compatible) | 1 |
| Hobby servo (e.g. SG90 / MG90S) | 1 |
| 10 kΩ potentiometer | 1 |
| SSD1306 OLED, 128×64, I2C | 1 |
| Breadboard and jumper wires | – |

## Wiring

| Part | Pin | Arduino |
|---|---|---|
| Potentiometer | outer pins | 5V and GND |
| Potentiometer | middle (wiper) | A0 |
| Servo | signal (orange/yellow) | D9 |
| Servo | V+ (red) | 5V (see note) |
| Servo | GND (brown/black) | GND |
| OLED | VCC / GND | 5V (or 3.3V) / GND |
| OLED | SDA / SCL | A4 / A5 on Uno/Nano (SDA/SCL pins on Mega/Leonardo) |

> **Servo power:** a small SG90 can run from the Arduino's 5V pin. Larger servos
> or loaded servos should use an **external 5V supply**, with its GND connected to
> the Arduino GND. Otherwise the board may reset or the OLED may glitch.

## Software setup

1. In the Arduino IDE, open **Sketch → Include Library → Manage Libraries…**
2. Install **Adafruit SSD1306** and **Adafruit GFX Library**. `Servo` and `Wire` are built in.
3. Open `servo_motor_and_oled_and_analog_volume_controller.ino`. The Arduino IDE may offer to move it into a
   folder with the same name. Accept, because the IDE needs that to open the sketch.
4. Select your board and port, then upload.
5. Turn the potentiometer. The servo follows and the OLED updates.

## Configuration

| Constant | Default | Purpose |
|---|---|---|
| `OLED_ADDRESS` | `0x3C` | Change to `0x3D` if the screen stays blank |
| `SERVO_MIN_ANGLE` / `SERVO_MAX_ANGLE` | 0 / 180 | Limit travel, e.g. 10–170 if the servo buzzes at the ends |
| `SMOOTHING` | 0.2 | Lower = smoother but slower to respond |
| `DEADBAND_DEG` | 1 | Ignore angle changes this small |
| `SERIAL_DEBUG` | `false` | `true` prints pot and angle values at 9600 baud |

## Troubleshooting

| Symptom | Fix |
|---|---|
| OLED blank, Serial says "SSD1306 not found" | Check SDA/SCL wiring, then try `OLED_ADDRESS = 0x3D` |
| Servo jitters or buzzes | Increase `DEADBAND_DEG`, lower `SMOOTHING`, or use an external servo supply |
| Board resets when the servo moves | The servo draws too much current, so use an external 5V supply |
| Servo moves the wrong way | Swap the potentiometer's outer two wires |
