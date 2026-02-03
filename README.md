# Ultrasonic Distance Sensor — Arduino Uno R4 WiFi

## Project Overview

This project measures distance using an HC-SR04 (or compatible) ultrasonic sensor connected to an Arduino Uno R4 WiFi board. The sketch triggers the sensor, measures the echo pulse duration, converts it to centimeters, and prints the distance to the serial monitor once per second.

Files of interest
- `src/main.cpp` — Arduino sketch that implements the trigger/read/print loop.
- `platformio.ini` — PlatformIO project configuration (build environment, serial speed, and upload/monitor ports).

## Hardware

Required
- Arduino Uno R4 WiFi (PlatformIO env: `uno_r4_wifi`)
- HC-SR04 (ultrasonic) sensor or compatible
- Jumper wires and breadboard

Wiring (as used in `src/main.cpp`)
- VCC (HC-SR04) -> 5V on the board
- GND (HC-SR04) -> GND on the board
- TRIG (HC-SR04) -> digital pin 9 (configured as `trigPin`)
- ECHO (HC-SR04) -> digital pin 10 (configured as `echoPin`)

Note about logic levels
- The HC-SR04 typically uses 5V signalling. Check whether your Uno R4 WiFi's GPIO are 3.3V or 5V tolerant. If the board's pins are not 5V tolerant, use a simple voltage divider or a level shifter on the ECHO line to avoid damaging the board.

## PlatformIO configuration (from `platformio.ini`)
- Environment: `uno_r4_wifi`
- Upload port: `COM5`
- Monitor port: `COM5`
- Serial monitor baud: `9600`

(These values are taken from the repo's `platformio.ini`. Update the COM port if your board enumerates on a different port.)

## Build, Upload, and Monitor (PlatformIO)

Open a terminal in the project folder and run:

```powershell
# Build for the uno_r4_wifi environment
pio run -e uno_r4_wifi

# Upload to the board
pio run -e uno_r4_wifi --target upload

# Open the serial monitor (use your COM port if different)
pio device monitor -p COM5 -b 9600
```

Alternative short form (build + upload):
```powershell
pio run -e uno_r4_wifi --target upload
```

## Runtime / Expected Output

When running, the sketch prints the measured distance to the serial monitor every second. Based on `src/main.cpp` the output looks like:

```
Distance : 123
 cm
```

That is: the sketch currently prints the numeric value and then a separate line with " cm". The measured unit is centimeters. The distance is calculated from the echo pulse duration using the common formula:

distance_cm = (pulseDuration_microseconds * 0.034) / 2

## Important: Bug & Suggested Fix

While reviewing `src/main.cpp` a small bug was found in the trigger pulse section: the code sets the ECHO pin HIGH instead of the TRIG pin. This will prevent the sensor from receiving a proper trigger pulse. The problematic lines are:

```cpp
digitalWrite(trigPin, LOW);
delayMicroseconds(2);
digitalWrite(echoPin, HIGH);   // <-- should be trigPin
delayMicroseconds(10);
digitalWrite(trigPin, LOW);
```

A corrected trigger sequence should look like:

```cpp
digitalWrite(trigPin, LOW);
delayMicroseconds(2);
digitalWrite(trigPin, HIGH);
delayMicroseconds(10);
digitalWrite(trigPin, LOW);
```

Additional suggestions:
- Use a timeout with `pulseIn(echoPin, HIGH, timeout_us)` to avoid blocking forever if no echo is received.
- Consider printing the measurement and the unit on the same line for readability:
  - `Serial.print("Distance: "); Serial.print(distance); Serial.println(" cm");`
- Optionally average/filter multiple readings for stable results.

## Troubleshooting
- If you see no output in the serial monitor: confirm the correct COM port and baud rate (`9600`).
- If distance values are `0` or `INF`: check wiring and ensure TRIG is driven with a short (~10 µs) HIGH pulse and ECHO is connected to the correct pin.
- If the board resets or behaves oddly, check power supply and avoid powering motors/large loads from the same 5V rail without decoupling.

## License
MIT — adapt as needed.

---

If you'd like, I can either: (A) fix `src/main.cpp` in-place to correct the trigger bug and add a timeout for `pulseIn`, or (B) create a small example `README`-linked image/diagram showing the wiring. Tell me which you'd prefer (I can implement A now).
