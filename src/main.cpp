#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <project4_inferencing.h>

Adafruit_MPU6050 mpu;

static float buffer[EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE];
static int ix = 0;

const float THRESHOLD = 0.60f;   // change this and justify it

void act_on(ei_impulse_result_t &result) {
  int best = 0;
  float best_val = 0;
  for (int k = 0; k < EI_CLASSIFIER_LABEL_COUNT; k++) {
    if (result.classification[k].value > best_val) {
      best_val = result.classification[k].value;
      best = k;
    }
  }
  if (best_val > THRESHOLD) {
    Serial.printf(">> %s (%.0f%%)\n", result.classification[best].label, best_val * 100);
    // TODO: your action, for example LED or buzzer
  }
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Wire.begin(8, 9);
  if (!mpu.begin()) {
    Serial.println("MPU-6050 not found");
    while (true) delay(1000);
  }
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  Serial.printf("frame=%d classes=%d freq=%dHz\n",
                EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE,
                EI_CLASSIFIER_LABEL_COUNT,
                EI_CLASSIFIER_FREQUENCY);
}

void loop() {
  sensors_event_t a, g, t;
  mpu.getEvent(&a, &g, &t);
  buffer[ix++] = a.acceleration.x;
  buffer[ix++] = a.acceleration.y;
  buffer[ix++] = a.acceleration.z;

  if (ix >= EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE) {
    signal_t signal;
    numpy::signal_from_buffer(buffer, EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE, &signal);
    ei_impulse_result_t result;

    uint32_t t0 = millis();
    run_classifier(&signal, &result, false);
    uint32_t ms = millis() - t0;

    for (int k = 0; k < EI_CLASSIFIER_LABEL_COUNT; k++) {
      Serial.printf("%s %.2f  ", result.classification[k].label, result.classification[k].value);
    }
    Serial.printf("| inference %u ms\n", ms);

    act_on(result);
    ix = 0;
  }
  delay(20);   // 50 Hz
}