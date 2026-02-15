# IoT-Enabled Smart Elevator System

This project is a smart elevator prototype controlled using voice commands, 
a mobile application, and a keypad. The system is designed using Arduino Mega 
as the main controller.

## Features
- Voice-controlled elevator using voice recognition module
- Face recognition for secure access to restricted floors
- Mobile app control using ESP8266 and Blynk
- Manual control using keypad
- Automatic elevator door using servo motor
- Overload detection using sensor
- Floor detection using ultrasonic sensors
- Floor display using 7-segment display

## Hardware Components
- Arduino Mega 2560
- ESP8266 Wi-Fi Module
- ESP32-CAM
- Voice Recognition Module
- Ultrasonic Sensors
- DC Motor
- L298N Motor Driver
- Servo Motor
- Keypad
- Buzzer
- 7-Segment Display

## Software Used
- Arduino IDE
- Embedded C / Arduino C++
- Blynk Mobile Application

## Working Principle
The Arduino Mega acts as the central controller of the system. 
It receives commands from the mobile app through ESP8266, voice commands 
from the voice recognition module, or manual input from the keypad. 
Based on the input, the elevator moves to the selected floor using 
ultrasonic sensors for position detection. Face recognition is used 
to allow or restrict access to secure floors.

## Applications
- Smart buildings
- Hospitals
- Shopping malls
- Assistive systems for disabled users
