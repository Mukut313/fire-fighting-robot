# Fire Fighting Robot

Robot that finds a flame with three IR sensors, drives to it, sounds an alarm and sprays with a pump.

**Category:** Robotics · **Board:** Arduino Uno

## Overview

Three flame sensors (left, front, right) steer the robot toward a fire. When one is detected the pump relay and buzzer switch on and a servo sweeps the nozzle.

## Features

- Three-direction flame detection
- Relay-switched water pump
- Sweeping nozzle and audible alarm

## Components

| Qty | Component |
|----:|-----------|
| 1 | Arduino Uno |
| 3 | IR flame sensor module (analog output) |
| 1 | L298N motor driver |
| 2 | DC gear motors |
| 1 | 5 V relay module (active low) |
| 1 | Mini water pump, tube and tank |
| 1 | SG90 servo |
| 1 | Buzzer |
| 1 | 2S Li-ion battery |

## Circuit

![Fire fighting robot wiring](docs/circuit.svg)

| Module | Module pin | Arduino Uno pin |
|---|---|---|
| L298N driver | ENA | D10 |
| L298N driver | IN1 | D9 |
| L298N driver | IN2 | D8 |
| L298N driver | IN3 | D7 |
| L298N driver | IN4 | D6 |
| L298N driver | ENB | D5 |
| Flame sensors | Right AO | A3 |
| Flame sensors | Front AO | A1 |
| Flame sensors | Left AO | A2 |
| Flame sensors | VCC (all) | 5V |
| Flame sensors | GND (all) | GND |
| Relay (pump) | IN | D13 |
| Relay (pump) | VCC | 5V |
| Relay (pump) | GND | GND |
| Servo and buzzer | Servo signal | D11 |
| Servo and buzzer | Buzzer + | D4 |

> **Power:** Motors and pump on the battery; logic and servo on 5 V; common GND.

## Software setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Select **Tools → Board → Arduino Uno** (a Nano works with the same pin numbers).

## Configuration

Flame detection thresholds are in `loop()`: front `< 350`, sides `< 250`. Calibrate with the serial monitor (9600 baud).

## Build and upload

1. Clone or download this repository.
2. Open `fire_fighting_robot/fire_fighting_robot.ino` in the Arduino IDE.
3. Install the libraries listed above with **Library Manager**.
4. Select the board and port, then click **Upload**.

## Usage

Watch the sensor values without a flame, bring a small flame near each sensor and adjust the thresholds between the two readings.

## How it works

Lower analog values mean stronger infrared. The front sensor has priority, then right, then left. With no flame the motors, pump and buzzer are off.

## Repository layout

```
fire-fighting-robot/
├── docs/
│   └── circuit.svg
├── fire_fighting_robot/
│   └── fire_fighting_robot.ino
├── .gitignore
└── README.md
```

## Known limitations

- The servo is driven with `analogWrite` rather than the `Servo` library, so the sweep is approximate.

## Safety

This is a learning model, not fire-safety equipment. Test only with a small flame on a non-flammable surface with an extinguisher nearby, and keep water away from the electronics.

## Author

[Mukut313](https://github.com/Mukut313)
