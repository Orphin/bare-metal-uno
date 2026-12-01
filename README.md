# Bare-Metal AVR Motor Controller

A bare-metal firmware project for the ATmega328P, developed in C/C++ without the Arduino framework.

This project serves as the low-level motor controller for my custom two-wheel robotics platform. Its purpose is to explore microcontroller architecture, hardware peripheral development, embedded communication, and firmware reliability through direct register-level programming.

## Features

- Register-level GPIO driver
- Interrupt-driven millisecond system clock using Timer1
- Hardware PWM generation using Timer0
- Bidirectional DC motor control
- UART communication with an ESP32
- Binary motor command parsing and validation
- Motor command timeout protection
- Host-based unit testing
- Custom Makefile-based build system

## System Architecture

The ATmega328P acts as a dedicated motor controller, while an ESP32 handles higher-level processing and controller input.

The ESP32 transmits motor commands over UART. The ATmega328P validates incoming commands and controls motor speed and direction through an external motor driver.

A command watchdog stops the motors when valid commands are no longer received within the configured timeout period.

## Hardware

- ATmega328P (Arduino Uno R3)
- Arduino Uno Sensor Shield V5.0
- ESP32
- L298N dual H-bridge motor driver
- Two DC geared motors
- Xbox wireless controller

## Development Environment

- C/C++
- AVR-GCC and AVR-LibC
- AVRDUDE
- GNU Make
- Git
- Windows / Linux development environments

## Project Structure

- `src/` — Firmware implementations
- `include/` — Public interfaces and declarations
- `tests/` — Host-based firmware logic tests
- `Makefile` — Build and testing configuration

## Project Status

This project is functional and has been tested on physical robot hardware. Development is ongoing, with additional validation, documentation, and peripheral support planned.

## Learning Objectives

This project was created to develop a deeper understanding of embedded systems programming beyond high-level hardware abstraction frameworks, with an emphasis on datasheet-driven development, timing, hardware interfaces, and reliable firmware design.

## Documentation and References

Additional hardware diagrams, test results, development notes, and reference materials will be added as the project progresses.

## License

Copyright (c) 2026 Phinehas Craighead. All rights reserved.

See LICENSE for details.
