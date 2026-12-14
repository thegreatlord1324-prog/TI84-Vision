# Automatic PIN reinstall design

The target is to restore VISION after a calculator memory clear with the ESP already wired in. There is no user-operated selector. Whenever the ESP is powered and the calculator is awake, the ESP identifies what the calculator is running and uses the matching USB protocol.

## What the PIN does

1. From the regular calculator home screen, enter an assignment such as `274913→A`. Type the digits, press **STO→**, then **ALPHA**, **MATH** for A, and press **ENTER**. The number is an example. Configure a dedicated install PIN rather than reusing a password.
2. The ESP would check the designated variable over USB while the stock OS is available. When the PIN matches, it sends VISION and the required libraries from its own flash. A missing or wrong PIN does not transfer files.
3. When the transfer finishes, open VISION using the launcher supported by your calculator OS. The ESP detects the running app and accepts camera commands automatically.
4. After a calculator memory clear, repeat from the home screen. The ESP still has the installer bundle in its own flash. The PIN is a local install trigger and is separate from the Wi-Fi credentials, device token, and OpenAI API key.

## How the ESP would detect the calculator state

| Calculator state | ESP behavior |
|---|---|
| Calculator asleep or USB link unavailable | Wait for an available connection. |
| Stock OS available | Use the CE file transfer protocol and check the designated variable at a bounded rate. Stop checking during a transfer. Verify that stock OS variable reads are supported on the exact edition and OS before relying on this step. |
| Authorized transfer | Send one fixed, versioned bundle. Latch a successful install so a PIN left in A does not keep triggering transfers while the calculator stays connected. Verify each file acknowledgment and make incomplete installs safe to retry. |
| VISION running | Re-enumerate and recognize the app's USB serial device interface. Send and receive the runtime commands. Resume stock-OS detection after VISION exits and the stock interface returns. |

The ESP32-S3 is the USB host in both the stock-OS and VISION paths. The calculator stays the USB peripheral. That keeps the USB roles fixed and removes the manual selector. The PSRAM-equipped S3 camera board needs native USB access, an appropriate protected 5 V VBUS supply, and a dedicated path to the CE data lines. If retaining the factory port for PC data, the PC and ESP host paths must be isolated. See [Espressif USB Host](https://docs.espressif.com/projects/arduino-esp32/en/latest/libraries/usb_host.html) and the [CE USB serial library](https://ce-programming.github.io/toolchain/libraries/srldrvce.html).

## Implementation status

The shipped AI-Thinker ESP32-CAM and FT232R build uses the opposite USB role for camera traffic: the calculator is the host. The switchless design requires an ESP32-S3 host implementation of CE stock USB transfer and a revised VISION build that presents a USB serial device interface. Its first hardware test is to verify reading a stock calculator variable, sending a test program, and automatically opening the app's serial interface on the same fixed host connection. Use [TI Connect CE](build-guide.md#5-build-and-run-on-the-calculator) to install or restore the current build.

## Acceptance checks

- Power the ESP and CE, then enter the correct PIN from the stock home screen. Files arrive without touching any hardware controls.
- Leave the PIN in A. The running installer sends the bundle once per authorization and does not interrupt VISION.
- Launch and exit VISION. The ESP detects the correct interface in both cases. The camera still gives a real reply after reinstall.
- On a backed-up test calculator, clear memory and show that the same PIN works again. A wrong PIN sends no files. Unplugging during a transfer leaves a retry path.
