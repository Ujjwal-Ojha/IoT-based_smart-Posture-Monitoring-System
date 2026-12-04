# IoT Based Smart Posture Monitoring and Cognitive Well-being System

An IoT-based wearable posture monitoring and correction system developed using ESP32 and MPU6050 to detect incorrect sitting posture in real time, provide instant buzzer alerts, and enable cloud-based posture monitoring and historical analysis.

## 📌 Project Overview

Poor sitting posture caused by prolonged sitting, studying, and continuous computer usage can lead to back pain, neck strain, muscular discomfort, and fatigue.

This project presents a smart wearable posture monitoring system that continuously measures body orientation using an MPU6050 sensor. The ESP32 processes the sensor readings and determines whether the user's posture is correct or incorrect based on a predefined angular threshold.

When incorrect posture is detected, an audible alert is generated through a buzzer, reminding the user to correct their sitting position.

The system also integrates IoT connectivity for remote monitoring, data logging, and historical posture analysis through ThingSpeak and a web application.

## 🎯 Project Objectives

- Monitor body posture in real time using motion sensors.
- Detect incorrect sitting posture based on pitch angle measurements.
- Generate immediate audible alerts when poor posture is detected.
- Transmit posture data wirelessly using ESP32 Wi-Fi connectivity.
- Enable real-time and historical posture monitoring.
- Promote posture awareness and healthier sitting habits.

## 🛠️ Hardware Components

| Component | Function |
|---|---|
| ESP32 | Main microcontroller and Wi-Fi communication |
| MPU6050 | Accelerometer and gyroscope for motion and orientation measurement |
| Buzzer | Audible alert for incorrect posture |
| 18650 Li-ion Battery | Portable power supply |
| TP4056 Charging Module | Rechargeable battery charging |
| XL6009 Converter | DC-DC voltage conversion |

## 💻 Software and Technologies

- **Arduino IDE:** ESP32 firmware development and programming.
- **Embedded C/C++:** Sensor interfacing and posture detection logic.
- **ThingSpeak:** Cloud data storage, visualization, and historical monitoring.
- **Web Application:** Live posture monitoring and historical data analysis.
- **Wi-Fi:** Wireless communication between ESP32 and cloud services.

## ⚙️ Working Principle

1. **Sensor Data Acquisition:** The MPU6050 continuously measures acceleration and angular velocity to determine body orientation.

2. **Data Processing:** The ESP32 receives and processes the sensor readings to calculate the posture angle.

3. **Posture Detection:** The calculated angle is compared against a predefined threshold of 60°.

4. **Alert Generation:** When the measured angle falls below 60°, the system identifies incorrect posture and activates the buzzer. Otherwise, the buzzer remains inactive.

5. **Cloud Communication:** The ESP32 transmits posture measurements and status information to ThingSpeak through Wi-Fi.

6. **Data Visualization:** The web application and ThingSpeak dashboard allow users to monitor current posture readings and analyze historical posture trends.

## 📐 Posture Detection Logic

The system uses a predefined angular threshold to classify sitting posture.

| Pitch Angle | Posture Status |
|---|---|
| Below 60° | Incorrect Posture |
| 60°–87° | Good Posture Zone |
| Above 87° | Outside the defined good posture zone |

The posture classification is based on the project's implemented angular threshold and monitoring configuration.

## 🔌 System Architecture

**MPU6050 Sensor → ESP32 Microcontroller → Posture Detection → Buzzer Alert**

The ESP32 also transmits the processed posture information through Wi-Fi to ThingSpeak and the web monitoring interface.

## 📊 Results and Observations

The developed system was tested under different body orientations to evaluate its posture detection functionality.

Some observed pitch angle readings include:

| Measured Angle | Interpretation |
|---|---|
| 74.8° | Correct sitting posture |
| 57.2° | Incorrect sitting posture |
| 53.1° | Incorrect sitting posture |
| 38.1° | Significant forward bending |
| 5.6° | Extreme forward bending |

### One-Hour Posture Analysis

During a one-hour observation period:

- Total samples collected: 19
- Samples in good posture zone: 7
- Good posture percentage: Approximately 37%
- Incorrect posture percentage: Approximately 63%

These observations demonstrate the system's ability to monitor posture variations and maintain a historical record of posture behaviour.

## 📷 Project Demonstration

### Hardware Implementation
<!-- Add hardware setup photograph here -->

### Circuit Diagram
<!-- Add circuit diagram here -->

### Web Application Dashboard
<!-- Add web dashboard screenshot here -->

### ThingSpeak Cloud Dashboard
<!-- Add ThingSpeak dashboard screenshot here -->

## 📁 Repository Structure

```text
iot-smart-posture-monitoring-system/
│
├── Code/
│   ├── README.md
│   └── posture_monitoring.ino
│
├── Circuit_Diagram/
│   ├── README.md
│   └── circuit_diagram.png
│
├── Images/
│   ├── README.md
│   ├── hardware_setup.jpg
│   ├── web_dashboard.png
│   └── thingspeak_dashboard.png
│
├── Documentation/
│   ├── README.md
│   └── project_report.pdf
│
└── README.md
```

## 🚀 Future Scope

- Integration of Artificial Intelligence and Machine Learning for advanced posture analysis.
- Improved motion tracking using advanced 9-axis IMU sensors.
- Long-term cloud-based posture analytics and personalized feedback.
- Development of a dedicated mobile application.
- Integration of gesture and movement recognition.
- Enhanced wireless communication and remote monitoring capabilities.

## 🌍 Applications

- Personal posture monitoring.
- Educational institutions and student study environments.
- Office ergonomics and workplace wellness.
- Wearable healthcare support systems.
- Motion tracking and orientation monitoring applications.

## 👥 Project Team

**Developed by:**

- Riya Mangal
- Siddharth Garg
- Ujjwal Ojha

**Project Supervisor:** Dr. Rohit Tripathi

**Department:** Electronics Engineering (Specialization in IoT)

**Institution:** J. C. Bose University of Science and Technology, YMCA, Faridabad.

## 📚 Project Documentation

The detailed project report, including the system setup, circuit diagram, component descriptions, flowchart, experimental results, and references, is available in the `Documentation` folder.

## 📌 Project Status

**Status: Completed**

This project demonstrates the integration of embedded systems, motion sensing, wireless communication, and cloud-based monitoring to develop a practical IoT-based posture awareness solution.
