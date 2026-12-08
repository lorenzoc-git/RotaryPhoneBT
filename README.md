# RotaryPhoneBT

ESP32 firmware that turns a rotary telephone dial into a Bluetooth keyboard. Each digit you dial is typed on the paired phone or computer.

The board advertises as **Rotary Phone**.

## Hardware

- An ESP32 development board
- A rotary dial with two contacts:
  - A dial-active (off-normal) switch that closes while the dial is away from rest
  - A pulse contact that clicks once for each pulse of the digit
- An optional piezo or magnetic buzzer

Both switch inputs use the ESP32 internal pull-ups, so wire each contact between its GPIO and ground. The pin reads low while the contact is closed.

| Signal | GPIO | Active state |
| --- | --- | --- |
| Dial active | 16 | Low while the dial is turning |
| Pulse | 26 | Low for each dial pulse |
| Buzzer | 27 | Driven high briefly after a digit is accepted |

GPIO 16 and 26 are used because they are not strapping pins and are not wired to the ESP32 flash. Keep the dial on those pins, or on other GPIOs with the same constraints, so the board can still boot and be programmed.

## How a digit is read

A standard rotary dial makes one pulse for 1, two pulses for 2, and ten pulses for 0.

1. The dial-active line goes low and pulse counting starts.
2. A falling-then-rising pulse of at least 10 ms counts as one click. After each accepted pulse the sketch waits 20 ms so contact bounce is not counted again.
3. When 150 ms pass with no new pulse, the digit is complete.
4. Ten pulses are sent as `0`. Any other count is sent as that digit (`1` through `9`).
5. If a host is connected over BLE, the digit is typed. The buzzer sounds a 1 kHz beep for 100 ms either way.

Open the serial monitor at 115200 baud to see each digit as it is sent.

If digits come out high or low, adjust `minPulseLength`, `debounceDelay`, and `digitTimeout` at the top of `rotaryphonebt/rotaryphonebt.ino`.

## Software

- [Arduino IDE](https://www.arduino.cc/en/software) or another ESP32 toolchain
- The ESP32 board package from Espressif (Boards Manager)
- [ESP32-BLE-Keyboard](https://github.com/T-vK/ESP32-BLE-Keyboard) (`BleKeyboard`), from the Library Manager or cloned into your Arduino `libraries` folder

## Flash and pair

1. Open `rotaryphonebt/rotaryphonebt.ino`.
2. Select your ESP32 board and serial port.
3. Upload the sketch.
4. In the serial monitor at 115200 baud, confirm `BLE keyboard started`.
5. Pair **Rotary Phone** from the phone or computer, then dial a digit. It should appear as typed text.
