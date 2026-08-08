# Autonomous Industrial Floor-Cleaning Robot

An autonomous, multi-stage floor maintenance robot designed for systematic surface cleaning in structured environments. The system integrates intelligent path traversal, obstacle avoidance, and a synchronized electromechanical subsystem managing vacuum suction, rotating brooms, and sweeping mechanisms.

<!-- Place a looping GIF or high-quality image of the robot navigating/cleaning here -->
![Robot Field Operation Demo](docs/assets/robot_demo.gif)

---

## 🚀 Key Features
* **Multi-Stage Cleaning Subsystem:** Coordinated execution of sweeping, mechanical broom collection, and high-velocity vacuum debris extraction.
* **Autonomous Navigation:** Real-time obstacle detection and systematic area-coverage paths optimized for minimal redundant passes.
* **Robust Hardware Control Loop:** Deterministic sensor polling and actuator control to maintain consistent cleaning efficiency regardless of battery discharge curves.

---

## 🛠️ System Architecture

The robot employs an integrated hardware architecture where a central controller manages localized sensor feedback, environmental awareness, and the high-current demands of the cleaning actuators.

```mermaid
graph TD
    A[Ultrasonic & IR Sensors] -->|Distance Data| B[Central Microcontroller]
    C[IMU / Wheel Encoders] -->|Odometry Feedback| B
    
    B -->|H-Bridge / PWM| D[Differential Drive Motors]
    B -->|Relay / MOSFET Drivers| E[Cleaning Actuators]
    
    E --> F[High-RPM Vacuum Motor]
    E --> G[Rotating Side Brooms]
    E --> H[Main Sweeping Roller]
    
    style B fill:#2c3e50,stroke:#3498db,stroke-width:2px,color:#fff
    style E fill:#2c3e50,stroke:#e74c3c,stroke-width:2px,color:#fff
```

---

## 🎥 Media



https://github.com/user-attachments/assets/20e96608-a54f-45ff-b92b-e1cfc310d6c6

