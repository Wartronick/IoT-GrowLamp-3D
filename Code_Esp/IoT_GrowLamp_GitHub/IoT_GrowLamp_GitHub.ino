#include "arduino_secrets.h"
/*
  IoT GrowLamp — Open-Source ESP32 Firmware (Arduino IoT Cloud)
  Author: Alexandre Domingues
  Honorable Mention (Advisor): Prof. Marcos Alfred Brehm (SENAI CIC)

  Hardware:
    - Board: DOIT ESP32 DEVKIT V1
    - GPIO 2  -> PWM dimming signal to constant-current buck LED drivers (12-bit, 5 kHz)
    - GPIO 4  -> DHT11 ambient temperature & humidity sensor
    - GPIO 34 -> LDR light sensor (analog input)
    - GPIO 36 -> Optional analog soil moisture sensor (input-only pin, no internal pull-up)
*/

#include "thingProperties.h"
#include <DHT.h>

#define DHT_PIN            4
#define DHT_TYPE           DHT11
#define LEDC_CHANNEL_0     0
#define LEDC_TIMER_12_BIT  12
#define LEDC_BASE_FREQ     5000
#define LED_PIN            2
#define LDR_PIN            34
#define GND_PIN            36

// Set to 1 if an analog soil moisture sensor is wired to GPIO 36
#define ENABLE_SOIL_SENSOR 0

// Calibration interval (DHT11 minimum sampling period is ~1-2 s)
constexpr unsigned long SENSOR_INTERVAL_MS = 2000;
constexpr uint32_t PWM_INPUT_MAX = 1024;
constexpr uint32_t LEDC_MAX_DUTY = 4095;

DHT dht(DHT_PIN, DHT_TYPE);
unsigned long lastSensorReadMs = 0;

void readSensors();
void ledcAnalogWrite(uint8_t channel, int value, uint32_t valueMax = PWM_INPUT_MAX);

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(LDR_PIN, INPUT);
#if ENABLE_SOIL_SENSOR
  pinMode(GND_PIN, INPUT); // GPIO 34-39 are input-only on ESP32 (no internal pull-up)
#endif

  initProperties();
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();

  dht.begin();

  ledcSetup(LEDC_CHANNEL_0, LEDC_BASE_FREQ, LEDC_TIMER_12_BIT);
  ledcAttachPin(LED_PIN, LEDC_CHANNEL_0);

  // Brief startup fade test (non-blocking relative to cloud sync after setup)
  for (uint32_t i = 0; i <= LEDC_MAX_DUTY; i += 16) {
    ledcWrite(LEDC_CHANNEL_0, i);
    delay(2);
  }
  for (int i = LEDC_MAX_DUTY; i >= 0; i -= 16) {
    ledcWrite(LEDC_CHANNEL_0, static_cast<uint32_t>(i));
    delay(2);
  }

  // Apply current cloud PWM target once connected/initialized
  ledcAnalogWrite(LEDC_CHANNEL_0, pWm);
}

void loop() {
  ArduinoCloud.update();

  unsigned long now = millis();
  if (now - lastSensorReadMs >= SENSOR_INTERVAL_MS) {
    lastSensorReadMs = now;
    readSensors();
  }
}

void readSensors() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println(F("Failed to read from DHT11 sensor!"));
  } else {
    humidity = h;
    temperature = t;
    Serial.print(F("Humidity: "));
    Serial.print(h);
    Serial.print(F("%  Temperature: "));
    Serial.print(t);
    Serial.println(F(" C"));
  }

  int rawLdr = analogRead(LDR_PIN);
  ldr = map(rawLdr, 0, 4095, 0, 100);
  Serial.print(F("LDR raw: "));
  Serial.print(rawLdr);
  Serial.print(F(" ("));
  Serial.print(ldr);
  Serial.println(F("%)"));

#if ENABLE_SOIL_SENSOR
  int rawSoil = analogRead(GND_PIN);
  gNd = map(rawSoil, 4095, 0, 0, 100);
  Serial.print(F("Soil raw: "));
  Serial.print(rawSoil);
  Serial.print(F(" ("));
  Serial.print(gNd);
  Serial.println(F("%)"));
#endif
}

void ledcAnalogWrite(uint8_t channel, int value, uint32_t valueMax) {
  if (valueMax == 0) {
    ledcWrite(channel, 0);
    return;
  }
  uint32_t clamped = 0;
  if (value > 0) {
    uint32_t uVal = static_cast<uint32_t>(value);
    clamped = (uVal < valueMax) ? uVal : valueMax;
  }
  uint32_t duty = (LEDC_MAX_DUTY * clamped) / valueMax;
  ledcWrite(channel, duty);
}

void onPWmChange() {
  ledcAnalogWrite(LEDC_CHANNEL_0, pWm);
}
