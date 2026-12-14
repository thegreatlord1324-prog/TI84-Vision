# TI-84 Vision | Lanier Tech Fair build

This guide brings an AI-Thinker ESP32-CAM and TI-84 Plus CE up on the bench before permanent installation. You press a key in VISION, the camera uploads one JPEG to a private HTTPS endpoint, and the calculator displays the reply. Bug's tutorial uses an older TI-84 Plus Silver Edition. Its internal wiring is not the wiring for this CE build. Keep the stock CE circuit board and battery untouched during bench testing. For the final internal revision, see the [motherboard wiring plan](internal-mount.md).

## 1. Parts

- TI-84 Plus CE and its normal computer data cable.
- AI-Thinker ESP32-CAM with OV2640, plus ESP32-CAM-MB programmer board/data cable. The MB is used on the bench.
- FT232RL USB-to-TTL breakout with verified 3.3 V **TX/RX logic**. Choose a board with labeled TXD, RXD, GND and a USB connector. Verify that any voltage selector actually switches I/O voltage. Select a genuine FT232R-based interface for the CE serial driver.
- Mini-USB host/OTG adapter for the calculator with a Mini-A or correctly ID-grounded mini plug and USB-A female receptacle. Add a short USB data cable matching the FTDI breakout. Ordinary calculator-to-PC cables put the CE in device mode.
- Regulated 5 V USB power bank rated for at least 1 A, USB power cable, and a USB 5 V power input breakout that matches your cable. A USB-C sink breakout must include the required CC resistors. Use a protected commercial power bank.
- 26–28 AWG stranded hookup wire, solder and flux, heat-shrink, multimeter, and a PETG printed enclosure with cable strain relief. Use a two-section design with a screw-on service cover.

## 2. Permanent side mount and solder joints

Dry-fit before soldering. Make a full-height narrow PETG housing with a broad flange bonded to the outside of the calculator's right edge/back overlap. Use plastic-compatible adhesive tape for fit testing and permanent plastic-compatible adhesive after testing. Keep the board serviceable inside the permanently attached housing. Keep the lens just behind a clear aperture and aim it away from the user, toward the worksheet when the calculator is held above it. Leave clearance around the antenna, the camera ribbon, the TI charging/USB connector, and the keypad.

Keep the CE-to-FTDI USB plugs intact. Route the short host pigtail in a channel along the top edge. It can be unplugged for TI Connect CE without removing the camera or cutting wires. The ESP32-CAM stays fixed to the side.

With all power unplugged, solder:

| From | To | Purpose |
|---|---|---|
| FTDI TXD | ESP32-CAM IO13 | Commands into the ESP |
| FTDI RXD | ESP32-CAM IO14 | Replies out of the ESP |
| FTDI GND | ESP32-CAM GND | Signal reference |
| Power input 5 V | ESP32-CAM 5V | Camera and Wi-Fi power |
| Power input GND | ESP32-CAM GND | Camera power return |

Insulate FTDI VCC and any handshake pins. Leave ESP IO0, U0T, U0R and 3V3 free for servicing. Leave the microSD slot empty. IO13 and IO14 are shared with the SD interface and this firmware uses them only for serial. The camera ribbon sits in the existing camera connector. There are no camera-ribbon solder joints.

Before powering it, use continuity mode to check adjacent joints for bridges and the three grounds for continuity. Verify 5 V polarity at the disconnected power input, then connect it. With FTDI plugged into a USB host and the ESP disconnected, check that its idle TXD measures about 3.3 V to ground before joining the data wire. Avoid applying external 5 V to the module while the MB programmer powers it.

## 3. HTTPS backend and AI

Example deployment using Render and a private GitHub repository. Upload these source files without any settings.h or secrets. Create a Python Web Service and set:

- Build command: `pip install -r requirements.txt`
- Start command: `waitress-serve --listen=0.0.0.0:10000 server:app`
- Environment: `OPENAI_API_KEY` (an OpenAI API project key with billing), `SIDECAR_TOKEN` (random, generated below), `OPENAI_MODEL` (default `gpt-5.4-mini`).
- Use the assigned https URL. A warm backend is preferable for the demo. If using a service that sleeps, warm it ahead of time and test it on the actual network.

Generate the device token with `python -c "import secrets; print(secrets.token_urlsafe(32))"`. Put the same token in both firmware and backend. The OpenAI key goes only in Render's environment. The backend forwards the image and a short mode-specific prompt via the Responses API. It sends an ASCII reply under 460 characters. The app has no endpoint to retrieve earlier photos and the backend does not write them to disk.

Test from PowerShell with a real photo and the device token already set in the shell:

```powershell
curl.exe -fS -H "Authorization: Bearer $env:SIDECAR_TOKEN" -H "Content-Type: image/jpeg" --data-binary "@worksheet.jpg" "https://YOUR-HOST/capture/explain"
```

Expect plain text. A 401 means a token mismatch. A 502 means check the backend log, OpenAI billing, and the model setting. When substituting a model, verify that it accepts images and supports the Responses API.

## 4. Flash the ESP32-CAM

1. Install Arduino IDE and Espressif's Arduino ESP32 board package 3.x. Select **AI Thinker ESP32-CAM** and use its normal PSRAM-enabled configuration.
2. Copy VisionSidecar/settings.example.h to settings.h in the same directory. Enter the 2.4 GHz Wi-Fi credentials, your HTTPS URL without a trailing slash, and the device token. Paste the trusted root CA PEM for your actual backend certificate chain into SERVER_ROOT_CA. On your PC inspect the HTTPS certificate chain, note the root name, and download the corresponding root PEM from the issuing CA. A renewed server leaf should continue working under the same trusted root.
3. Connect the module to the ESP32-CAM-MB programmer, select its COM port, and upload VisionSidecar.ino. If upload stalls at Connecting, follow the programmer's boot procedure. For a manual adapter, GPIO0 is grounded during reset to enter the bootloader, then released before resetting into normal operation. Keep flash/UART signals at 3.3 V.
4. Open Serial Monitor at 115200. Look for Camera ready. Disconnect the programmer before attaching external power. The FTDI link to the TI uses 9600 8N1, separate from the programmer UART.
5. On the bench, connect the FTDI to the computer first, with the data and ground solder joints in place and the ESP32-CAM powered by 5 V. Open the FTDI COM port at 9600, set newline ending, and send PING. Expect OK Camera link connected. Send DESCRIBE while aiming at a large printed target. This verifies the complete camera-to-AI path before adding the CE.

## 5. Build and run on the calculator

1. Install the [CE C/C++ Toolchain](https://github.com/CE-Programming/toolchain) on the PC. Use a matching recent [CE library bundle](https://github.com/CE-Programming/libraries/releases) that includes graphx, keypadc, usbdrvce and srldrvce.
2. Use the included [VISION.8xp](../VISION.8xp), or run `make` inside calculator/ to rebuild it. Transfer VISION.8xp and the runtime library bundle with TI Connect CE over your normal PC cable.
3. Launch VISION through a native-program launcher supported by your exact CE OS. For CE OS 5.8.5, check the [arTIfiCE v3 compatibility page](https://yvantt.github.io/arTIfiCE/) for your calculator edition. First verify that your installed launcher can run a simple native CE program. Do not assume the tutorial's loader supports your calculator.
4. Disconnect the PC cable, connect the host pigtail, power the camera, and run VISION. Press **4** and wait for the link confirmation. Press **3** for Describe, **1** for Explain, or **2** for Hint. Up and Down scroll the answer. CLEAR exits.
5. If the app stays on Connect the FTDI adapter, check that your mini plug sets Host mode. If USB opens but PING never returns, check the power, crossed UART lines, and common ground. If PING works but the upload fails, check Wi-Fi, the HTTPS root, the clock, and the backend in that order. If the app sits on Waiting with no reply, exit and reopen it after checking sidecar power and the UART connection.

## 6. Final fit and demo

Measure the actual board and cable bends before printing. Test with a paper copy of the lens opening and leave working clearance around the camera. An adjustable mockup lets you test several lens angles before you commit to the permanent shell. Check close-up focus by photographing a large, well-lit question and trying several distances. Starting with one line of large print helps isolate optics from AI mistakes. Only mount the case permanently once PING and ten consecutive captures work with the complete setup.

Keep a test log for the fair. Record response time, whether the equation was transcribed accurately, and whether the explanation was correct. Include both clear print and an intentionally blurry photo to demonstrate the retake behavior.

VISION.8xp was built with CE Toolchain v15.0. Backend authentication, invalid request handling, and image payload and reply handling were tested using a simulated OpenAI response. The ESP32 sketch and the full hardware/API path still need hardware validation.

## References

- [Bug's original tutorial](https://www.youtube.com/watch?v=7V_rGwuT2pE&t=1328s)
- [CE Toolchain USB example](https://github.com/CE-Programming/toolchain/blob/master/examples/library_examples/srldrvce/srl_echo/src/main.c)
- [Espressif AI-Thinker camera GPIO definitions](https://github.com/espressif/arduino-esp32/blob/master/libraries/ESP32/examples/Camera/CameraWebServer/camera_pins.h)
- [OpenAI image input guide](https://developers.openai.com/api/docs/guides/images-vision)
- [Render Flask deployment](https://render.com/docs/deploy-flask)
