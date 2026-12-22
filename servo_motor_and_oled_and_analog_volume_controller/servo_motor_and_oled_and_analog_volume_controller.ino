/*
  Servo Control with Potentiometer + SSD1306 OLED
  -----------------------------------------------
  Turn the potentiometer to move the servo (0-180 deg). The OLED shows
  the servo angle in large digits, the raw pot reading, the pot position
  as a percentage and a progress bar.

  Improvements over the first version:
    - Smoothed pot reading + deadband, so the servo doesn't jitter
    - Screen only redraws when something changes (faster, no flicker)
    - Servo keeps working even if the OLED is missing or fails to start
    - Optional Serial debug output

  Wiring:
    Potentiometer : outer pins -> 5V and GND, middle (wiper) -> A0
    Servo         : signal -> D9, V+ -> 5V (or external 5V supply), GND -> GND
    OLED (I2C)    : VCC -> 5V/3.3V, GND -> GND, SDA -> A4, SCL -> A5 (Uno/Nano)

  Libraries: Adafruit GFX, Adafruit SSD1306, Servo (built in), Wire (built in)
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Servo.h>

// ----------------------------- Configuration -----------------------------
const uint8_t SCREEN_WIDTH  = 128;
const uint8_t SCREEN_HEIGHT = 64;
const int8_t  OLED_RESET    = -1;     // -1 = share the Arduino reset pin
const uint8_t OLED_ADDRESS  = 0x3C;   // try 0x3D if the display stays blank

const uint8_t POT_PIN   = A0;
const uint8_t SERVO_PIN = 9;

const int SERVO_MIN_ANGLE = 0;
const int SERVO_MAX_ANGLE = 180;

const float SMOOTHING    = 0.2;   // 0..1, lower = smoother but slower to respond
const int   DEADBAND_DEG = 1;     // ignore angle changes this small (stops jitter)

const unsigned long SERVO_INTERVAL_MS   = 20;   // how often to read the pot / move the servo
const unsigned long DISPLAY_INTERVAL_MS = 100;  // max screen refresh rate

const bool SERIAL_DEBUG = false;  // true = print readings to the Serial Monitor
// -------------------------------------------------------------------------

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Servo servoMotor;

bool  displayOk     = false;
float smoothedValue = 0;
int   rawValue      = 0;
int   currentAngle  = -1;   // -1 forces the first write
int   shownAngle    = -1;
int   shownRaw      = -1;

unsigned long lastServoMs   = 0;
unsigned long lastDisplayMs = 0;

int angleFromPot(float potValue) {
  int angle = map((long)(potValue + 0.5), 0, 1023, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
  return constrain(angle, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
}

void updateServo() {
  rawValue = analogRead(POT_PIN);
  smoothedValue += SMOOTHING * (rawValue - smoothedValue);  // exponential moving average

  int target = angleFromPot(smoothedValue);
  bool atLimit = (target == SERVO_MIN_ANGLE || target == SERVO_MAX_ANGLE);

  // Move only on a meaningful change, but always allow reaching the end stops.
  if (target != currentAngle && (abs(target - currentAngle) > DEADBAND_DEG || atLimit)) {
    currentAngle = target;
    servoMotor.write(currentAngle);

    if (SERIAL_DEBUG) {
      Serial.print(F("pot="));
      Serial.print(rawValue);
      Serial.print(F(" angle="));
      Serial.println(currentAngle);
    }
  }
}

void drawScreen() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Title
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(F("Servo Control"));
  display.drawFastHLine(0, 10, SCREEN_WIDTH, SSD1306_WHITE);

  // Large angle readout with a drawn degree symbol
  display.setTextSize(3);
  display.setCursor(0, 16);
  display.print(currentAngle);
  display.drawCircle(display.getCursorX() + 4, 18, 3, SSD1306_WHITE);

  // Pot details on the right
  display.setTextSize(1);
  display.setCursor(84, 16);
  display.print(F("Pot"));
  display.setCursor(84, 26);
  display.print(rawValue);
  display.setCursor(84, 36);
  display.print(map(rawValue, 0, 1023, 0, 100));
  display.print('%');

  // Progress bar for the servo angle
  const uint8_t barY = 50, barH = 12;
  display.drawRect(0, barY, SCREEN_WIDTH, barH, SSD1306_WHITE);
  int fill = map(currentAngle, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE, 0, SCREEN_WIDTH - 4);
  display.fillRect(2, barY + 2, fill, barH - 4, SSD1306_WHITE);

  display.display();
  shownAngle = currentAngle;
  shownRaw   = rawValue;
}

void setup() {
  Serial.begin(9600);

  servoMotor.attach(SERVO_PIN);
  smoothedValue = analogRead(POT_PIN);  // start from the real position, not 0

  displayOk = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  if (!displayOk) {
    // Keep running without the screen so the servo still works.
    Serial.println(F("SSD1306 not found - check wiring/address. Running without display."));
  } else {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println(F("Servo Control"));
    display.println(F("Starting..."));
    display.display();
  }
}

void loop() {
  unsigned long now = millis();

  if (now - lastServoMs >= SERVO_INTERVAL_MS) {
    lastServoMs = now;
    updateServo();
  }

  // Redraw only when the angle changed or the pot moved noticeably.
  bool changed = (currentAngle != shownAngle) || (abs(rawValue - shownRaw) > 4);
  if (displayOk && changed && now - lastDisplayMs >= DISPLAY_INTERVAL_MS) {
    lastDisplayMs = now;
    drawScreen();
  }
}
