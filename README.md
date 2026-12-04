# Smart Irrigation IoT System

## Description
This project is an intelligent irrigation system based on IoT. It aims to automate irrigation according to soil moisture levels and reduce water waste.

## Components
- ESP32 DevKit V4
- DHT22 Sensor
- Potentiometer
- Relay Module
- Green and Red LEDs
- LCD 16x2 I2C

## Technologies
- ESP32
- Wokwi
- Blynk IoT
- Wi-Fi

## How It Works
The potentiometer simulates soil moisture. The ESP32 reads the value and compares it with a predefined threshold.

- Dry soil: Relay ON.
- Sufficiently humid soil: Relay OFF.

The DHT22 measures air temperature and humidity.

## Blynk Virtual Pins
- V0: Soil Moisture
- V1: Temperature
- V2: Air Humidity
- V3: Pump Status

## Simulation
The project is simulated using Wokwi. No physical soil moisture sensor or water pump is used.

## Author
Siwar Arbi
