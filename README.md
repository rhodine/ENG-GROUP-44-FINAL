# ENG-GROUP-44-FINAL
This repository contains all the project setup &amp; logic code for the final year project of engineering group 44 (UICT) 

## PROJECT TITLE: Fault Detection &amp; Alert System in overhead transmission lines using IoT connectivity (LoRaWAN) in Uganda

## PROBLEM
Frequent faults on Uganda’s overhead transmission lines cause prolonged power outages.
 Existing methods such as SCADA and manual inspections are complex, costly, slow and imprecise.
 Power instability affects businesses and contributes to significant economic losses. ( 5 -10% according to World bank)
 Maintenance crews face delays and safety risks during fault localization.
 
## SOLUTION
 Developing an IoT-based real-time fault detection and alert system using LoRaWAN.
 Deploy sensor nodes to monitor current & voltage
 Transmit data through LoRaWAN gateways to a cloud dashboard and IoT mobile app.
 Provide instant alerts to maintenance crews and precise fault localization for rapid response.
This will benefit final consumers by providing reliable power reducing losses and increase power demand for UETCL


## Prototype Setup Instructions

## 1. FAULT DETECTION UNIT
# Components Used

The sensor node comprises the following components:

* Arduino Uno R3
* RFM95W LoRa Transceiver Module (915 MHz)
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

# 2. RFM95W LoRa Module

The **RFM95W** provides long-range wireless communication between the sensor node and the gateway.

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
   * GPS coordinates (already included in the code specifically for this prototype)
     
8. Transmit the packet through the RFM95 LoRa module.
9. Return to continuous monitoring.


# 9. Operational Summary
The Fault Detection Sensor Node serves as the primary monitoring unit of the prototype. It continuously acquires current, voltage, and fire detection data from the simulated three-phase transmission line using the ACS712 current sensors, voltage sensor modules, and flame sensor. The Arduino Uno processes these measurements to identify fault conditions such as open circuits, line-to-ground faults, line-to-line faults and fire incidents. Upon detecting an abnormal condition, the Arduino formats the sensor data into a LoRa message and transmits it through the RFM95W-915S2 transceiver operating at 915 MHz. This information is received by the LoRaWAN gateway, enabling real-time remote monitoring, rapid fault identification, and timely maintenance intervention.


## GATEWAY UNIT
### Components Used

The gateway consists of the following major components:

* **Arduino Mega 2560**
* **RFM95W LoRa Transceiver Module (915 MHz)**
* **ESP8266 NodeMCU Wi-Fi Module**
* Connecting wires


## 1. Arduino Mega 2560

The **Arduino Mega 2560** serves as the central controller of the gateway. Its main responsibilities include:

* Receiving fault packets from the LoRa module.
* Decoding and processing received information.
* Communicating with the ESP8266 NodeMCU.
* Forwarding data to IoT app and server for visualization.

The Mega was selected because it provides:

* Multiple hardware serial ports
* Large program memory
* Sufficient digital I/O pins
* Dedicated SPI interface for the LoRa module

---

## 2. LoRa Module (RFM95W)

The **RFM95W** is the wireless communication module operating at **915 MHz**.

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

The NodeMCU then uploads the information to an IoT cloud platform such as **ThingSpeak** and **Blynk IoT**.

Typical transmitted information includes:

* Fault type
* Phase affected
* Current value
* Voltage value
* GPS coordinates
* Date and time of occurrence on ThingSpeak server

### Serial Connections

| NodeMCU | Arduino Mega |
| ------- | ------------ |
| RX      | TX1 (Pin 18) |
| TX      | RX1 (Pin 19) |
| GND     | GND          |
| VIN     | +5 V         |

The Mega uses its dedicated **Serial1** port, leaving the USB serial port available for programming and debugging.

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


## POWER CONNECTION SETUP
Connect the power adapter from the socket: 
- The live wire of the adapter has thick horizontal white strips. Connect it to the Live terminal (the 3 screws on the left) 
- The neutral wire of the adapter is purely black. Connect it to the Neutral terminal (the 3 screws on the right)

## FAULT DETECTION UNIT (SENSOR NODE)
- Power the Arduino Uno via USB programming port using a PC
- All ACS712 current sensors should indicate a red light when on

 ## GATEWAY UNIT
  -  Power the Arduino Mega 2560 via USB programming port using a PC

## BLYNK IOT SETUP
* NOTE: Make sure you install the NodeMCU drivers from the file titled "CP210xVCPInstaller_64.exe" *
  

## Step 1: Create a Blynk Account

1. Download the **Blynk IoT** app from the Google Play Store or Apple App Store.
2. Open the app.
3. Sign up using your email address.
4. Verify your email.
5. Log in to the app.

---

## Step 2: Create a New Template

1. Tap **Developer Zone**.
2. Select **Templates**.
3. Tap **New Template (+)**.

Fill in the following:

* **Template Name:** Fault Detection System
* **Hardware:** ESP8266
* **Connection Type:** WiFi

Tap **Done**.

---

## Step 3: Create a Device

1. Open the template you created.
2. Tap **Create Device**.
3. Give it a name such as:

```
LoRaWAN fault system
```

4. Tap **Create**.

Blynk automatically generates:

* Template ID
* Device Name
* Authentication Token

Keep these safe—they will be used in your NodeMCU program.

---

## Step 4: Create Datastreams

Inside the template, open **Datastreams** and create Virtual Pins.

| Name            | Virtual Pin | Data Type |
| --------------- | ----------- | --------- |
| Phase A Current | V0          | Double    |
| Phase B Current | V1          | Double    |
| Phase C Current | V2          | Double    |
| Phase A Voltage | V3          | Double    |
| Phase B Voltage | V4          | Double    |
| Phase C Voltage | V5          | Double    |
| Fault Status    | V6          | String    |
| Fire Status     | V7          | String    |
| GPS Latitude    | V8          | Double    |
| GPS Longitude   | V9          | Double    |


These virtual pins match the values your Arduino Mega sends to the NodeMCU.

---

## Step 5: Design the Dashboard

Go to the **Web Dashboard** or the **Mobile Dashboard** and add widgets.

Recommended layout:

| Widget | Datastream |
| ------ | ---------- |
| Gauge  | V0         |
| Gauge  | V1         |
| Gauge  | V2         |
| Gauge  | V3         |
| Gauge  | V4         |
| Gauge  | V5         |
| Label  | V6         |
| LED    | V7         |
| Map    | V8 & V9    |
| LED    | V10        |

You can also use **Value Display** widgets for current and voltage readings and **Event Notifications** for faults.

---


## Step 7: Install Required Libraries

In the Arduino IDE, install:

* Blynk
* ESP8266 Boards
* ESP8266WiFi

---

## Step 8: Upload the NodeMCU Program

Your NodeMCU should:

1. Connect to Wi-Fi.
2. Connect to the Blynk Cloud.
3. Receive serial data from the Arduino Mega.
4. Parse the received data.
5. Update the Blynk datastreams.


    ## THINGSPEAK
  - Open https://thingspeak.mathworks.com/ in a browser (Microsoft Edge recommended)
  - create an account, create a channel and obtain an API key. This key is required to write data to your channel. Fill it in the NodeMCU code in the indicated setup section
  - Add visualisations in your channel in the order IA, IB, IC, VA, VB, VC, Fire

  - After setup, you should be able to view the readings on both the server and the application.
