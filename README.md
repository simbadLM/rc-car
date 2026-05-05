# UDP & Computer Vision RC Car

This project involves designing and building a scalable RC car from scratch, featuring 3D printed parts and a modular architecture. While inspired by existing autonomous vehicle projects, this implementation focuses on low-latency network control and progressive autonomy.

The development follows a staged roadmap, starting with manual control via UDP networking and evolving into a fully autonomous vehicle using computer vision.

## Project Roadmap

The project is divided into three distinct development phases. This branch currently represents **v1**.

* **v1 (Current step): UDP Control**
    * Implémentation of the **UDP (User Datagram Protocol)** communication layer.
    * Remote manual control of steering (servo) and acceleration (DC motors/ESC).
    * Focus: Achieving minimal latency for real-time responsiveness.

* **v2: Lane Keeping (Autonomy)**
    * Hardware integration of the **Raspberry Pi 4** and **Pi Camera Module v2.1**.
    * Computer Vision algorithms to detect track lines.
    * Autonomous steering and speed control to stay within lane boundaries.

* **v3: Object Detection**
    * Advanced image processing capabilities.
    * Specific detection and tracking of a **Red Ball**.
    * Logic for object following or obstacle avoidance.

## 📂 Repository Structure

* `/arduino`: Contains the firmware code for the microcontrollers (ESP32/Arduino) to handle motor drivers and UDP packets.
* `/3d_printing`: 3mf files and models for the custom chassis, motor mounts, and camera brackets.
* `/readme_imgs`: Images and diagrams used for documentation.

## 🛠️ Hardware Components

Below is the list of key components used or planned for the different versions:

**Compute & Vision (v2 & v3)**
* [Raspberry Pi 4 Model B](https://www.raspberrypi.com/products/raspberry-pi-4-model-b/): The brain for high-level logic and image processing.
* [PiCamera v2.1](https://amzn.eu/d/9oRUHw3): On-board camera for lane and object detection.

**Drive & Control (v1)**
* **Microcontroller (ESP32):** Handles WiFi connection and UDP packet parsing to drive motors.
* [TT Motors](https://amzn.eu/d/18QKg2z) (x4): Gearbox motors for the wheels.
* [L298N Mini](https://amzn.eu/d/cQw7e1T) (or equivalent): Motor driver for the DC motors.
* [Servo Motor](https://amzn.eu/d/5htsI2w): Controls the steering mechanism.

**Power & Power Management**
* [2S LiPo Battery](https://amzn.eu/d/9X1NhUL): Main power source for the vehicle.
* **Voltage Regulators (Buck Converters):** To step down voltage for the Raspberry Pi (5V) and Servos/Microcontroller.

## 💻 Software Architecture (v1)

The current version utilizes a Client-Server architecture over **UDP** to ensure low-latency control, which is critical for driving.

1.  **Controller (PC/Script):** Captures user input (keyboard/joystick), formats the data (Steering Angle, Throttle), and broadcasts it via UDP packets.
2.  **Receiver (Car):** The code in `/arduino` listens on a specific port, parses the incoming datagrams, and adjusts the PWM signals for the motors and servo instantly.

## 🚀 Getting Started

### Prerequisites
* **Arduino IDE** (with ESP32 board manager installed).
* **Python 3.x** (for the controller script).
* 3D Printer (if printing parts from `/3d_printing`).

### Installation & Usage (v1)
1.  **Hardware Assembly:** Follow the schematics to assemble the printed parts and electronics.
2.  **Firmware:** Open the project in `/arduino`, update the WiFi credentials, and flash it to your ESP32.
3.  **Controller:**
    * Connect your computer to the same WiFi network.
    * Run the Python controller script (ensure you have the correct IP address of the ESP32).
    ```bash
    python main_controller.py
    ```
4.  **Drive:** Use the defined keys/joystick to control the vehicle.

---
*Inspired by the [Autonomous RC Car](https://github.com/RedaAlb/old-auto-rc-car) project.*