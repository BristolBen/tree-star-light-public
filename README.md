# Tree Star Light

An Arduino Nano drives a 16-LED NeoPixel-compatible RGB ring to create a warm white halo behind a Christmas tree star. A curved trail rotates around the ring, with a softened leading edge and a slow breathing effect.

## Effect

- A fading trail spans up to 12 LEDs, with the brightest point leading the rotation.
- One rotation takes 7 seconds. The overall brightness breathes over 12 seconds, from near off back to the chosen peak.
- Dim pixels retain some green and blue to reduce the orange tint at the end of the trail.

## Hardware

- Arduino Nano with ATmega328P (the tested board uses the old bootloader).
- 16-LED, 5 V NeoPixel-compatible RGB ring with a single data input.
- A suitable 5 V supply for the Nano and ring, plus a common ground.

Connect the ring's DIN to Nano **D6**, and connect the ring's ground to the Nano ground. Power the ring according to its manufacturer's specifications. A 300-500 ohm resistor in series with DIN near the first LED and a 500-1000 microfarad capacitor across the ring's power input are recommended; observe capacitor polarity. Disconnect power before changing wiring. Positioning the ring away from the star or using a diffuser can help blend the LEDs into a halo.

## Build and upload

1. Install the **Adafruit NeoPixel** library using Arduino IDE's Library Manager.
2. Open [tree_star/tree_star.ino](tree_star/tree_star.ino).
3. Select **Arduino Nano**, the correct serial port, and **ATmega328P (Old Bootloader)** for the tested board.
4. Verify the sketch, then upload it. Uploading replaces the application currently on the Nano.

The sketch has been built and uploaded to the tested Nano on COM6. The port and processor setting may differ on another board.

## Adjust the effect

Change the constants near the top of the sketch:

| Setting | Default | Purpose |
| --- | --- | --- |
| `BRIGHTNESS` | 35 | Overall peak brightness, from 0 to 255. |
| `ROTATION_MS` | 7000 | Milliseconds per rotation. |
| `BREATHE_MS` | 12000 | Milliseconds per breathing cycle. |
| `MIN_GLOW` / `MAX_GLOW` | 0 / 200 | Background and peak levels before overall brightness scaling. |
| `LED_PIN` / `LED_COUNT` | 6 / 16 | Data pin and number of LEDs. |

Most compatible rings use `NEO_GRB`; if the colours look wrong, check the ring's colour order and change that setting in the sketch. The breathing range and trail shape can also be adjusted in `loop()`.

## Licence

This project is available under the [MIT licence](LICENSE).
