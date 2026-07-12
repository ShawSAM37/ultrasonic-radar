/*
 * Ultrasonic radar sweep — RECONSTRUCTED SKETCH
 *
 * The original course firmware was not archived. This sketch is a faithful
 * reconstruction from the project's paper (docs/ieee-paper.pdf): SG90 servo
 * sweeps an HC-SR04 across 180 degrees at 1-degree resolution, streaming
 * "angle:distance" lines at 9600 baud, with RGB LED distance zones and a
 * buzzer tone that scales 1000 -> 250 Hz as objects get closer.
 *
 * UNTESTED ON HARDWARE — pin assignments are representative; adjust to your
 * wiring before use.
 */

#include <Servo.h>

const int trigPin = 9;
const int echoPin = 10;
const int servoPin = 12;
const int buzzerPin = 8;
const int redPin = 3;    // PWM
const int greenPin = 5;  // PWM
const int bluePin = 6;   // PWM

const int maxRangeCm = 60;
const int stepDelayMs = 30;   // ~6 s per 180-degree sweep

Servo sweepServo;

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  sweepServo.attach(servoPin);
}

long readDistanceCm() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) return maxRangeCm + 1;   // no echo
  return duration / 58;                        // us -> cm
}

void feedback(long distance) {
  // Distance zones: red (close) -> yellow -> green -> blue (far/clear)
  if (distance <= 15) {
    setColor(255, 0, 0);
    tone(buzzerPin, 1000);
  } else if (distance <= 30) {
    setColor(255, 255, 0);
    tone(buzzerPin, 600);
  } else if (distance <= 45) {
    setColor(0, 255, 0);
    tone(buzzerPin, 250);
  } else {
    setColor(0, 0, 255);
    noTone(buzzerPin);
  }
}

void scanAt(int angle) {
  sweepServo.write(angle);
  delay(stepDelayMs);
  long distance = readDistanceCm();
  feedback(distance);
  Serial.print(angle);
  Serial.print(":");
  Serial.println(distance);
}

void loop() {
  for (int angle = 0; angle <= 180; angle++) scanAt(angle);
  for (int angle = 180; angle >= 0; angle--) scanAt(angle);
}

void setColor(int r, int g, int b) {
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}
