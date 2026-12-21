# AUTOMATIC-CLOTHES-HANGER-SYSTEM-USING-IOT-AND-MOBILE-
group project
# Automated Clothes Hanger System Using IoT and Mobile Application

## 1. Project Overview

The **Automated Clothes Hanger System Using IoT and Mobile Application** is an intelligent clothes monitoring system designed to protect clothes from unexpected weather changes.

The system uses an ESP32 microcontroller connected to different sensors to monitor environmental conditions, including rain, temperature, humidity, and light intensity.

Based on the collected sensor data, the system automatically controls the clothes hanger to open or close depending on weather conditions. It also provides a mobile application developed using Flutter, allowing users to monitor environmental conditions, receive notifications, and control the system remotely.

The system supports both Automatic Mode and Manual Mode, providing flexibility and convenience for users.

## 2. Project Objectives

The main objectives of this project are:

- To develop an intelligent clothes hanger system using IoT technology.
- To protect clothes from rain and unfavorable environmental conditions.
- To monitor temperature, humidity, and light intensity.
- To automate the opening and closing of the clothes hanger.
- To develop a mobile application for remote monitoring and control.
- To provide notifications about environmental changes.
- To support both automatic and manual operating modes.

## 3. Technologies and Components

### Hardware Components

- ESP32-WROOM-32 Microcontroller
- DHT11 Temperature and Humidity Sensor
- Rain Sensor
- LDR (Light Dependent Resistor) Sensor
- Servo Motor
- 16x2 LCD Display with I2C Module
- Buzzer
- Green LED
- Red LED
- Manual ON/OFF Switch
- Connecting Wires and Power Supply

### Software and Technologies

- Arduino IDE – For ESP32 programming.
- Flutter – For developing the mobile application.
- Dart – Programming language used for Flutter.
- Firebase Realtime Database – For communication and data synchronization between the ESP32 and mobile application.
- Internet of Things (IoT) – For remote monitoring and control.

## 4. Main System Features

### 4.1 Automatic Mode

In Automatic Mode, the system continuously monitors environmental conditions using the connected sensors.

- When rain is detected, the clothes hanger automatically closes to protect clothes.
- When light intensity becomes too low, the system responds according to its programmed conditions.
- Temperature and humidity are monitored continuously.
- The system sends relevant environmental information to Firebase.

### 4.2 Manual Mode

Manual Mode allows users to control the clothes hanger without depending on automatic weather conditions.

Users can switch between operating modes and control the system through the physical switch or mobile application.

### 4.3 Mobile Application

The Flutter mobile application provides:

- Real-time environmental monitoring.
- Temperature and humidity readings.
- Rain condition monitoring.
- Light intensity monitoring.
- Remote system control.
- Automatic and Manual Mode selection.
- Notifications about environmental conditions.

### 4.4 LCD Display

The LCD displays environmental information and system status, allowing users to monitor the system directly without opening the mobile application.

### 4.5 Alert System

The system uses LEDs and a buzzer to provide local alerts when certain environmental conditions are detected.

## 5. System Architecture

The system consists of three main parts:

1. **Sensing Unit:** Collects environmental information using the DHT11, rain sensor, and LDR sensor.
2. **Processing and Control Unit:** The ESP32 processes sensor readings and controls the servo motor, LCD, LEDs, and buzzer.
3. **Mobile Application and Cloud Unit:** Firebase Realtime Database synchronizes system information between the ESP32 and Flutter application.

## 6. Project Structure

The project contains the following main components:

- **ESP32 Code:** Contains the microcontroller programming and sensor control logic.
- **Flutter Application:** Contains the mobile application's source code and user interface.
- **Firebase Configuration:** Contains the configuration required to connect the application and ESP32 to Firebase.

## 7. How the System Works

1. The sensors collect environmental data.
2. The ESP32 reads and processes the sensor values.
3. The system checks the selected operating mode.
4. In Automatic Mode, the ESP32 makes decisions based on environmental conditions.
5. The servo motor controls the opening and closing of the clothes hanger.
6. Environmental readings and system status are synchronized with Firebase.
7. The mobile application displays the information and provides remote control.
8. The LCD and alert components provide local feedback.

## 8. Installation and Setup

### ESP32 Setup

1. Install Arduino IDE.
2. Install the required ESP32 board support.
3. Install the necessary Arduino libraries.
4. Open the ESP32 source code.
5. Configure your Wi-Fi and Firebase credentials.
6. Connect the ESP32 to your computer.
7. Select the appropriate ESP32 board and COM port.
8. Upload the code.

### Flutter Application Setup

1. Install Flutter SDK.
2. Install Android Studio or Visual Studio Code.
3. Open the Flutter project folder.
4. Run the following command:

```bash
flutter pub get
```

5. Configure Firebase for the Flutter application.
6. Connect an Android device or start an emulator.
7. Run the application:

```bash
flutter run
```

## 9. Project Purpose

This project demonstrates the practical application of Internet of Things (IoT) technology in everyday household activities. By integrating environmental sensors, an ESP32 microcontroller, Firebase, and a Flutter mobile application, the system provides an intelligent and convenient solution for monitoring and protecting clothes from changing weather conditions.

## 10. Developers

**Graduation Project**

Faculty of Computer Application  
Jamhuriya University of Science and Technology  
Mogadishu, Somalia

**Project:** Automated Clothes Hanger System Using IoT and Mobile Application.
