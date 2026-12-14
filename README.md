# TI-84 Vision

The current design adds a camera and Wi-Fi to the **monochrome TI-84 Plus**. The XIAO ESP32-S3 Sense, camera, Wi-Fi antenna, power regulator, and wiring all fit inside the stock shell if the dry fit succeeds. The camera looks through a small rear-shell opening. The calculator's four AAA batteries power the whole assembly. The installed build has no selector switch, external power supply, or USB serial bridge.

**[Start with the full build plan](docs/START-TO-FINISH.md).** Use [Bug's tutorial](https://www.youtube.com/watch?v=7V_rGwuT2pE) and [original wiring reference](https://buymeacoffee.com/bug08/e/487828) to compare his Silver Edition with your specific Plus motherboard. The project adapts his internal connection for a camera-capable board.

The TI program sends a command over the calculator's two-wire link. The XIAO captures a JPEG and uploads it over HTTPS using the internal Wi-Fi antenna. The [Python backend](server.py) holds the OpenAI API key and returns text. The XIAO sends the reply back over the TI link for display.

**Status:** The backend is available. The Plus calculator program, S3 TI-link firmware, board-specific wiring, power circuit, and in-shell fit need implementation or validation. The existing CE binary, C build, and VisionSidecar sketch are historical prototypes for the previous USB design. See [legacy references](docs/visual-guide.md).
