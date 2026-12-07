#include <Adafruit_NeoPixel.h>

constexpr uint8_t LED_PIN = 6;
constexpr uint16_t LED_COUNT = 16;
constexpr uint8_t BRIGHTNESS = 35;       // 0-255; reduce for a softer glow.
constexpr unsigned long ROTATION_MS = 7000; // Time for one complete rotation.
constexpr unsigned long BREATHE_MS = 12000; // Gentle overall brightness cycle.
constexpr uint16_t FRAME_MS = 15;
constexpr uint8_t MIN_GLOW = 0;          // Background light, 0-255.
constexpr uint8_t MAX_GLOW = 200;        // Brightest point, 0-255.

Adafruit_NeoPixel ring(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);
unsigned long lastFrame = 0;

void setup() {
  ring.begin();
  ring.setBrightness(255); // Scale each channel below to preserve colour at low levels.
  ring.clear();
  ring.show();
}

void loop() {
  const unsigned long now = millis();
  if (now - lastFrame < FRAME_MS) return;
  lastFrame = now;

  // A twelve-LED fading trail rotates once per ROTATION_MS.
  const uint8_t rotation = (uint32_t)(now % ROTATION_MS) * 256 / ROTATION_MS;
  // Gently vary brightness from about 6% to 100% over the breathing cycle.
  const uint8_t breathPhase = (uint32_t)(now % BREATHE_MS) * 256 / BREATHE_MS;
  const uint8_t breath = 15 + (uint16_t)ring.sine8(breathPhase) * 240 / 255;
  for (uint16_t i = 0; i < LED_COUNT; ++i) {
    const uint8_t phase = (uint8_t)(rotation - (uint32_t)i * 256 / LED_COUNT);
    // Crossfade the leading edge across two LEDs to avoid a sudden jump.
    uint8_t wave = 0;
    if (phase < 32) wave = (uint16_t)phase * 255 / 32;
    else if (phase < 192) wave = (uint16_t)(192 - phase) * 255 / 160;
    // Square the gradient for a quicker drop behind the leading light.
    const uint8_t curved = (uint16_t)wave * wave / 255;
    const uint8_t level = MIN_GLOW + (uint16_t)curved * (MAX_GLOW - MIN_GLOW) / 255;
    // Preserve a little green and blue in dim pixels instead of rounding them
    // to zero independently, which would make the tail look orange or red.
    const uint8_t scaled = (uint16_t)level * (BRIGHTNESS + 1) / 256;
    const uint8_t red = ((uint16_t)scaled * breath + 127) / 255;
    const uint8_t green = red ? max(1, ((uint16_t)red * 145 + 127) / 255) : 0;
    const uint8_t blue = red ? max(1, ((uint16_t)red * 45 + 127) / 255) : 0;
    ring.setPixelColor(i, ring.Color(red, green, blue));
  }
  ring.show();
}
