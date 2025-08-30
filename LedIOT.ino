#include "arduino_secrets.h"
// LedIOT
// Author:      t1dTom
// Version:     1.0.0
// Create Date: 8/28/2025
// Description: Control LEDs through the Arduino IOT Cloud.
//              Implemented simple on off switch.
//              
// Modifications
//
// Author            Date       Version Description
// t1dTom            08/29/2025 1.0.1   Implemented  CloudColoredLight
//                                      for the LED strip details.
//
//       1    1    2    2    3    3    4    4    5    5    6    6    7
//..5....0....5....0....5....0....5....0....5....0....5....0....5....0

#include <WiFi.h>
#include <FastLED.h>
#include "thingProperties.h"

#define LED_PIN     4         // GPIO pin connected to your LED strip
#define NUM_LEDS    300       // Number of LEDs in your strip
#define BRIGHTNESS  20        // Keep low for direct USB development
#define LED_TYPE    WS2812B   // Type of LEDs
#define COLOR_ORDER GRB       // Color order of LEDs On-True Off-False

CRGB leds[NUM_LEDS];          // Arry for LED strip

void setup() {

  Serial.begin(9600);

  Serial.print("Connecting to WiFi");

  // This WiFi connect code is necessary for the the ESP32
  // Development Board.
  
  WiFi.begin(SSID, PASS);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Defined in thingProperties.h
  initProperties();

  // Connect to Arduino IoT Cloud
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);

  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);

}


void loop() {
  
  ArduinoCloud.update();

}

// Handles any requested changes for on/off, brightness,
// and color.

void onLightStateChange()  {

  uint8_t r, g, b;
  lightState.getValue().getRGB(r, g, b);  // Get RGB values
  bool isOn = lightState.getSwitch();     // Get ON/OFF state

  if (isOn) {
    fill_solid(leds, NUM_LEDS, CRGB(r, g, b));
  } else {
    fill_solid(leds, NUM_LEDS, CRGB::Black);
  }
  
  FastLED.show();
  
}