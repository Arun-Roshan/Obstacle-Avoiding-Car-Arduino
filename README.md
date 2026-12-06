# Obstacle Avoiding Robot Car — Arduino UNO

A self-driving 4WD robot car that detects obstacles with an HC-SR04 ultrasonic sensor mounted on a servo, stops, scans left and right, and turns toward the clearer side.

▶️ **Video:** https://youtu.be/ZJo51NG7Zns
🎓 **FREE Arduino UNO Mastery Course:** https://earglelabs.com/courses/arduino-uno-mastery-course/
🌐 **eARgle Innovation Labs:** https://earglelabs.com
📺 **YouTube:** [ARUN ROSHAN TECH](https://www.youtube.com/@ArunRoshanTechOfficial)

## Components
- Arduino UNO
- HC-SR04 Ultrasonic Sensor
- SG90 Servo Motor
- L298N Motor Driver
- 4 × BO Motors + 4WD Car Chassis
- Li-ion Battery Pack (2S/3S) + switch
- Jumper wires

## Circuit connections
| Module | Pin | Arduino UNO |
|---|---|---|
| HC-SR04 | VCC / GND | 5V / GND |
| HC-SR04 | TRIG | D11 |
| HC-SR04 | ECHO | D12 |
| Servo | Red / Brown | 5V / GND |
| Servo | Signal (orange) | D10 |
| L298N | ENA | D5 |
| L298N | IN1 / IN2 | D7 / D8 |
| L298N | IN3 / IN4 | D4 / D2 |
| L298N | ENB | D6 |
| L298N | 12V / GND | Battery + / Battery − **and** Arduino GND |
| L298N | OUT1/OUT2 · OUT3/OUT4 | Left motors · Right motors |

> Remove the ENA/ENB jumpers on the L298N so the Arduino controls motor speed.
> The Servo library disables PWM on D9/D10, so the motor speed pins use D5/D6.

## How it works
1. Power ON — the servo sweeps the sensor to test it
2. Path clear → drive forward
3. Obstacle closer than 25 cm → stop and reverse slightly
4. Servo turns the sensor left and right to measure both sides
5. Turn toward the side with more space
6. Repeat

## Upload
1. Open `Obstacle_Avoiding_Car.ino` in the Arduino IDE
2. Board: **Arduino UNO**, select the right COM port
3. Upload, then switch on the battery

Tune `STOP_DISTANCE`, `DRIVE_SPEED`, `TURN_TIME_MS` and `SERVO_CENTER` at the top of the sketch for your chassis.

---
Made by **Arun Roshan** · ARUN ROSHAN TECH · eARgle Innovation Labs
