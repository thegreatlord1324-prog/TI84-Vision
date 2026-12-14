# Build the internal TI-84 Plus camera

1. **Inspect the calculator.** Back up its programs and confirm you have the monochrome TI-84 Plus. Identify its PCB revision and the actual tip, ring, and ground pads using the [internal hardware guide](internal-mount.md).
2. **Test the camera.** Install Arduino IDE and the Espressif ESP32 board package. Flash [Seeed's camera example](https://wiki.seeedstudio.com/xiao_esp32s3_camera_usage/) through USB-C with the included antenna attached. Confirm your camera variant and photograph printed text at the intended distance.
3. **Test the backend.** Deploy [server.py](../server.py) with [requirements.txt](../requirements.txt). Configure OPENAI_API_KEY and SIDECAR_TOKEN on the server. Give the device its token and a trusted CA for the actual HTTPS endpoint. Test a JPEG from the computer first, then from the XIAO.
4. **Implement the TI link.** Build a program for the monochrome TI-84 Plus and firmware for the XIAO ESP32-S3 Sense. Validate an open-drain PING and reply using the confirmed link points. Then implement Capture, Explain, Hint, and Describe, with a text reply, scrolling, timeout, and retry. Transfer the calculator program from a computer during development.
5. **Validate shared AAA power.** Measure startup and upload peaks, choose the regulator, and check idle draw. With USB disconnected, run captures and verify that neither device resets.
6. **Install internally.** Dry-fit and secure all electronics inside the stock shell. Place the flat antenna against the plastic and align the lens through the rear shell aperture. Verify that the battery door and shell close normally.
7. **Verify the finished device.** Complete ten consecutive photo-and-reply cycles on AAA power. Check readability, failed-network recovery, calculator functions, and off-state battery draw. Record the board revision, confirmed wiring, measured current, and tested software versions.

Use [installation and recovery](pin-reinstall.md) for the current plan after a reset.
