# Bluetooth-Controlled Robot Car with Ultrasonic Obstacle Detection

## Overview

This project consists of a mobile robotic vehicle controlled wirelessly through a Bluetooth HC-05 module.

The system uses two continuous-rotation servos for movement, an HC-SR04 ultrasonic sensor for obstacle detection, and an LED signaling system to indicate movement direction and obstacle conditions.

The vehicle can move forward, backward, turn left, turn right, and stop through commands received via Bluetooth. An obstacle detection mechanism prevents forward movement when an object is detected within a predefined safety distance.

## Features

- Wireless control using Bluetooth HC-05.
- Four-direction movement control.
- Two continuous-rotation servos.
- Ultrasonic obstacle detection using HC-SR04.
- Automatic stopping when an obstacle is detected during forward movement.
- Blocking of forward commands while an obstacle remains nearby.
- Front white LED lighting.
- Green directional indicators.
- Rear red LED lights.
- Independent servo stop calibration.
- Serial communication and status monitoring.

## Hardware Components

| Component | Function |
|---|---|
| Arduino board | Main control unit |
| HC-05 Bluetooth module | Wireless communication |
| 2 continuous-rotation servos | Vehicle movement |
| HC-SR04 ultrasonic sensor | Obstacle detection |
| 2 white LEDs | Front lighting |
| 2 green LEDs | Direction indicators |
| 2 red LEDs | Rear lighting |
| Robot chassis and wheels | Mechanical structure |

## System Architecture

The robot operates through three main subsystems:

### 1. Bluetooth Communication

The HC-05 module establishes serial communication with the Arduino using SoftwareSerial.

The system receives movement commands and processes them to control the servomotors.

Supported commands:

| Command | Action |
|---|---|
| F | Forward |
| B | Backward |
| L | Turn Left |
| R | Turn Right |
| S | Stop |

Both uppercase and lowercase commands are accepted. Whitespace characters are ignored.

### 2. Motor Control

Two continuous-rotation servos are used to control the robot's movement.

The system implements:

- Forward movement.
- Backward movement.
- Left and right turns.
- Motor stopping.

Independent stop values are configured to compensate for differences between the two servos:

| Servo | Stop Calibration |
|---|---:|
| Left | 87 |
| Right | 93 |

### 3. Ultrasonic Obstacle Detection

The HC-SR04 sensor continuously measures the distance to nearby objects.

The system uses the following parameters:

| Parameter | Value |
|---|---|
| Obstacle detection distance | 20 cm |
| Sensor update interval | 200 ms |
| Pulse timeout | 25,000 µs |

When an obstacle is detected within the configured distance:

- The robot stops if it is moving forward.
- Further forward commands are blocked.
- A visual warning is provided through the front white LEDs.

The vehicle does not autonomously navigate around obstacles; it prevents forward movement while the obstacle remains detected.

## LED Signaling System

The robot uses six LEDs to communicate its current operating state.

| LED | Behavior |
|---|---|
| Front white LEDs | On during forward movement |
| Front white LEDs | Blink when an obstacle is detected |
| Rear red LEDs | On during backward movement |
| Left green LED | Blinks during left turns |
| Right green LED | Blinks during right turns |

The blinking interval is configured to 300 ms.

## Software and Libraries

- Arduino IDE
- Arduino C/C++
- Servo Library
- SoftwareSerial Library
- Bluetooth Serial Communication
- HC-SR04 Ultrasonic Sensing

## Pin Configuration

| Component | Arduino Pin |
|---|---|
| Bluetooth RX | 11 |
| Bluetooth TX | 12 |
| Left Servo | 10 |
| Right Servo | 9 |
| Ultrasonic TRIG | 7 |
| Ultrasonic ECHO | 8 |
| Front White LEDs | 2, 3 |
| Green Direction Indicators | 4, 5 |
| Rear Red LEDs | 13, 6 |

## Physical Assembly

Photographs of the assembled robotic vehicle will be included in this section to illustrate its mechanical construction and electronic components.

## Video Demonstration

A video demonstration of the robotic vehicle will be available here.

[Watch the robot demonstration on YouTube](YOUTUBE_VIDEO_URL)

## Project Structure

```text
bluetooth-robot-car/
│
├── README.md
│
├── src/
│   └── robot_control.ino
│
└── photos/
    ├── robot_front.jpg
    ├── robot_side.jpg
    └── robot_assembly.jpg
```

## Author

**Moisés Gallardo**

Computer Engineering in Electronics | Universidad Mayor

---

*Academic robotics project developed using Arduino and embedded electronics.*
