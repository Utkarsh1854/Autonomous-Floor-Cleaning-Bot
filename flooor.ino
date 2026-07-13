/*
 * Arduino Mega Controller for ROS2 AutoClean Node
 * Communication: Serial (115200 baud)
 * Motor Driver: L298N
 */

// --- Pin Definitions ---
// Motor A (Left)
const int IN1 = 7;
const int IN2 = 8;
const int ENA = 9;   // PWM ✅

// Motor B (Right)
const int IN3 = 10;
const int IN4 = 11;
const int ENB = 13;  // PWM ✅ (was 12 — NOT a PWM pin!)

// --- Robot Parameters ---
const float WHEEL_SEPARATION = 0.20;
const float PWM_LIMIT        = 255.0;
const float PWM_SCALE        = 1200.0; // tune this for your motors

// --- Timeout ---
unsigned long lastPacketTime = 0;
const unsigned long TIMEOUT_MS = 500;

// ------------------------------------------------------------ //

void setup() {
    Serial.begin(230400);

    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(ENA, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);
    pinMode(ENB, OUTPUT);

    stopMotors();
    Serial.println("Arduino ready.");
}

// ------------------------------------------------------------ //

void loop() {
    // Safety timeout — stop if no packet received recently
    if (millis() - lastPacketTime > TIMEOUT_MS) {
        stopMotors();
    }

    // Wait for full 11-byte packet
    if (Serial.available() >= 11) {
        uint8_t buf[11];
        Serial.readBytes(buf, 11);

        // Validate header and footer
        if (buf[0] != 0xAA || buf[10] != 0x55) {
            return; // Bad packet, discard
        }

        // Extract payload
        uint8_t payload[8];
        memcpy(payload, &buf[1], 8);

        uint8_t received_checksum  = buf[9];

        // Validate XOR checksum
        uint8_t calculated_checksum = 0;
        for (int i = 0; i < 8; i++) {
            calculated_checksum ^= payload[i];
        }

        if (calculated_checksum != received_checksum) {
            return; // Checksum mismatch, discard
        }

        // Unpack floats (little-endian, matches Python '<ff')
        float linear_x, angular_z;
        memcpy(&linear_x,  &payload[0], 4);
        memcpy(&angular_z, &payload[4], 4);

        // Differential drive conversion
        float left_speed  = linear_x - (angular_z * WHEEL_SEPARATION / 2.0);
        float right_speed = linear_x + (angular_z * WHEEL_SEPARATION / 2.0);

        driveMotors(left_speed, right_speed);
        lastPacketTime = millis(); // Reset timeout
    }
}

// ------------------------------------------------------------ //

void driveMotors(float left, float right) {
    int left_pwm  = constrain((int)(left  * PWM_SCALE), -(int)PWM_LIMIT, (int)PWM_LIMIT);
    int right_pwm = constrain((int)(right * PWM_SCALE), -(int)PWM_LIMIT, (int)PWM_LIMIT);

    // Left Motor
    if (left_pwm >= 0) {
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
    } else {
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
    }
    analogWrite(ENA, abs(left_pwm));

    // Right Motor
    if (right_pwm >= 0) {
        digitalWrite(IN3, HIGH);
        digitalWrite(IN4, LOW);
    } else {
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, HIGH);
    }
    analogWrite(ENB, abs(right_pwm));
}

// ------------------------------------------------------------ //

void stopMotors() {
    analogWrite(ENA, 0);
    analogWrite(ENB, 0);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
}
