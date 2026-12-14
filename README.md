# TI-84 Vision

Take a photo with a side-mounted ESP32-CAM, send it over Wi-Fi to a vision API, and read the reply on a TI-84 Plus CE. The camera supports three modes for explaining a worksheet problem, giving a hint, and describing a photo.

## Two build stages

- **Bench build:** AI-Thinker ESP32-CAM, FT232R, and a regulated bench USB supply. The published code targets this setup. Use TI Connect CE for installation.
- **Final design:** Permanently soldered ESP32-S3 camera, original calculator battery, and automatic PIN reinstall. The hardware interfaces and installer are still in development. Start with the [final hardware design](docs/internal-mount.md) before buying parts for this version.

## Build from scratch

**[Start here for the complete walkthrough](docs/START-TO-FINISH.md).**
Start with the [picture-led build guide](docs/visual-guide.md) for video frames, the original wiring image, actual CE motherboard photos, and project wiring diagrams.

1. Follow the [parts list and build guide](docs/build-guide.md). Start on the bench with the AI-Thinker ESP32-CAM and a 3.3 V FT232R USB-to-serial adapter.
2. Deploy the included [Python backend](server.py), set its device token and OpenAI API credentials, and test an actual JPEG from your computer before flashing the camera.
3. Configure and flash the [camera firmware](VisionSidecar/VisionSidecar.ino). Verify the camera-to-API path using the FTDI adapter and a computer terminal.
4. Transfer [VISION.8xp](VISION.8xp) and the matching runtime libraries with TI Connect CE. Follow the build guide for the exact installation sequence and keypad controls.
5. Treat the [motherboard wiring plan](docs/internal-mount.md) as a separate development stage. The bench firmware and wiring are specific to the bench hardware.

## How it works

The calculator sends a short command over USB serial. The ESP32-CAM takes a JPEG and sends it via HTTPS to the backend. The backend uses the OpenAI Responses API and returns plain text. The ESP forwards that text to the calculator. The OpenAI API key stays on the backend.

| Component | Status |
|---|---|
| Calculator app | Compiled with CE Toolchain v15.0. Source and binary are included. |
| Backend | Tested locally for authentication, error handling, and image request and reply handling with a simulated API response. |
| ESP32-CAM firmware | Source and configuration are included. Flash and validate on your camera. |
| Internal soldered installation | Wiring design is documented. Exact solder points depend on the calculator board and require continuity checks. |
| PIN reinstall after a reset | [Design and acceptance tests](docs/pin-reinstall.md). The standalone installer is still open. Use TI Connect CE to install or restore this version. |

The original [Silver Edition tutorial](https://www.youtube.com/watch?v=7V_rGwuT2pE&t=1328s) inspired this project. The Plus CE uses a different connection.
