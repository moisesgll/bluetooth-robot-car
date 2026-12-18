# Bluetooth-Controlled Robot Car with Ultrasonic Obstacle Detection

## Overview

This project consists of a mobile robotic vehicle controlled wirelessly through a Bluetooth HC-05 module.

The system uses two continuous-rotation servos for movement, an HC-SR04 ultrasonic sensor for obstacle detection, and an LED signaling system to indicate movement direction and obstacle conditions.

The vehicle supports forward, backward, left, right, and stop commands through Bluetooth communication. An obstacle detection mechanism prevents forward movement when an object is detected within a predefined safety distance.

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

The robotic vehicle operates through three main subsystems.

### 1. Bluetooth Communication

The HC-05 module establishes serial communication with the Arduino using the SoftwareSerial library.

The system receives commands and processes them to control the servomotors.

Supported commands:

| Command | Action |
|---|---|
| F | Move forward |
| B | Move backward |
| L | Turn left |
| R | Turn right |
| S | Stop |

Both uppercase and lowercase commands are accepted. Whitespace characters are ignored.

### 2. Motor Control

Two continuous-rotation servos control the vehicle's movement.

The implemented movements include:

- Forward movement.
- Backward movement.
- Left turn.
- Right turn.
- Motor stopping.

Independent stop values are configured to compensate for differences between the two servos.

| Servo | Stop Calibration |
|---|---:|
| Left | 87 |
| Right | 93 |

### 3. Ultrasonic Obstacle Detection

The HC-SR04 sensor measures the distance to nearby objects.

The system uses the following parameters:

| Parameter | Value |
|---|---|
| Obstacle detection distance | 20 cm |
| Sensor update interval | 200 ms |
| Pulse timeout | 25,000 µs |

When an obstacle is detected within the configured distance:

- The robot stops if it is moving forward.
- Further forward commands are blocked.
- The front white LEDs blink as a visual warning.

The vehicle does not autonomously navigate around obstacles; it prevents forward movement while an obstacle remains detected.

## LED Signaling System

Six LEDs provide visual feedback according to the vehicle's operating state.

| LED | Behavior |
|---|---|
| Front white LEDs | On during forward movement |
| Front white LEDs | Blink when an obstacle is detected |
| Rear red LEDs | On during backward movement |
| Left green LED | Blinks during left turns |
| Right green LED | Blinks during right turns |

The blinking interval is configured to 300 ms.

## Pin Configuration

| Component | Arduino Pin |
|---|---:|
| HC-05 RX (Arduino receives) | 11 |
| HC-05 TX (Arduino transmits) | 12 |
| Left Servo | 10 |
| Right Servo | 9 |
| HC-SR04 TRIG | 7 |
| HC-SR04 ECHO | 8 |
| Front White LEDs | 2, 3 |
| Green Direction Indicators | 4, 5 |
| Rear Red LEDs | 13, 6 |

## Physical Assembly

The following photographs show the assembled robotic vehicle and its physical components.

### Front View

![Robot Front View](photos/auto_vista_frontal.jpeg)

### Side View

![Robot Side View](photos/auto_vista_lateral.jpeg)

### Rear View

![Robot Rear View](photos/auto_vista_trasera.jpeg)

## Video Demonstration

Watch the robotic vehicle in operation, including its Bluetooth control and ultrasonic obstacle detection.

[Watch the video demonstration on YouTube](https://youtu.be/chDJ0150poY)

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
    ├── auto_vista_frontal.jpeg
    ├── auto_vista_lateral.jpeg
    └── auto_vista_trasera.jpeg
```

## Software and Libraries

- Arduino IDE
- Arduino C/C++
- Servo Library
- SoftwareSerial Library
- Bluetooth Serial Communication
- HC-SR04 Ultrasonic Sensing

## Execution

1. Open the Arduino project in Arduino IDE.
2. Install the required Servo and SoftwareSerial libraries.
3. Connect the hardware according to the pin configuration.
4. Upload the program to the Arduino board.
5. Establish a Bluetooth connection with the HC-05 module.
6. Send movement commands to control the vehicle.

## Author

**Moisés Gallardo**

Computer Engineering in Electronics | Universidad Mayor

---

*Academic robotics project developed using Arduino and embedded electronics.*
