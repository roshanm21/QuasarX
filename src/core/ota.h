#pragma once

#include <Arduino.h>

// ----- Public API -----

// Start OTA mode: connects WiFi + enables ArduinoOTA.
// Returns true on success, false if WiFi fails within timeout.
// Call this from a button handler in V2, not in setup().
bool startOTAMode();

// Stop OTA mode: disables OTA, disconnects WiFi, radio off.
// Call when the user exits OTA mode to save power.
void stopOTAMode();

// Must be called repeatedly in loop() while OTA is active.
// No-op when OTA is inactive, so safe to call unconditionally.
void handleOTA();

// True while OTA is live.
bool isOTAActive();

// The IP address assigned by the router (for typing into PlatformIO upload_port).
// Returns empty string when OTA is not active.
const char* getOTAIP();

// Optional: register a callback that runs on OTA lifecycle events.
// Use it to draw progress bars, show "Updating..." on the OLED, etc.
enum OTAEvent {
  OTA_STARTED,       // upload beginning
  OTA_PROGRESS,      // mid-upload (progress 0–100 in arg)
  OTA_ENDED,         // upload finished, about to reboot
  OTA_ERRORED        // upload failed
};

typedef void (*OTACallback)(OTAEvent event, int progress);
void setOTACallback(OTACallback cb);