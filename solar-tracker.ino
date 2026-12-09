#include <Servo.h>

Servo solarServo;

// LDR sensor pins
const int leftLDR = A0;
const int rightLDR = A1;

// Servo settings
int angle = 90;
const int minAngle = 10;
const int maxAngle = 170;

// Sensitivity
const int threshold = 40;
const int stepSize = 2;

void setup() {
  Serial.begin(9600);

  solarServo.attach(9);
  solarServo.write(angle);

  delay(1000);

  Serial.println("Left LDR | Right LDR | Servo Angle");
}

void loop() {
  int leftValue = analogRead(leftLDR);
  int rightValue = analogRead(rightLDR);

  int difference = leftValue - rightValue;

  if (difference > threshold) {
    angle += stepSize;
  }
  else if (difference < -threshold) {
    angle -= stepSize;
  }

  angle = constrain(angle, minAngle, maxAngle);

  solarServo.write(angle);

  Serial.print(leftValue);
  Serial.print(" | ");
  Serial.print(rightValue);
  Serial.print(" | ");
  Serial.println(angle);

  delay(100);
}
