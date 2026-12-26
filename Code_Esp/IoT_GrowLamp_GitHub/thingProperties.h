// Arduino IoT Cloud Thing Properties Template
// Replace DEVICE_LOGIN_NAME with your own Device ID from Arduino IoT Cloud.

#include <ArduinoIoTCloud.h>
#include <Arduino_ConnectionHandler.h>

const char DEVICE_LOGIN_NAME[] = "YOUR-ARDUINO-CLOUD-DEVICE-ID";

const char SSID[]       = SECRET_SSID;          // Wi-Fi SSID (from arduino_secrets.h)
const char PASS[]       = SECRET_OPTIONAL_PASS; // Wi-Fi password (from arduino_secrets.h)
const char DEVICE_KEY[] = SECRET_DEVICE_KEY;    // Arduino Cloud secret key (from arduino_secrets.h)

void onPWmChange();

int gNd;
int ldr;
int pWm;
CloudRelativeHumidity humidity;
CloudTemperature temperature;

void initProperties() {
  ArduinoCloud.setBoardId(DEVICE_LOGIN_NAME);
  ArduinoCloud.setSecretDeviceKey(DEVICE_KEY);
  ArduinoCloud.addProperty(gNd, READ, ON_CHANGE, NULL);
  ArduinoCloud.addProperty(ldr, READ, ON_CHANGE, NULL, 1);
  ArduinoCloud.addProperty(pWm, READWRITE, ON_CHANGE, onPWmChange);
  ArduinoCloud.addProperty(humidity, READ, 1 * SECONDS, NULL);
  ArduinoCloud.addProperty(temperature, READ, 1 * SECONDS, NULL);
}

WiFiConnectionHandler ArduinoIoTPreferredConnection(SSID, PASS);
