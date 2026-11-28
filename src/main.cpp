
#include <Arduino.h>

#define LED_PIN 4

void setup() {
    Serial.begin(115200);

    pinMode(LED_PIN, OUTPUT);

    Serial.println("========================");
    Serial.println("MY CUSTOM BLINK PATTERN");
    Serial.println("========================");
}

void loop() {

    // First quick blink
    digitalWrite(LED_PIN, HIGH);
    Serial.println("Quick blink 1");
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);

    // Second quick blink
    digitalWrite(LED_PIN, HIGH);
    Serial.println("Quick blink 2");
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);

    // One long blink
    digitalWrite(LED_PIN, HIGH);
    Serial.println("Long blink");
    delay(1000);
    digitalWrite(LED_PIN, LOW);

    // Pause before repeating
    Serial.println("Pause...");
    delay(2000);
}
