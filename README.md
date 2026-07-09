# ENG-GROUP-44-FINAL
This repository contains all the project setup &amp; logic code for the final year project of engineering group 44 (UICT) titled "Fault Detection &amp; Alert System for overhead transmission lines using IoT connectivity (LoRaWAN) in Uganda

# Prototype Setup Explanation

1. FAULT DETECTION UNIT
## Components Used

The sensor node comprises the following components:

* Arduino Uno R3
* RFM95W-915S2 LoRa Transceiver Module (915 MHz)
* Three ACS712 30 A Current Sensors
* Three DC Voltage Sensor Modules
* Flame Sensor Module
* Three 12 V, 5 W DC Lamps (representing the three phases)
* 12 V DC Power Supply
* Connecting wires

---

# 1. Arduino Uno R3

The **Arduino Uno R3** acts as the main controller of the sensor node. It continuously reads data from all connected sensors, analyses the measurements to determine whether a fault has occurred, and transmits the fault information to the LoRa gateway.

The Arduino Uno performs the following functions:

* Reads current values from the ACS712 current sensors.
* Reads voltage values from the voltage sensor modules.
* Monitors the flame sensor for fire detection.
* Identifies the type of fault based on programmed threshold values.
* Packages the sensor readings into a LoRa message.
* Sends the fault message through the RFM95 LoRa module.

The Uno was selected because it provides adequate analog and digital input pins, low power consumption, and sufficient processing capability for real-time monitoring.

---

# 2. RFM95W-915S2 LoRa Module

The **RFM95W-915S2** provides long-range wireless communication between the sensor node and the gateway.

Once the Arduino detects a fault, it transmits the measured parameters through the LoRa module operating at **915 MHz**.

The module communicates with the Arduino Uno via the **SPI interface**.

### SPI Connections

| RFM95 Pin | Arduino Uno Pin | Function            |
| --------- | --------------- | ------------------- |
| SCK       | D13             | SPI Clock           |
| MISO      | D12             | Master In Slave Out |
| MOSI      | D11             | Master Out Slave In |
| NSS (CS)  | D10             | Chip Select         |
| RESET     | D9              | Module Reset        |
| DIO0      | D2              | Interrupt           |
| GND       | GND             | Ground              |
| 3.3 V     | 3.3 V           | Power Supply        |

The LoRa module enables reliable long-distance communication while consuming very little power.

---

# 3. ACS712 30 A Current Sensors

Three **ACS712 30 A Hall-effect current sensors** are connected in series with each of the three simulated transmission line phases.

Each sensor measures the current flowing through one phase.

### Sensor Allocation

| Sensor   | Phase   |
| -------- | ------- |
| ACS712 A | Phase A |
| ACS712 B | Phase B |
| ACS712 C | Phase C |

The analog outputs of the sensors are connected to the Arduino analog inputs.

| Arduino Pin | Sensor           |
| ----------- | ---------------- |
| A0          | Current Sensor A |
| A1          | Current Sensor B |
| A2          | Current Sensor C |

These sensors are used to detect:

* Normal load current
* Open-circuit faults
* Over-current conditions
* Line-to-line faults
* Line-to-ground faults

---

# 4. Voltage Sensor Modules

Three voltage sensor modules continuously monitor the voltage across each simulated transmission line phase.

Each voltage sensor is connected in parallel with its respective load.

### Sensor Allocation

| Sensor           | Phase   |
| ---------------- | ------- |
| Voltage Sensor A | Phase A |
| Voltage Sensor B | Phase B |
| Voltage Sensor C | Phase C |

The analog outputs are connected to the Arduino.

| Arduino Pin | Voltage Sensor   |
| ----------- | ---------------- |
| A3          | Voltage Sensor A |
| A4          | Voltage Sensor B |
| A5          | Voltage Sensor C |

The voltage sensors enable detection of:

* Voltage loss
* Open circuit conditions
* Line-to-ground faults
* Voltage imbalance
* Supply interruption

---

# 5. Flame Sensor

A digital flame sensor is included to detect fire occurrences that may result from electrical faults.

The flame sensor continuously monitors infrared radiation produced by flames.

### Connections

| Flame Sensor Pin | Arduino Pin |
| ---------------- | ----------- |
| VCC              | 5 V         |
| GND              | GND         |
| Digital Output   | D7          |

Whenever fire is detected, the Arduino immediately classifies the event as a fire fault and transmits an emergency message to the gateway.

---

# 6. Simulated Three-Phase Loads

The prototype uses **three 12 V, 5 W DC lamps** to simulate the three phases of a transmission line.

Each lamp represents an independent transmission line conductor.

The lamps serve several purposes:

* Simulate normal electrical loading.
* Provide visual indication of power availability.
* Allow intentional creation of faults during testing.
* Enable monitoring of current and voltage changes.

The three lamps are labelled:

* Lamp A
* Lamp B
* Lamp C

---

# 7. Power Supply

The sensor node is powered using a regulated **12 V DC power supply**.

From the circuit diagram:

* The lamps are supplied with **12 V DC**.
* The Arduino Uno receives a regulated **5 V supply**.
* The voltage sensors and flame sensor also operate from the 5 V supply.
* The LoRa module operates at **3.3 V**.
* All components share a common ground to ensure accurate sensor measurements and reliable communication.

---

# 8. Fault Detection Process

The Arduino continuously executes the following sequence:

1. Read the three current sensor outputs.
2. Read the three voltage sensor outputs.
3. Read the flame sensor status.
4. Compare all measured values with predefined threshold values.
5. Determine the operating condition of each phase.
6. Classify the detected fault.
7. Create a LoRa data packet containing:

   * Current values
   * Voltage values
   * Fault type
   * Flame sensor status
   * GPS location (if integrated)
8. Transmit the packet through the RFM95 LoRa module.
9. Return to continuous monitoring.

---


# 9. Data Flow Diagram

```text
12 V Power Supply
        │
        ▼
 Three Simulated Transmission Lines
 (Lamp A, Lamp B, Lamp C)
        │
        ├──────────────┐
        │              │
        ▼              ▼
Current Sensors   Voltage Sensors
        │              │
        └──────┬───────┘
               ▼
         Arduino Uno R3
               ▲
               │
        Flame Sensor
               │
               ▼
     Fault Detection Algorithm
               │
               ▼
     RFM95 LoRa Transmitter
               │
        Wireless Transmission
               ▼
       LoRaWAN Gateway Unit
```

---

# 10. Operational Summary
The Fault Detection Sensor Node serves as the primary monitoring unit of the prototype. It continuously acquires current, voltage, and fire detection data from the simulated three-phase transmission line using the ACS712 current sensors, voltage sensor modules, and flame sensor. The Arduino Uno processes these measurements to identify fault conditions such as open circuits, line-to-ground faults, line-to-line faults and fire incidents. Upon detecting an abnormal condition, the Arduino formats the sensor data into a LoRa message and transmits it through the RFM95W-915S2 transceiver operating at 915 MHz. This information is received by the LoRaWAN gateway, enabling real-time remote monitoring, rapid fault identification, and timely maintenance intervention.


## GATEWAY UNIT #3
### Components Used

The gateway consists of the following major components:

* **Arduino Mega 2560**
* **RFM95W-915S2 LoRa Transceiver Module (915 MHz)**
* **ESP8266 NodeMCU Wi-Fi Module**
* **5 V Power Supply**
* Connecting wires

---

## 1. Arduino Mega 2560

The **Arduino Mega 2560** serves as the central controller of the gateway. Its main responsibilities include:

* Receiving fault packets from the LoRa module.
* Decoding and processing received information.
* Communicating with the ESP8266 NodeMCU.
* Triggering alarms (such as a buzzer) whenever a fault message is received.
* Forwarding data for cloud storage and visualization.

The Mega was selected because it provides:

* Multiple hardware serial ports
* Large program memory
* Sufficient digital I/O pins
* Dedicated SPI interface for the LoRa module

---

## 2. LoRa Module (RFM95W-915S2)

The **RFM95W-915S2** is the wireless communication module operating at **915 MHz**.

Its function is to receive long-range wireless packets transmitted by the remote sensor node installed on the transmission line.

The module communicates with the Arduino Mega through the **SPI interface**.

### SPI Connections

| RFM95 Pin | Arduino Mega Pin | Function            |
| --------- | ---------------- | ------------------- |
| SCK       | D52 (SCK)        | SPI Clock           |
| MISO      | D50 (MISO)       | Master In Slave Out |
| MOSI      | D51 (MOSI)       | Master Out Slave In |
| NSS (CS)  | D53              | Chip Select         |
| RESET     | D9               | Module Reset        |
| DIO0      | D2               | Interrupt Pin       |
| GND       | GND              | Ground              |
| 3.3 V     | 3.3 V Supply     | Power               |

The SPI interface enables fast communication between the Mega and the LoRa transceiver.

---

## 3. ESP8266 NodeMCU

The **ESP8266 NodeMCU** provides Wi-Fi connectivity.

After the Arduino Mega receives and processes LoRa messages, the information is transmitted to the NodeMCU using serial communication.

The NodeMCU then uploads the information to an IoT cloud platform such as **ThingSpeak** or **Blynk IoT**.

Typical transmitted information includes:

* Fault type
* Phase affected
* Current value
* Voltage value
* GPS coordinates
* Date and time of occurrence

### Serial Connections

| NodeMCU | Arduino Mega |
| ------- | ------------ |
| RX      | TX1 (Pin 18) |
| TX      | RX1 (Pin 19) |
| GND     | GND          |
| VIN     | +5 V         |

The Mega uses its dedicated **Serial1** port, leaving the USB serial port available for programming and debugging.

---

## 4. Power Supply

The gateway is powered from a regulated **5 V DC source**.

From the diagram:

* The **Arduino Mega** receives the 5 V supply.
* The **NodeMCU VIN** pin is connected to the same 5 V source.
* All modules share a **common ground (GND)**.

A common ground is essential for proper communication between the Mega, LoRa module, and NodeMCU.

---

## 5. Communication Flow

The operation of the gateway follows the sequence below:

1. The remote sensor node continuously monitors the transmission line.
2. When a fault is detected, the sensor node packages the fault information into a LoRa packet.
3. The packet is transmitted wirelessly using the RFM95 LoRa transmitter.
4. The gateway's RFM95 receiver captures the transmitted packet.
5. The Arduino Mega reads the received data through the SPI interface.
6. The Mega decodes the packet and determines the fault type.
7. The processed information is sent through **Serial1** to the NodeMCU.
8. The NodeMCU connects to a Wi-Fi network and uploads the data to the cloud platform.
9. The cloud platform displays the fault information for remote monitoring.
10. The Arduino Mega can simultaneously activate a local alarm (buzzer) to alert nearby personnel.

---

## 6. Data Flow Diagram

```text
Sensor Node
 (Arduino Uno + Sensors)
          │
          │
      LoRa Transmission
          │
          ▼
RFM95 LoRa Receiver
          │
          │ SPI
          ▼
Arduino Mega 2560
          │
          │ UART (Serial1)
          ▼
ESP8266 NodeMCU
          │
          │ Wi-Fi
          ▼
ThingSpeak / Blynk IoT Cloud
          │
          ▼
Remote User Dashboard
```

---

## 7. Operational Summary

The gateway acts as the communication bridge between the remote monitoring station and the sensor node. It receives fault information via LoRa, processes the incoming data using the Arduino Mega, and forwards the information through the ESP8266 NodeMCU to an internet-based monitoring platform. This arrangement enables real-time fault reporting over long distances while keeping power consumption at the sensor node low. The use of LoRa communication provides reliable long-range transmission, whereas the NodeMCU extends the system to the Internet of Things (IoT), allowing maintenance personnel to monitor transmission line conditions remotely and respond quickly to faults.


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
