# Permanent motherboard installation

This design connects the ESP32-CAM to the TI-84 Plus CE motherboard through an internal FT232R. The camera is permanently mounted in a side enclosure. The calculator app sees the same USB serial interface as the bench setup. Verify the [bench setup](build-guide.md) before altering the motherboard.

## Calculator-powered final build

The target switchless build uses the calculator's original battery for both the CE and the camera. It has no separate power bank. Preserve the existing TI battery pack, its protection, and the factory charging circuit.

1. Use a verified battery-positive and battery-return connection on the calculator side of the protected pack. Confirm the pack label and the board-side polarity before selecting a connection. Use the stock connector or a compatible interposer. Do not solder to the cell itself.
2. Branch the battery feed through suitable current protection and a low-voltage cutoff into a regulated 5 V boost converter. Select a converter that can supply the camera and the USB host interface at the lowest allowed pack voltage, including startup and capture peaks. Feed the XIAO through its documented 5 V input. Leave its BAT pads unused in this topology so the calculator keeps its original charger as the battery's charging path.
3. Use a common ground for the calculator, power stage and ESP. Keep the ESP's regulated 5 V rail isolated from the calculator's external USB/charging VBUS. The host VBUS path needs separate current limiting and reverse-current isolation before it is connected to the CE. Measure the final idle, capture, upload and charging behavior. Design the ESP to enter a low-power state when the calculator is off so the shared battery does not drain unnecessarily.

The nominal pack voltage and the camera's current draw are different from the regulated USB host supply. Do not treat a 5 V connector, charge contact or existing logic rail on the CE as a spare power output. The exact battery-side connection, regulator, isolation circuit and runtime USB path still require board-specific verification. [TI battery model information](https://education.ti.com/en/product-resources/dpp/84pluscepython-dpp) · [XIAO ESP32-S3 hardware datasheet](https://files.seeedstudio.com/wiki/XIAO/Seeed_Studio_XIAO_ESP32-S3_Series_Datasheet-26.11.3.pdf)

## Earlier FT232R bench architecture

The remaining wiring tables describe the earlier FT232R prototype and its separate test supply. The final camera uses the shared calculator battery path above and the [switchless USB design](pin-reinstall.md).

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
