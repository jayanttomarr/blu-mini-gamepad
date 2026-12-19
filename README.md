# Blu Mini Gamepad

A mini Bluetooth gamepad built using an ESP32. It connects wirelessly to a PC or phone and works like a regular game controller.

## Features

- Two analog joysticks with built-in press switches
- Four action buttons
- Wireless connection using Bluetooth Low Energy (BLE)

## Components Used

- ESP32 development board
- 2 joystick modules
- 4 push buttons
- Breadboard
- Jumper wires

## Pin Connections

| Component             | ESP32 Pins     |
| --------------------- | -------------- |
| Left joystick (X, Y)  | 34, 35         |
| Right joystick (X, Y) | 32, 33         |
| Action buttons        | 13, 14, 27, 23 |
| Joystick switches     | 25, 26         |

## How to Set It Up

1. Install Arduino IDE and configure ESP32 board support.
2. Install the ESP32-BLE-Gamepad library.
3. Open the project `.ino` file in Arduino IDE.
4. Select your ESP32 board and upload the code.
5. Turn on Bluetooth on your PC or phone and pair it with the gamepad.

## What I Learned

This project helped me understand how to work with analog inputs, read button states and map joystick movements to controller inputs. I also got hands-on experience with ESP32 programming and Bluetooth communication.&#x20;

## Problems I Faced & How I Fixed Them

**1. Joysticks showing 0.50 at rest**

Initially, the joystick values were mapped from 0 to 32767, but the controller needed a signed range of -32767 to 32767, with 0 at the centre. I changed the mapping and added a small deadzone to keep the readings at zero when the sticks were released.

**2. Right joystick Y-axis not responding**

The right joystick wasn't responding properly because the library's default axis mapping didn't match the axes expected by the controller tester. I configured the axes manually as X, Y, Z and RX, and used `setZ()` and `setRX()` for the right joystick.

**3. X and Y axes getting swapped**

I initially had the X and Y directions mixed up. This happened because the joystick modules were mounted in a different orientation, so their VRx and VRy outputs didn't match the directions I expected. I fixed this by swapping the corresponding pin assignments in the code.

## Project Photos
![Circuit diagram](circuit-diagram.png)
![Controller](blu-mini-gamepad.jpeg)


