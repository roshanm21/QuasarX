#include "ota.h"
#include "config.h"

#include <WiFi.h>
#include <ArduinoOTA.h>

// ----- Module state -----

static bool         otaActive    = false;
static char         otaIP[16]    = "";
static OTACallback  userCallback = nullptr;

// ----- Public API -----

bool startOTAMode() {
  if (otaActive) return true;   // already running

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("OTA: connecting WiFi");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 10000) {
    delay(250);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("OTA: WiFi failed");
    WiFi.mode(WIFI_OFF);
    return false;
  }

  ArduinoOTA.setHostname(OTA_HOSTNAME);
  ArduinoOTA.setPassword(OTA_PASSWORD);

  ArduinoOTA.onStart([]() {
    Serial.println("OTA: update starting");
    if (userCallback) userCallback(OTA_STARTED, 0);
  });

  ArduinoOTA.onEnd([]() {
    Serial.println("OTA: update done");
    if (userCallback) userCallback(OTA_ENDED, 100);
  });

  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    int pct = (progress * 100) / total;
    if (userCallback) userCallback(OTA_PROGRESS, pct);
  });

  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("OTA error: %u\n", error);
    if (userCallback) userCallback(OTA_ERRORED, 0);
  });

  ArduinoOTA.begin();
  otaActive = true;

  // Cache IP string so getOTAIP() doesn't rebuild it every call
  IPAddress ip = WiFi.localIP();
  snprintf(otaIP, sizeof(otaIP), "%u.%u.%u.%u", ip[0], ip[1], ip[2], ip[3]);
  Serial.printf("OTA ready at %s (host: %s.local)\n", otaIP, OTA_HOSTNAME);

  return true;
}

void stopOTAMode() {
  if (!otaActive) return;
  ArduinoOTA.end();
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  otaActive = false;
  otaIP[0] = '\0';
  Serial.println("OTA: stopped");
}

void handleOTA() {
  if (otaActive) ArduinoOTA.handle();
}

bool isOTAActive() {
  return otaActive;
}

const char* getOTAIP() {
  return otaIP;
}

void setOTACallback(OTACallback cb) {
  userCallback = cb;
}