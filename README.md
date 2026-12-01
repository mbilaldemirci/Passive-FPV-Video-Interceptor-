# Passive FPV Drone Video Detector

A portable, **receive-only** detector for analog 5.8 GHz FPV video. It scans the FPV channels, checks that a strong signal really is analog video, warns the operator and shows the intercepted video live on a small monitor.

Inspired by commercial detectors such as Chuyka and Zaruba. Built as a Fontys HBO ICT (IN-CST Cyber Security Principles & Techniques) group project.

> **Passive and defensive only.** The device never transmits, jams, decodes encrypted video or interferes with a drone. It listens, like any FPV receiver. Check your local radio regulations before using it.

![Wiring diagram](docs/images/wiring-diagram.png)

## Current status of the bands

The detector currently covers **5.8 GHz only**. It is built to be **upgradeable**: the receiver, video path and firmware are separate modules, so another band can be added later by adding a receiver module and its antenna, as long as the module has a usable tuning interface and RSSI output. 1.2 GHz and 3.3 GHz are the planned upgrades. A second RX5808 is the upgrade for watching two channels at once.

> **Important: the RX5808 needs the SPI mod.** A stock Boscam RX5808 is tuned only through its three CH pins (8 fixed channels). To let the ESP32 tune the full channel range (40 channels), you must modify the module for SPI control by removing one SMD resistor. Without the mod, the project still works in a limited mode with 8 fixed channels.

## How it works

1. An **ESP32** steps an **RX5808** 5.8 GHz receiver through the FPV channels and reads the RSSI (signal strength) on an ADC1 pin.
2. When RSSI passes a threshold, the ESP32 holds that channel and asks the **LM1881** sync separator whether the signal carries analog video sync. It counts the composite-sync pulses for 20 ms. About 312 pulses (accepted range 290-330) means PAL/NTSC analog video. Wi-Fi and other noise fail this check, so false alarms are rare.
3. On a confirmed signal the device lights the red LED, sounds the buzzer, lists the channel and RSSI on the **OLED**, and the **4.3" AV monitor** shows the live video from the receiver.
4. If several drones transmit at once, the OLED lists every channel found and four buttons select which one the monitor shows. One RX5808 shows one channel at a time; a second receiver is the upgrade path.

### Firmware states

| State | What happens |
| --- | --- |
| **Scan** | Step through channels, 30 ms dwell, average 8 RSSI reads, compare with the threshold |
| **Candidate** | Hold the channel, count LM1881 sync edges for 20 ms, accept 290-330 |
| **Alarm** | Lock the channel, red LED on, buzzer beeps faster as RSSI rises (600 ms down to 80 ms), 10 % hysteresis |

## Scope

- 5.8 GHz analog video only for now. The design is upgradeable: 1.2 GHz and 3.3 GHz can be added once a receiver with tuning and RSSI is verified.
- No digital or encrypted video systems.
- No claim of a guaranteed detection range. Real range depends on antenna, environment and transmitter power.

## Hardware

### Parts list

| Part | Qty | Notes |
| --- | --- | --- |
| **Boscam RX5808 5.8 GHz receiver module** | 1 | Non-SPI board. **SPI mod required** (remove one SMD resistor) for 40-channel tuning. Without it, only 8 fixed channels via the CH1-CH3 pads |
| ESP32-WROOM-32U DevKitC V4 (USB-C, IPEX antenna connector) | 1 | Wi-Fi/Bluetooth not used |
| LM1881N video sync separator (DIP-8) | 1 (5-pack bought) | Plus 8-pin DIP IC socket |
| 0.96" OLED, 128x64, I2C | 1 | Channel list and menu |
| 4.3" AV monitor, CVBS input, DC 9-36 V, 0.3 A | 1 | Yellow RCA = AV1 video input |
| 5.8 GHz patch antennas (RHCP and LHCP) | 2 | Match the drone's polarisation |
| IPEX-1 to RP-SMA female pigtail, RG178, 10 cm | 1+ | Cut at the IPEX end and soldered to the RX5808 ANT pad |
| 18650 Li-ion cell, 3.6 V, 2850 mAh | 3 | 3S pack |
| 18650 battery holder with solder tabs | 3 | Single holders keep the BMS balance taps reachable |
| 3S BMS with balancing | 1 | 3S 60A board |
| Buck converter, 4.5-24 V in, 5 V 3 A out (adjustable) | 1 | Set to 5.0 V before connecting anything |
| Glass fuse 5 A + 20 mm fuse holder | 1 | Behind the BMS |
| Latching push button, 12 mm hole | 1 | Main power switch |
| Momentary push button, 12 mm hole | 4 | Up, Down, Select/Back, Mute/Menu |
| DC power jack 5.5 x 2.1 mm, DC-022, panel mount | 1 | Charging input |
| 3S Li-ion charger, 12.6 V, 2 A | 1 | Barrel plug 5.5 x 2.1 mm |
| LED 5 mm red and green | 1 each | One of each is used |
| Active buzzer module | 1 | |
| Resistors: 10 kΩ, 20 kΩ, 680 kΩ, 2 x 220 Ω | 1 each | From a 600-piece assortment |
| Ceramic capacitor 100 nF (104) | 1 | LM1881 video input coupling |
| Composite AV cable, 3x RCA (Goobay 50380) | 1 | Receiver video to monitor |
| Perfboard 7 x 9 cm | 2 | |
| Female pin headers 2.54 mm | as needed | ESP32 socket |
| Silicone wire 22 AWG, heat-shrink, solder | | |
| Multimeter | | For setting and checking the 5 V rail |

### Power

```
3 x 18650 -> 3S BMS -> 5 A fuse -> latching switch -> 12 V rail -> monitor
                                                          |
                                                          +-> buck (set 5.0 V) -> 5 V rail -> ESP32, RX5808, LM1881
Charge jack (12.6 V 2 A charger) -> BMS charge terminals (not switched)
```

The BMS discharge minus is the common ground. Wire the BMS balance leads to the 0 V / 4.2 V / 8.4 V / 12.6 V pads.

### ESP32 pin map

| ESP32 pin | Signal | Connected to |
| --- | --- | --- |
| IO32 | RSSI | RX5808 RSSI pad (ADC1) |
| IO33 | CSync | LM1881 pin 1 through a 10 kΩ / 20 kΩ divider (5 V to 3.3 V) |
| IO23, IO5, IO18 | CH1, CH2, CH3 | RX5808 channel pads (SPI data, select, clock after the mod) |
| IO25 | Green LED | 220 Ω to LED to GND |
| IO26 | Red LED | 220 Ω to LED to GND |
| IO27 | Buzzer | Active buzzer |
| IO21, IO22 | SDA, SCL | OLED (VDD from 3V3) |
| IO4, IO13, IO14, IO16 | Up, Down, Select/Back, Mute/Menu | Buttons to GND, `INPUT_PULLUP` |
| 5V | 5 V in | Buck output |

### LM1881 wiring

| Pin | Connection |
| --- | --- |
| 1 CSout | 10 kΩ to the IO33 node; 20 kΩ from that node to GND |
| 2 Video in | RX5808 Video through 100 nF |
| 4 GND | Ground |
| 7 R_set | 680 kΩ to GND |
| 8 Vcc | 5 V |
| 3, 5, 6 | Not used |

### RX5808 notes

- The Boscam module has no antenna socket. Solder the pigtail centre conductor to the **ANT** pad and the braid to the **GND** pad beside it.
- Right edge pads, top to bottom: CH1, CH2, CH3, GND, +5V, RSSI, A6.5M, Video, GND.
- The datasheet gives no RSSI voltage range. Measure it and check it against the ESP32 ADC input range.
- Do not power the board from the battery and USB at the same time while programming. Disconnect the buck output or add a diode on the 5 V line.
- Check that the antenna and pigtail connectors match (SMA vs RP-SMA).

## Software

- C++ with the Arduino framework on PlatformIO (VS Code).
- Modules: tuning, RSSI, video sync (PCNT pulse counter), alarm, state machine, OLED menu, buttons.
- Starting values: 30 ms dwell, 8 RSSI samples, 20 ms sync window, 290-330 sync edges, 10 % hysteresis, 600 to 80 ms beep interval. Tune on site.
- Wi-Fi and Bluetooth are disabled for RF hygiene.

```
.
├── src/            firmware (PlatformIO)
├── include/        config and pin definitions
├── docs/           research, wiring diagram, test evidence
├── cad/            enclosure files (3D printed, PETG)
└── platformio.ini
```

## Build

1. Build the 5 V and 12 V rails first and measure them. Set the buck to 5.0 V before connecting any module.
2. Add the ESP32, OLED, LEDs, buzzer and buttons.
3. Do the SPI mod on the RX5808 (remove one SMD resistor), then add it and the LM1881.
4. Connect the monitor last and check its DC lead polarity with a multimeter. The thin red ACC wire stays unconnected; tie it to +12 V only if the monitor does not switch on.
5. Flash the firmware with the battery off and USB connected.

## Status

- [x] Research: hardware, firmware, enclosure
- [x] Wiring diagram and parts list
- [ ] Hardware assembly and bench checks
- [ ] Firmware: scan, sync check, alarm
- [ ] Enclosure (3D printed)
- [ ] Controlled range test with the group's own test drone

## Team

Fontys HBO ICT group project, IN-CST. Hardware, firmware, enclosure and documentation were split between team members.

## References

- Texas Instruments, LM1881 video sync separator datasheet
- Espressif, ESP-IDF Programming Guide: ADC and PCNT
- RX5808 SPI modification guides (rx5808-pro, rx5808-pro-diversity)
- BlueBird Tech Chuyka and Zaruba detector product pages (for comparison)

## License

Choose a license before publishing (for example MIT for the code and CC BY 4.0 for the documentation).
