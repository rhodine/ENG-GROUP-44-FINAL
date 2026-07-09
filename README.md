# ENG-GROUP-44-FINAL
This repository contains all the project setup &amp; logic code for the final year project of engineering group 44 (UICT) titled "Fault Detection &amp; Alert System for overhead transmission lines using IoT connectivity (LoRaWAN) in Uganda

**SETUP**
FAULT DETECTION UNIT
- Power the Arduino Uno via USB using a PC
- All ACS712 current sensors should indicate a red light when on

  GATEWAY UNIT
  -  Power the Arduino Mega 2560 via USB using a PC

WIFI MODULE + SERVER CONNECTIONS
Make sure you install the node MCU drivers from the file titled "CP210xVCPInstaller_64.exe"
  - Download the Blynk IoT app from Play Store and create an account. The BLYNK_AUTH_TOKEN, BLYNK_TEMPLATE_ID & BLYNK_TEMPLATE_NAME will be required in the nodeMCU (WiFi module) code
  - Open a browser, search for 'ThingSpeak by MathWorks', create an account and obtain an API key. ThIS key will also be required in the nodeMCU code

  - After setup, you should be able to view the readings on both the server and the application.
