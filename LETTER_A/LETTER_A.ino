#include <FastLED.h>
#define LED_PIN 6
#define NUM_LEDS 64

CRGB leds[NUM_LEDS];

void setup() {
  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.clear();
  randomSeed(analogRead(A0));
  int used[4];

  for (int i = 0; i < 4; i++) {
    int r;
    bool duplicate;
    do {
      duplicate = false;
      r = random(0, NUM_LEDS);

      // Check duplicates
      for (int j = 0; j < i; j++) {
        if (used[j] == r) {
          duplicate = true;
        }
      }

    } while (duplicate);

    used[i] = r;

    leds[r] = CRGB::Red;
  }

  FastLED.show();
}

void loop() {
}