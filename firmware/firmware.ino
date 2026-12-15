#include <WiFi.h>
#include <SinricPro.h>
#include <SinricProSwitch.h>
#include "secrets.h"

#define R1 16
#define R2 17
#define R3 18
#define R4 19

void relayControl(int pin, bool state) {
  // Active-low relay logic: LOW turns relay ON, HIGH turns relay OFF
  digitalWrite(pin, state ? LOW : HIGH);
}

bool onPowerState(const String &id, bool &state) {
  if (id == ID1) relayControl(R1, state);
  else if (id == ID2) relayControl(R2, state);
  else if (id == ID3) relayControl(R3, state);
  else if (id == ID4) relayControl(R4, state);

  return true;
}

void setup() {
  Serial.begin(115200);

  int pins[] = {R1, R2, R3, R4};

  for (int pin : pins) {
    digitalWrite(pin, HIGH); // Default OFF state before setting OUTPUT
    pinMode(pin, OUTPUT);
  }

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi connected!");

  SinricProSwitch &s1 = SinricPro[ID1];
  SinricProSwitch &s2 = SinricPro[ID2];
  SinricProSwitch &s3 = SinricPro[ID3];
  SinricProSwitch &s4 = SinricPro[ID4];

  s1.onPowerState(onPowerState);
  s2.onPowerState(onPowerState);
  s3.onPowerState(onPowerState);
  s4.onPowerState(onPowerState);

  SinricPro.begin(APP_KEY, APP_SECRET);
}

void loop() {
  SinricPro.handle();
}
