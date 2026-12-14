# Final internal hardware design

The target is a permanently mounted ESP32-S3 camera on a TI-84 Plus CE, powered by the calculator's original battery. The ESP stays the USB host. There is no external power bank and no manual mode selector. This is a hardware design awaiting board-specific measurements and firmware support. The [bench build](build-guide.md) uses different boards and can be tested without changing the calculator.

## Parts for the final design

| Part | Role |
|---|---|
| TI-84 Plus CE and its original protected battery | Calculator UI and shared power source |
| Seeed XIAO ESP32-S3 Sense | Side camera, Wi-Fi, native USB host |
| Protected 5 V boost power stage | Regulates the existing battery feed for the module |
| USB host power and isolation circuitry | Current-limits host VBUS and prevents backfeed |
| Automatic USB isolation, if retaining the PC data port | Keeps the external PC and internal ESP from driving the same CE USB signals |
| Side enclosure and strain relief | Permanently mounts the camera while keeping the board serviceable |

The power-stage and isolation components depend on measurements and the verified PCB pinout. A complete board schematic and exact orderable parts for those stages are still pending.

## Calculator-powered final build

1. Preserve the original TI battery pack, its protection, and the factory charging circuit. Identify a verified board-side battery-positive and battery-return connection. Confirm the pack label and polarity. Use the stock connector or an appropriate interposer. Do not solder to the cell.
2. Branch from the protected battery feed through suitable current protection and low-voltage cutoff into a regulated 5 V boost stage. Verify capacity at the lowest allowed battery voltage under startup, capture and upload loads. Use the camera board's documented 5 V input. Leave its BAT pads unused so the stock TI circuit remains the battery charger.
3. Share signal ground. Isolate the boosted rail from the factory port's charging VBUS and design the host VBUS path with current limiting and reverse-current protection. Verify that the internal host connection does not feed the TI charger from the same battery. Resolve that isolation on the actual PCB before powering a prototype.
4. Measure battery and rail behavior with the stock calculator awake, asleep, charging, and capturing and uploading. Plan an idle power state that preserves automatic detection when the calculator wakes. A camera left polling continuously can drain the shared battery.

[TI battery model information](https://education.ti.com/en/product-resources/dpp/84pluscepython-dpp) · [XIAO ESP32-S3 hardware datasheet](https://files.seeedstudio.com/wiki/XIAO/Seeed_Studio_XIAO_ESP32-S3_Series_Datasheet-26.11.3.pdf)

## Automatic USB connection

The internal ESP is the USB host and the CE is the USB peripheral both on the stock home screen and inside VISION. Keep the CE ID configuration consistent with device mode. The ESP should detect the running interface and select its protocol in firmware. The [PIN reinstall design](pin-reinstall.md) describes this flow. The included bench VISION binary uses USB host mode and must be adapted before it can run on this final connection.

If the original port will still transfer files to a PC, the design needs mutually exclusive data routing, plus VBUS isolation. Both host paths must never drive the lines at the same time. Automatic routing and charging compatibility are open design items. Do not assume an external USB cable can be plugged in safely with the internal host wired in parallel.

## Verify your PCB before soldering

- Back up files, disconnect battery and USB power, and photograph the full board revision and connector.
- Use the [CE teardown photos](visual-guide.md#2-identify-the-plus-ce-motherboard) for orientation and a labeled breakout and continuity measurements to identify D+, D−, ID, VBUS and GND. Verify the battery connection independently. The repo does not establish exact pad locations for your board.
- Validate the regulator and both USB paths on the bench before permanent installation. Confirm charging, safe isolation, absence of backfeed, USB enumeration, a full PIN reinstall, and a real camera request before mounting the housing.
