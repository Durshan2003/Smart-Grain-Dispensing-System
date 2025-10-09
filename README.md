# 🌾⚙️ **Smart Grain Dispensing System**

**Smart Grain Dispensing System** is an Arduino-based automated prototype developed as part of the **Higher National Diploma in Software Engineering (HNDE – Robotics)** program at the **National Institute of Business Management (NIBM), Sri Lanka**.

This project aims to modernize grain distribution in supermarkets and grocery stores by automating the weighing and dispensing process — improving accuracy, speed, and user convenience.

---

## 🚀 **Project Overview**

Manual grain weighing is still common in many retail shops 🏪, but it’s time-consuming ⏱️, error-prone ❌, and inefficient.  
To overcome these challenges, we designed a **Smart Grain Dispensing System** that allows customers to automatically measure and collect grains with high precision and minimal human effort.

The system combines **mechanical, electronic, and software engineering** principles to deliver an accurate, user-friendly, and energy-efficient solution for automated grain dispensing.

---

## ⚙️ **System Features**

### 🔧 **Core Functionalities**
- 📊 **Accurate Grain Measurement** — Uses a load cell with HX711 module for precise weighing (±10g up to 1kg).
- 🤖 **Automated Dispensing** — Servo motor controls grain release based on user input.
- 🧠 **User Input Interface** — Keypad allows the user to select grain type and required quantity.
- 📟 **LCD Display** — Shows selected grain type, input quantity, and system status.
- 🛑 **Auto Stop Function** — Dispensing halts automatically when target weight is reached.
- 🧩 **Cup Detection Sensor** — IR sensor ensures the measuring cup is placed correctly before dispensing.
- 🔋 **Low Power Operation** — Operates efficiently on battery power with buck converter voltage regulation.

---

## 📊 **Performance Evaluation**

| Parameter | Expected Result | Observed Result |
|-----------|----------------|----------------|
| **Weight Accuracy** | ±50g | ±10g |
| **Dispensing Speed** | 100g ≤ 10s | 100g in ~8s |
| **Power Consumption** | ≤ 5W | ~4.6W |
| **Operation Duration** | Stable for 1hr+ | Passed |
| **Cup Detection** | Auto stop if no cup | ✅ Functional |

---

## 💡 **Future Improvements**
- 🤖 **Automated Packaging System** — Seal grains after dispensing for hygiene & convenience.
- 🌐 **IoT & Mobile App Integration** — Remote monitoring, alerts, and stock tracking.
- 🧾 **Price Calculation & Label Printing** — Real-time cost calculation for customers.
- ☀️ **Solar-Powered Operation** — Sustainable energy solution for rural areas.
- 🖥️ **Touchscreen Interface** — Modern and user-friendly design.

---

## 🧰 **Tools and Technologies**

| Category | Tools / Components |
|-----------|-------------------|
| **Microcontroller** | Arduino Uno |
| **Programming Language** | C++ (Arduino IDE) |
| **Simulation Software** | Proteus Design Suite |
| **3D Design Software** | Autodesk Fusion 360 |
| **Sensors & Modules** | HX711 Load Cell, IR Sensor |
| **Actuators** | Servo Motors |
| **User Interface** | Keypad, LCD Display |
| **Power Management** | Buck Converter, Battery Supply |
| **Prototyping Tools** | Breadboard, Jumper Wires |

---

## 🧩 **System Architecture**

- The **Arduino Uno** serves as the control hub, managing all input/output operations.
- The **load cell** continuously measures weight and provides feedback to the controller.
- The **servo motor** opens or closes the grain outlet based on real-time weight data.
- The **LCD** provides instant visual feedback.
- The **IR sensor** ensures safety and prevents dispensing without a measuring cup.

---

## 🧠 **Programming Logic**

- The Arduino code initializes all sensors and actuators.  
- The main program loop reads the target quantity, monitors the weight in real time, and adjusts servo movement accordingly.  
- When the target weight is achieved, the servo gate closes automatically, stopping grain flow.  
- System feedback is displayed continuously on the LCD.  

```cpp
// Example snippet
if (currentWeight < targetWeight) {
  servo.write(OPEN);
} else {
  servo.write(CLOSE);
}
```

---

## 👨‍💻 **Team Members**

- ✨ **W. S. D. Fernando**
- ✨ **Dhanushan B**
- ✨ **H. L. D. A. Perera**

---

## 🎓 **Acknowledgment**

Supervised by **Mr. Supun Asanga**  
Lecturer – School of Computing, **National Institute of Business Management (NIBM), Sri Lanka**.

---

## 🔗 **Project Links**

- 🎥 **Demo Video and Report**: [Click here](https://drive.google.com/drive/folders/19aA0AmDKtzUQLln5iOD5AahdETz7b4Mc?usp=sharing)

---

## 🧾 **License**

This project was created for educational purposes under **NIBM’s HNDSE – Robotics** coursework.
Feel free to explore, learn, and adapt with proper credit.


---



