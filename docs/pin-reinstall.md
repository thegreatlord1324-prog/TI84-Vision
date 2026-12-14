# Calculator PIN reinstall design

The complete target is to restore VISION after deleting it or clearing memory, using only the calculator controls and the installed hardware. The current build uses [TI Connect CE](build-guide.md#5-build-and-run-on-the-calculator) for installation and restoration.

## What the PIN does

The PIN is a local request to copy the saved app from the ESP into the calculator. It is separate from the server's device token and the OpenAI API key. The proposed reinstall flow works offline because the installer holds the files in ESP flash. A calculator memory clear does not erase that flash.

| Step | What you do | What the installer would do |
|---|---|---|
| 1. Enable Install mode | With the calculator and camera powered down, set the proposed selector to **Install**, then power up. Open the stock calculator home screen. | The ESP takes the USB host role and connects to the CE in its ordinary USB transfer mode. |
| 2. Enter your install PIN | For example, enter `274913→A` and press **ENTER**. Use **STO→** for the arrow and **ALPHA**, then **MATH**, for the letter A on the standard CE keypad. `274913` is an example only. | The stock OS stores the number in variable A. The ESP would request A over USB and compare it with the PIN configured on the installer. An absent or wrong value leaves the installer waiting without a transfer. |
| 3. Wait for transfer | Leave the calculator connected in Install mode. | On a match, the installer sends its fixed bundle containing VISION and the required runtime libraries. Completion requires confirmation of each file transfer. Launcher setup depends on the CE OS. |
| 4. Open the app | After transfer, power down, return the selector to **Camera**, power up, and launch VISION using the supported launcher. Press **4** to check the camera link. | The calculator now controls the camera through the runtime serial link. |

After clearing calculator memory, return to the stock home screen and repeat the process. You can enter the example assignment using the calculator's built-in keys even when VISION has been deleted. A PIN stored in a regular calculator variable is visible locally, so choose a dedicated install PIN rather than reusing a password from another service.

**Current status:** These are proposed steps. The ESP firmware still needs the CE USB variable read and file transfers, and the USB role-switch hardware needs testing. Reinstall the current version with TI Connect CE.

## Proposed workflow

1. Put the hardware in Install mode. The calculator acts as a USB peripheral running its stock OS. A USB-host-capable ESP32-S3 with an engineered, switched VBUS supply is a candidate installer host. The AI-Thinker ESP32-CAM in the current bench build would need a separate USB host controller.
2. On the calculator home screen, enter a configured numeric PIN into a designated variable using the stock STO key. A hardware Install-mode switch explicitly enables polling. Validate that the stock OS returns that variable through its USB transfer protocol on the exact calculator OS before relying on this entry method.
3. The installer reads only the designated variable and, on a match, transfers a versioned, fixed bundle from its own flash. Include the CE program and required library files. If a launcher is needed, use the setup supported by that OS and show any user action it requires. Never assume that a successful USB transfer launches executable code.
4. Restore Camera mode, launch VISION, and press 4 to test the link. Keep the install PIN distinct from the backend device token and OpenAI API key. Use the PIN as a local install trigger. It is not a security boundary for physical access.

An ESP32-S3 can act as USB host, but this repository does not yet port TI’s CE transfer protocol to that host or implement the required electronic role/power switch. Establish the normal PC transfer behavior first, then prototype the host using the documented USB API and a known-good CE transfer implementation, such as [ce-link](https://github.com/silo555/ce-link), as a reference. See [Espressif USB Host](https://docs.espressif.com/projects/arduino-esp32/en/latest/libraries/usb_host.html) and [TI memory reset modes](https://education.ti.com/en/customer-support/knowledge-base/ti-83-84-plus-family/product-usage/34871).

## Acceptance checks

- Wrong or missing PIN transfers no files. The correct PIN transfers only the expected files.
- After interruption, a fresh install repairs the incomplete state and reports which transfer failed.
- Delete VISION and its library copies on a backed-up test calculator. Reinstall from the stock home screen, launch it and run a camera request.
- With a backed-up test calculator, repeat after an All Memory reset. Record the calculator edition, OS, firmware version, and any launcher setup still needed.
