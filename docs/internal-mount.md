# Internal hardware for the monochrome TI-84 Plus

| Part | Role |
|---|---|
| Seeed Studio XIAO ESP32-S3 Sense with camera and antenna | Capture JPEGs and upload over 2.4 GHz Wi-Fi |
| Thin insulated hookup wire and insulated mounting | Connect and secure the electronics inside the stock shell |
| Regulator and any signal-level interface | Select after measuring the actual AAA pack and the link signals |
| USB-C data cable | Flash the XIAO from a computer during development |
| Multimeter, soldering tools, spudger, small screwdriver | Inspect, test, and assemble |

## Identify the board and data connection

Back up calculator programs. Remove the AAA cells before opening the case or checking continuity. Record the PCB ID and photograph the battery contacts and 2.5 mm jack. Compare Bug's Silver Edition wiring diagram with the actual board. [Some 2008 Plus and Silver Edition units shared a PCB](https://www.datamath.org/Graphing/TI-84PLUS_WM08_TL.htm), so verify each pad on your unit.

Identify tip, ring, and ground by continuity. Measure idle link voltages with the calculator powered. Tip and ring are [bidirectional open-drain signals](https://debrouxl.github.io/tilp-linkguide/hardware.html). Select two camera-free GPIOs using [Seeed's pin map](https://wiki.seeedstudio.com/xiao_esp32s3_pin_multiplexing/), and use a compatible bidirectional interface if the measured levels require it. Firmware pulls each signal low or releases it.

## Power and fit

Measure the battery pack across the usable charge range. Measure XIAO startup, capture, and Wi-Fi transmission current before choosing a regulator. Connect the calculator's AAA pack through the validated regulator to the XIAO's documented power input. Verify polarity, supply droop under load, and current draw while the calculator is off. Firmware should idle between requests. If an always-live tap drains the batteries excessively, prototype automatic power control driven by a verified calculator state signal. Test on AAA power with the programming USB disconnected.

Dry-fit the complete camera stack, regulator, wire bends, and antenna before drilling. Mount the flat antenna against the plastic, away from metal contacts. Secure and insulate the electronics and provide wire strain relief. Aim the camera through a small rear aperture. Test readable focus at the intended distance before marking the exact aperture location. The stock shell must close without pressure or pinched wires. If it fails the fit test, revise placement or select a lower-profile camera assembly before cutting the shell.
