# Line-Following Robot

Microprocessors and Microcontrollers – Midterm Project – Group A, Project 05

A two-wheel car that follows a black tape line on a light surface. Five infrared sensors read the ground, an Arduino UNO finds where the line is, and an L298N driver changes the speed of the two motors.

## Group members

| Name | Student ID |
|---|---|
| Umut Ay | 23040102048 |
| Şevval Baş | 23040102047 |
| Buse Nur Demir | 23040102052 |
| Gülsima Kaya | 23040102073 |

## Files

- `code/line_following_robot/line_following_robot.ino` – Arduino code
- `hardware/wiring_diagram.svg` – wiring diagram
- `report/Project_Report.pdf` – project report
- `video/Demo_Video.mp4` – demonstration video

## Hardware

- Arduino UNO
- 5-channel IR line sensor bar
- L298N motor driver
- 2 DC gear motors with wheels, 1 ball caster, chassis
- 4 AA batteries and holder
- Mini breadboard and jumper wires
- Black tape on a light surface

## Wiring

![Wiring diagram](hardware/wiring_diagram.svg)

| Arduino UNO | Connected to |
|---|---|
| A0, A1, A2, A3, A4 | Sensor OUT1, OUT2, OUT3, OUT4, OUT5 |
| D5, D6 | L298N ENA, ENB |
| D7, D8 | L298N IN1, IN2 |
| D9, D10 | L298N IN3, IN4 |
| D13 | On-board LED (on while following the line) |

The battery pack is connected to the 12V and GND terminals of the L298N. The 5V terminal of the L298N supplies the Arduino and the sensors. All grounds are connected together.

## Dependencies

Arduino IDE. No extra library is needed.

## How to run

1. **Take out one battery before connecting USB.**
2. Open the `.ino` file in Arduino IDE, select **Arduino UNO** and the port, and upload.
3. Unplug USB. Hold the car on the middle of the line and put the battery back.
4. After about 2 seconds the LED turns on and the car starts. Let it go.

If the car does not start, the LED stays off. Centre the car on the line. If it still does not start, open the Serial Monitor (9600 baud): it shows the five raw sensor values. Black and white must be on different sides of the threshold `ESIK` (420). Change this value if needed.

If the car loses the line, the motors stop. Put it back on the line and it starts again.

## Settings in the code

| Constant | Value | Meaning |
|---|---|---|
| `SOL_HIZ`, `SAG_HIZ` | 150 | Left and right motor speed |
| `IC_HIZ` | 95 | Speed of the inner wheel in a slight turn |
| `ESIK` | 420 | Black/white threshold |
| `SOL_TERS`, `SAG_TERS` | false | Reverse a motor direction |
| `SENSOR_TERS` | false | Reverse the sensor order |
