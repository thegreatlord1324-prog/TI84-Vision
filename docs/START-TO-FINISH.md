# Build TI-84 Vision from start to finish

This walkthrough is for the TI-84 Plus CE. The project gives the calculator three photo modes. Press **1** to explain a problem, **2** for a hint, or **3** to describe a photo. Start with the bench wiring, get a real reply, then use the separate final hardware design to plan the permanent side mount. The published code and steps 1–5 cover the bench build.

## What happens when you press a key

| Part | What it does |
|---|---|
| [Calculator app](../calculator/src/main.c) | Reads the keypad, sends a serial command, and wraps and scrolls the reply on the display. |
| FT232R adapter | Converts the calculator's USB serial connection into 3.3 V UART signals for the ESP32. It carries commands and replies. |
| [ESP32-CAM firmware](../VisionSidecar/VisionSidecar.ino) | Takes a JPEG with the OV2640, connects to Wi-Fi, and sends the photo to the backend over HTTPS. The photo travels from the ESP directly to the backend. |
| [Python backend](../server.py) | Checks the device token, sends the image and a mode-specific prompt to the OpenAI Responses API, and returns short plain text. The OpenAI key lives on this server. |

## 1. Gather the hardware

Use a TI-84 Plus CE, an AI-Thinker ESP32-CAM with OV2640 and its ESP32-CAM-MB programmer, a genuine FT232R adapter with 3.3 V UART signals, a Mini-USB host/OTG adapter for the CE, and a separate regulated 5 V USB supply rated for at least 1 A. Get USB data cables, hookup wire, a multimeter and soldering tools. Use the [parts list](build-guide.md#1-parts) and [pictures](visual-guide.md) to identify the pieces. For a permanent motherboard installation, defer buying the power and USB isolation components or designing the housing until you have identified the board revision and read the [internal wiring plan](internal-mount.md).

## 2. Set up and test the server

1. Download the repo or clone it and open its root directory. Create an OpenAI API project key with API billing enabled.
2. Generate a separate device token with `python -c "import secrets; print(secrets.token_urlsafe(32))"`. Store the two secrets privately.
3. Deploy the Python app as an HTTPS web service. For Render, use build command `pip install -r requirements.txt` and start command `waitress-serve --listen=0.0.0.0:10000 server:app`. Set `OPENAI_API_KEY` and `SIDECAR_TOKEN` in the host's environment. `OPENAI_MODEL` is optional and defaults to `gpt-5.4-mini`.
4. Copy the assigned HTTPS address. In PowerShell, with the same device token already loaded into the shell environment, run this command against a real JPEG of a simple problem.

```powershell
curl.exe -fS -H "Authorization: Bearer $env:SIDECAR_TOKEN" -H "Content-Type: image/jpeg" --data-binary "@worksheet.jpg" "https://YOUR-HOST/capture/explain"
```

**Check:** Get a text reply before you assemble anything. A 401 indicates a token mismatch. A 400 indicates an invalid JPEG or content type. A 502 means inspect the server logs and check the OpenAI key, billing and selected model.

## 3. Configure and flash the camera

1. Install Arduino IDE and Espressif's ESP32 Arduino board package 3.x. Select **AI Thinker ESP32-CAM**.
2. In `VisionSidecar/`, copy `settings.example.h` to `settings.h`. Set your 2.4 GHz Wi-Fi network name and password, server URL without a trailing slash, and the same device token as the backend. Add the trusted root certificate PEM for the server's actual certificate chain. The ESP uses it to verify the HTTPS host.
3. Insert the module into the ESP32-CAM-MB programmer, select its COM port, and upload `VisionSidecar.ino`. Open Serial Monitor at 115200 baud and look for **Camera ready**. Disconnect the programmer before applying external power.

## 4. Wire the bench setup

Unplug power from both boards before wiring. Verify the FTDI's idle TX voltage is around 3.3 V before joining it to the ESP32.

| From | To |
|---|---|
| FTDI TXD | ESP32-CAM IO13 |
| FTDI RXD | ESP32-CAM IO14 |
| FTDI GND | ESP32-CAM GND |
| Regulated supply 5 V | ESP32-CAM 5V |
| Regulated supply ground | ESP32-CAM GND |

Leave FTDI VCC insulated. Leave the ESP's microSD slot empty because the project uses those pins for UART. The camera is already attached by its ribbon connector. Check the wiring and then power the ESP with the separate 5 V source.

1. Connect the FTDI to your computer. Open a terminal at **9600 baud, 8N1**, with newline ending.
2. Send `PING`. Expect `OK Camera link connected`.
3. Aim the camera at a well-lit printed problem and send `EXPLAIN`. Expect a short reply prefixed by `OK`. This isolates the camera, network, server, and OpenAI path before you connect the calculator.

## 5. Install and run VISION

1. Connect the CE to your computer with its usual data cable. In [TI Connect CE](https://education.ti.com/en/products/computer-software/ti-connect-ce-sw), transfer the included [VISION.8xp](../VISION.8xp) and the matching [CE runtime libraries](https://github.com/CE-Programming/libraries/releases). To rebuild from source, install CE Toolchain v15.0 and run `make` inside `calculator/`.
2. Check your calculator's OS version and use a native-program launcher that supports that edition and OS. See [calculator installation](build-guide.md#5-build-and-run-on-the-calculator).
3. Disconnect the computer. Connect the Mini-USB host adapter to your calculator and plug the FTDI into the host adapter. Power the ESP independently.
4. Open VISION and press **4** for the link test. Aim at a printed problem and press **1**. Use **Up/Down** to scroll and **CLEAR** to exit.
5. Try **2** to get a hint and **3** to describe a different photo. Repeat several times with a bright, legible target before installing the hardware permanently.

**If it fails:** No USB connection points to the host adapter or FTDI. A failed PING with USB connected points to UART, ground or ESP power. A good PING followed by a capture error points to the camera ribbon, camera initialization, Wi-Fi, HTTPS certificate, clock, or backend. Retest those with the PC terminal before changing the motherboard.

## 6. Plan the permanent, battery-powered build

Use the [CE board photos](visual-guide.md#2-identify-the-plus-ce-motherboard) to orient the board, then follow the [internal wiring plan](internal-mount.md). Disconnect the battery before opening the calculator. Verify each wire's actual board pad with a meter and document it before soldering. The final ESP32-S3 stays the USB host and requires a revised VISION app. If you retain factory PC transfers, automatically isolate the two data paths and their power supplies. For the final build, the camera runs from the calculator’s own protected battery through a regulated internal power stage. See the [calculator-powered design](internal-mount.md#calculator-powered-final-build). The separate 5 V supply in the bench steps is only for testing the earlier prototype. Exact pads and mounting dimensions depend on the board and enclosure in your hands.

Before permanent mounting, verify normal charging, isolation between the USB host paths, automatic USB detection, and a real photo answer with the final hardware. If retaining PC transfers, test those too. Then secure the case and wires with strain relief and keep the camera ribbon and programmer accessible for service.

## 7. Restore after a reset

To restore the current build after removing the app or clearing its storage, use TI Connect CE and repeat step 5. Back up your files before any All Memory reset. The video-style [PIN reinstall](pin-reinstall.md) is a future installer design. It requires validating stock-OS file transfer and adding automatic USB interface detection before it can replace the computer-based install.

### How the proposed password install works

With the ESP powered and the calculator on its regular home screen, you would enter a dedicated PIN into a stock calculator variable, for example `274913→A`. The ESP would detect the stock interface automatically. No mode selector is needed in this design. The ESP would read the variable over USB, check it against its configured PIN, and transfer VISION and its libraries from its own flash when the PIN matches. Clearing calculator memory leaves that flash intact, so you would repeat the same steps to reinstall. See the [PIN entry and transfer walkthrough](pin-reinstall.md#what-the-pin-does) for the key sequence, hardware behavior, and current limits.

**Verification status:** VISION compiled with CE Toolchain v15.0. The backend passed local authentication and request-handling checks with a simulated OpenAI response. The camera sketch, board-specific permanent wiring, and full live flow still require bench validation.
