#include <Arduino.h>
#include <LiquidCrystal.h>
#include <Servo.h>

// RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Contrast on pin 6 uses Timer0 PWM — no conflict with Servo (Timer1).
// Backlight on pin 10 uses digitalWrite (simple on/off, no PWM needed).
const int CONTRAST_PIN = 6;   // Connect to VO (Pin 3)
const int BACKLIGHT_PIN = 10; // Connect to A (Pin 15)
const int SERVO_PIN = A0;     // Servo signal pin

Servo myServo;

void setup() {
  // 1. Set Contrast (uses Timer0 — no conflict with Servo)
  pinMode(CONTRAST_PIN, OUTPUT);
  analogWrite(CONTRAST_PIN, 60);

  // 2. Turn Backlight ON (digital on/off — no PWM needed, avoids Timer1 conflict)
  pinMode(BACKLIGHT_PIN, OUTPUT);
  digitalWrite(BACKLIGHT_PIN, HIGH);

  // 3. Start LCD and Print
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Hi, I'm Kuzko!");

  lcd.setCursor(0, 1); // Column 0, Row 1
  lcd.print("Voice assistant");

  // 4. Attach servo
  myServo.attach(SERVO_PIN);
}

void loop() {
  // Sweep servo from 0 to 180 degrees
  for (int angle = 0; angle <= 180; angle++) {
    myServo.write(angle);
    delay(8);
  }

  // Sweep servo from 180 back to 0 degrees
  for (int angle = 180; angle >= 0; angle--) {
    myServo.write(angle);
    delay(8);
  }

  // Wait 3 seconds before repeating
  delay(3000);
}