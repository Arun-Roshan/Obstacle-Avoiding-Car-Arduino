/*
 * Obstacle Avoiding Robot Car — Arduino UNO
 * ARUN ROSHAN TECH  |  youtube.com/@ArunRoshanTechOfficial
 * FREE Arduino course: https://earglelabs.com/courses/arduino-uno-mastery-course/
 *
 * Parts: Arduino UNO, HC-SR04 ultrasonic sensor, SG90 servo motor,
 *        L298N motor driver, 4x BO motors + 4WD chassis, Li-ion battery pack.
 *
 * How it works:
 *   1. The servo points the ultrasonic sensor straight ahead.
 *   2. If the path is clear, the car drives forward.
 *   3. If an obstacle is closer than STOP_DISTANCE: stop, back up a little,
 *      turn the sensor left and right, and measure both sides.
 *   4. Turn toward the side with more free space, then repeat.
 *
 * Wiring (change the pin numbers below if yours differ):
 *   HC-SR04  VCC-5V, GND-GND, TRIG-D11, ECHO-D12
 *   Servo    Red-5V, Brown-GND, Orange(signal)-D10
 *   L298N    ENA-D5, IN1-D7, IN2-D8, IN3-D4, IN4-D2, ENB-D6
 *            (remove the ENA/ENB jumpers so the UNO controls speed)
 *            12V-battery +, GND-battery - AND Arduino GND (common ground!)
 *            OUT1/OUT2 - left motors, OUT3/OUT4 - right motors
 *   Arduino  powered from L298N 5V pin or its own USB/VIN supply
 *
 * Note: the Servo library uses Timer1, which disables PWM on D9 and D10.
 *       That is why ENA/ENB use D5/D6 and the servo signal uses D10.
 */

#include <Servo.h>

// ---------------- Pin map ----------------
const int TRIG_PIN  = 11;
const int ECHO_PIN  = 12;
const int SERVO_PIN = 10;

const int ENA = 5;   // left motors speed (PWM)
const int IN1 = 7;   // left motors direction
const int IN2 = 8;
const int ENB = 6;   // right motors speed (PWM)
const int IN3 = 4;   // right motors direction
const int IN4 = 2;

// ---------------- Tuning ----------------
const int STOP_DISTANCE = 25;   // cm — obstacle closer than this triggers avoid routine
const int DRIVE_SPEED   = 160;  // 0-255 PWM for forward driving
const int TURN_SPEED    = 180;  // 0-255 PWM for turning
const int TURN_TIME_MS  = 400;  // how long to spin when turning (tune for your chassis)
const int BACK_TIME_MS  = 300;  // how long to reverse before scanning

const int SERVO_CENTER = 90;    // adjust if your sensor does not face straight ahead
const int SERVO_LEFT   = 160;
const int SERVO_RIGHT  = 20;

Servo scanner;

// ---------------- Motor helpers ----------------
void setMotors(int leftSpeed, bool leftFwd, int rightSpeed, bool rightFwd) {
  digitalWrite(IN1, leftFwd ? HIGH : LOW);
  digitalWrite(IN2, leftFwd ? LOW : HIGH);
  digitalWrite(IN3, rightFwd ? HIGH : LOW);
  digitalWrite(IN4, rightFwd ? LOW : HIGH);
  analogWrite(ENA, leftSpeed);
  analogWrite(ENB, rightSpeed);
}

void moveForward()  { setMotors(DRIVE_SPEED, true,  DRIVE_SPEED, true);  }
void moveBackward() { setMotors(DRIVE_SPEED, false, DRIVE_SPEED, false); }
void turnLeft()     { setMotors(TURN_SPEED,  false, TURN_SPEED,  true);  } // spin in place
void turnRight()    { setMotors(TURN_SPEED,  true,  TURN_SPEED,  false); }

void stopCar() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

// ---------------- Ultrasonic sensor ----------------
// Returns distance in cm. Returns 400 (far) if no echo comes back.
int readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);          // 10 µs pulse starts a measurement
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 25000UL); // timeout ≈ 4 m
  if (duration == 0) return 400;
  return (int)(duration * 0.0343 / 2.0);  // speed of sound 343 m/s, out and back
}

// Takes 3 readings and returns the median — filters out random spikes
int readDistanceFiltered() {
  int a = readDistanceCm(); delay(10);
  int b = readDistanceCm(); delay(10);
  int c = readDistanceCm();
  if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
  if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
  return c;
}

// Point the servo at an angle, wait for it to settle, then measure
int lookAt(int angle) {
  scanner.write(angle);
  delay(350);
  return readDistanceFiltered();
}

// ---------------- Setup ----------------
void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);

  stopCar();
  scanner.attach(SERVO_PIN);

  // Start-up sweep: shows the servo + sensor are working
  lookAt(SERVO_LEFT);
  lookAt(SERVO_RIGHT);
  lookAt(SERVO_CENTER);
  delay(500);
}

// ---------------- Main loop ----------------
void loop() {
  int front = readDistanceFiltered();
  Serial.print("Front: "); Serial.print(front); Serial.println(" cm");

  if (front > STOP_DISTANCE) {
    moveForward();                 // path clear
    delay(50);
    return;
  }

  // Obstacle ahead: stop, back up a little, look both ways
  stopCar();
  delay(150);
  moveBackward();
  delay(BACK_TIME_MS);
  stopCar();

  int left  = lookAt(SERVO_LEFT);
  int right = lookAt(SERVO_RIGHT);
  scanner.write(SERVO_CENTER);
  delay(250);

  Serial.print("Left: "); Serial.print(left);
  Serial.print(" cm | Right: "); Serial.print(right); Serial.println(" cm");

  // Turn toward the side with more free space
  if (left >= right) turnLeft();
  else               turnRight();
  delay(TURN_TIME_MS);
  stopCar();
  delay(100);
}
