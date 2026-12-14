# Permanent motherboard installation

This design connects the ESP32-CAM to the TI-84 Plus CE motherboard through an internal FT232R. The camera is permanently mounted in a side enclosure. The calculator app sees the same USB serial interface as the bench setup. Verify the [bench setup](build-guide.md) before altering the motherboard.

## Parts and signals

Use a 3.3 V UART-logic FT232R breakout, a USB 2.0 full-speed-compatible differential data switch or selector, and an independent switched 5 V source for the camera. USB D+ and D- need to stay short and paired. Give the USB selector its required regulated supply, ground, enable, and default pull resistors from its datasheet. Link all signal grounds. The FTDI USB-side VBUS comes from the calculator in Camera mode. Do not join the camera's separate 5 V rail to factory USB VBUS.

| Signal | Normal position | Camera position |
|---|---|---|
| Motherboard USB D+ / D- | Factory mini-USB port D+ / D- | FT232R USB D+ / D- |
| Motherboard USB ID | Factory connector ID | Ground to request USB host mode |
| Motherboard USB VBUS | Factory port VBUS | FT232R USB VBUS, isolated from factory port |
| Ground | Common | Common |
| Camera 5 V | Off if using a switched supply | Regulated, independent 5 V |

The USB data selector must isolate the unused branch. Use separate, appropriately rated, break-before-make switching for VBUS and ID. Change modes with the calculator and camera off and with the PC cable disconnected. Use a commercial regulated USB supply for the camera. This design does not draw camera current from the CE battery or charger.

| FT232R UART | AI-Thinker ESP32-CAM |
|---|---|
| TXD | IO13 |
| RXD | IO14 |
| GND | GND |

## Locate and verify the board connections

1. Back up calculator files and disconnect the battery and all USB power. Photograph the board revision and connector. Compare it with the [Plus CE teardown](https://www.ifixit.com/Teardown/TI-84%2BPlus%2BCE%2BTeardown/118886) for orientation.
2. Identify the five USB signals using an unplugged, labeled mini-USB breakout and continuity measurements. Confirm each motherboard pad against the breakout. The CE-specific pad locations are not established by this repository. Connector pins viewed from opposite sides can appear reversed. Do not guess based on a photo.
3. Identify where the factory connector can be electrically isolated from the motherboard D+/D-, ID and VBUS. Use an interposer or isolate the relevant connections only after verifying both sides of each net. An unmodified parallel tap does not provide the mode isolation shown in the table.
4. Build the selector separately and bench-check each mode before installing it. With power removed, verify polarity, continuity, the selector's inactive branch, and absence of solder bridges. Follow the USB switch manufacturer's pinout and electrical specifications.
5. In Normal mode, verify charging and a known-good transfer with TI Connect CE. In Camera mode, verify USB enumeration, press 4 in VISION to check serial, then press 3 for a real image test.
6. Mechanically secure the breakout and wires to the enclosure so movement cannot pull on motherboard pads. Keep the camera ribbon and programming header accessible behind a service cover. Measure your actual case and cable bends before printing.

The wiring topology is a design for hardware validation. Use a verified pad map for your specific PCB before soldering.
