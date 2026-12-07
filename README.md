# Bluetooth-Based Automatic Plant Watering and Soil Moisture Alert System Using LPC2129

## Project overview
An ARM7 LPC2129 Embedded C project that reads an analog soil-moisture sensor, automatically controls a pump through a relay, and exchanges status/commands with a phone through an HC-05 Bluetooth serial module.

## Files
- `main.c` — main application and automatic/manual control logic
- `adc.c`, `adc.h` — ADC initialization, reading, and moisture conversion
- `uart.c`, `uart.h` — UART0 serial communication
- `bluetooth.c`, `bluetooth.h` — Bluetooth command and message interface
- `pump.c`, `pump.h` — relay/pump GPIO control
- `delay.c`, `delay.h` — approximate software delay
- `config.h` — clock, baud rate, calibration, thresholds, and relay pin

## Assumed pin connections
| Module signal | LPC2129 pin |
|---|---|
| Soil sensor analog output | P0.28 / AD0.1 |
| HC-05 TXD to MCU | P0.1 / RXD0 |
| MCU TXD0 to HC-05 RXD | P0.0 / TXD0 |
| Relay input | P0.10 |

Check your exact development-board schematic and pinout before wiring.

## Bluetooth commands
Pair the phone with HC-05 and connect using a Bluetooth serial terminal:
- `A` — automatic mode
- `M` — manual mode
- `1` — pump ON (manual mode only)
- `0` — pump OFF (manual mode only)

## Keil build steps
1. Create a Keil µVision project and select the correct LPC2129 device.
2. Add `main.c`, `adc.c`, `uart.c`, `bluetooth.c`, `pump.c`, and `delay.c` to the project.
3. Add the matching header files to the project folder/include path.
4. Add the LPC21xx startup file supplied with your toolchain/device pack.
5. Set the target clock, memory settings, and linker configuration for your board.
6. Build the project. Enable HEX generation if using ISP/Flash Magic.
7. Program the board using the procedure for your development kit.

## Calibration
The `DRY_RAW` and `WET_RAW` values in `config.h` are examples only. Measure the ADC value in dry soil and adequately wet soil, then update these constants. The conversion assumes dry soil gives a higher ADC reading than wet soil. If your sensor behaves oppositely, reverse the conversion formula.

## Important hardware safety
- LPC2129 ADC/GPIO inputs are 3.3 V-domain signals. Never apply 5 V directly to an MCU input.
- Confirm the sensor analog output is within the ADC input range.
- Use suitable level shifting/voltage division for HC-05 RXD if needed by your module.
- Never power a pump directly from an MCU GPIO pin. Use a suitably rated relay driver/module and separate pump supply.
- Verify whether your relay is active-LOW or active-HIGH. The included pump code assumes active-LOW.
- Keep water away from exposed electronics.
- Add a maximum pump runtime and reservoir low-water protection before unattended use.

## Implementation notes
This is an educational starting point. The PCLK is assumed to be 15 MHz and UART baud is 9600. The software delay is approximate, ADC polling is blocking, and the clock/pin assumptions must be checked against your actual hardware before use.

## Author
Your Name
