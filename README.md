# Smart Exhaust: Automatic Ventilation Prototype

An automatic exhaust prototype. An Arduino reads temperature and gas levels and switches a DC fan on when the room is too hot or smoke is detected. The status is shown on an I2C LCD.

Group coursework project for Industrial Instrumentation (Instrumentasi), Automation Engineering Technology (Teknologi Rekayasa Otomasi), Faculty of Engineering, Universitas Negeri Jakarta.

## Overview

| | |
|---|---|
| **Objective** | Ventilate a room automatically when it is hot or smoky |
| **Type** | Group project |
| **Status** | Prototype built and tested on hardware |

## How it works

1. A **TMP36** sensor measures temperature and an **MQ-2** sensor measures gas/smoke (analog readings on A0 and A1).
2. The Arduino applies threshold control:

| Condition | Fan | LCD status |
|---|---|---|
| Temperature > 31 °C | ON | Suhu Buruk |
| Temperature <= 31 °C and MQ-2 reading > 500 | ON | Asap Terdeteksi |
| Otherwise | OFF | Suhu Baik |

3. The fan is switched through a MOSFET on pin D3.
4. Temperature and status are shown on a 16x2 I2C LCD, and readings are printed on the serial monitor every second.

## Design and prototype

![Prototype design](images/Design-Prototipe-SmartExhaust.png)

| Prototype | Prototype (2) |
|---|---|
| ![Prototype](images/Tampilan-SmartExhaust.png) | ![Prototype 2](images/Tampilan-2-SmartExhaust.png) |

## Monitoring GUI

![Monitoring GUI](images/Tampilan-GUI-SmartExhaust.png)

## My contribution

- Designed the smart exhaust prototype, from the circuit to the physical design

## Hardware

- Arduino Uno
- TMP36 temperature sensor
- MQ-2 gas sensor
- DC fan switched by a MOSFET (IRF540N)
- 16x2 LCD with I2C module (address 0x27, try 0x3F if the screen stays blank)

## Pin connections

| Component | Arduino pin |
|---|---|
| TMP36 output | A0 |
| MQ-2 analog output | A1 |
| MOSFET gate (fan) | D3 |
| LCD I2C | SDA / SCL |

## Setup

1. Install the **LiquidCrystal I2C** library in the Arduino IDE.
2. Open `ventilasi_otomatis.ino`, select your board and port, and upload.
