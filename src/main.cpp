
/*
 * FINAL: Tilt switches, knob dims
 *
 * Axis and threshold: Z-axis, threshold = +1.85 m/s^2.
 * Readings: UP = +6.85, SIDEWAYS = -3.14, DOWN = -12.45.
 * Testing surprise: Z changed from positive to negative when tilted sideways.
 */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// Pin configuration
#define POT_PIN 4
#define LED_PIN 40

#define SDA_PIN 8
#define SCL_PIN 9

// Tilt threshold
const float Z_THRESHOLD = 1.85;

Adafruit_MPU6050 mpu;

void setup() {
    Serial.begin(115200);
    delay(500);

    // Configure LED
    pinMode(LED_PIN, OUTPUT);
    analogWrite(LED_PIN, 0);

    // Configure potentiometer
    pinMode(POT_PIN, INPUT);

    // Start I2C
    Wire.begin(SDA_PIN, SCL_PIN);

    // Initialize MPU6050
    if (!mpu.begin()) {
        Serial.println("MPU6050 not detected!");
        while (true) {
            analogWrite(LED_PIN, 0);
            delay(1000);
        }
    }

    Serial.println("MPU6050 connected!");
    Serial.println("Tilt switches, knob dims LED.");
}

void loop() {

    // Read accelerometer
    sensors_event_t accel, gyro, temp;
    mpu.getEvent(&accel, &gyro, &temp);

    // Read Z-axis
    float az = accel.acceleration.z;

    // Read potentiometer
    int raw = analogRead(POT_PIN);

    // Convert 0-4095 to 0-255
    int duty = raw / 16;

    if (duty > 255) {
        duty = 255;
    }

    // Tilt control
    if (az > Z_THRESHOLD) {

        // Board pointing UP: LED enabled
        analogWrite(LED_PIN, duty);

    } else {

        // Board sideways or DOWN: LED OFF
        analogWrite(LED_PIN, 0);
    }

    // Display sensor information
    Serial.printf(
        "Z: %6.2f | Pot: %4d | Brightness: %3d | LED: %s\n",
        az,
        raw,
        duty,
        (az > Z_THRESHOLD) ? "ON" : "OFF"
    );

    delay(50);
}
