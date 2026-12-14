# Legacy pictures and Bug’s original tutorial

Bug’s Silver Edition photos are useful for board comparison. The CE photos, wiring, and binaries below document the earlier prototype. Follow the [current internal Plus plan](START-TO-FINISH.md) for this build.

| Model | Use this reference |
|---|---|
| **TI-84 Plus CE** | The CE teardown and project wiring below. This is the model for VISION.8xp. |
| **TI-84 Plus Silver Edition** | Bug's tutorial and original wiring image. This model uses a different motherboard and link interface. |

## 1. Original tutorial pictures

These are chapter preview frames from Bug's video. Click to start the corresponding chapter. Consult the listed CE step when building this project.

| Video chapter | What to use it for |
|---|---|
| [Project components · 0:00](https://www.youtube.com/watch?v=7V_rGwuT2pE&t=0s)<br>[![Bug tutorial chapter preview](https://i.ytimg.com/vi/7V_rGwuT2pE/hqdefault_13866.jpg?sqp=-oaymwEjCNACELwBSFryq4qpAxUIARUAAAAAGAElAADIQj0AgKJDeAE=&rs=AOn4CLB9rueraXIT23LkgyDkWa5QNTmOJA)](https://www.youtube.com/watch?v=7V_rGwuT2pE&t=0s) | See the scale of the original build. Use the [CE parts list](build-guide.md#1-parts) to buy project parts. |
| [Firmware installation · 3:34](https://www.youtube.com/watch?v=7V_rGwuT2pE&t=214s)<br>[![Bug tutorial chapter preview](https://i.ytimg.com/vi/7V_rGwuT2pE/hqdefault_219866.jpg?sqp=-oaymwEjCNACELwBSFryq4qpAxUIARUAAAAAGAElAADIQj0AgKJDeAE=&rs=AOn4CLCtFtg3knocx6dq6MGrPPxnvidDwg)](https://www.youtube.com/watch?v=7V_rGwuT2pE&t=214s) | See the flashing workflow. Use the [project sketch and Arduino steps](build-guide.md#4-flash-the-esp32-cam) for the camera. |
| [Disassembling the calculator · 4:50](https://www.youtube.com/watch?v=7V_rGwuT2pE&t=290s)<br>[![Bug tutorial chapter preview](https://i.ytimg.com/vi/7V_rGwuT2pE/hqdefault_304000.jpg?sqp=-oaymwEjCNACELwBSFryq4qpAxUIARUAAAAAGAElAADIQj0AgKJDeAE=&rs=AOn4CLCIhHkyHtDaJKLJCof6z2BB-_dAZw)](https://www.youtube.com/watch?v=7V_rGwuT2pE&t=290s) | See the original case being opened. Follow the CE-specific teardown below for your case and battery. |
| [Soldering the ESP32 · 11:07](https://www.youtube.com/watch?v=7V_rGwuT2pE&t=667s)<br>[![Bug tutorial chapter preview](https://i.ytimg.com/vi/7V_rGwuT2pE/hqdefault_670000.jpg?sqp=-oaymwEjCNACELwBSFryq4qpAxUIARUAAAAAGAElAADIQj0AgKJDeAE=&rs=AOn4CLBMQeNKzOQOn4oK0FPBMWb4oKFjHw)](https://www.youtube.com/watch?v=7V_rGwuT2pE&t=667s) | See the original soldering technique. Follow the CE bench and internal diagrams below for your signals. |
| [Using and reinstalling GPT · 19:29](https://www.youtube.com/watch?v=7V_rGwuT2pE&t=1169s)<br>[![Bug tutorial chapter preview](https://i.ytimg.com/vi/7V_rGwuT2pE/hqdefault_1169866.jpg?sqp=-oaymwEjCNACELwBSFryq4qpAxUIARUAAAAAGAElAADIQj0AgKJDeAE=&rs=AOn4CLDk7HV-wcWCAsjJmSYAV2dx1yF6Pw)](https://www.youtube.com/watch?v=7V_rGwuT2pE&t=1169s) | See the workflow that inspired [PIN reinstall](pin-reinstall.md). The current CE build installs using TI Connect CE. |

### Original wiring posted by Bug

[![Bug's Silver Edition and XIAO ESP32-C3 wiring illustration](https://i.imgur.com/t1hMD2Jl.jpeg)](https://imgur.com/a/EiM788S)

Source: [original wiring album linked by Bug](https://imgur.com/a/EiM788S). This image shows the **Silver Edition and XIAO ESP32-C3**. The stock CE connector and the OV2640 camera use the diagrams below.

## 2. Identify the Plus CE motherboard

[![TI-84 Plus CE board photo from the iFixit teardown](https://guide-images.cdn.ifixit.com/igi/5bNBxpK6DAn1BAsD.medium)](https://www.ifixit.com/Teardown/TI-84+Plus+CE+Teardown/118886)

Source: [TheLastMillennial's iFixit teardown](https://www.ifixit.com/Teardown/TI-84+Plus+CE+Teardown/118886). The teardown also links [large PCB photo 1](https://imgur.com/hSq1uyA) and [large PCB photo 2](https://imgur.com/a/vOxjuc3). Use the pictures to locate the connector, compare the board revision, and orient the board. Verify each electrical connection by continuity on your own board.

## 3. Wire and test on the bench

```mermaid
flowchart TB
    TI["TI-84 Plus CE"] <-->|"Mini-USB host adapter"| FT["3.3 V FT232R"]
    FT -->|"TXD to IO13"| ESP["AI-Thinker ESP32-CAM"]
    ESP -->|"IO14 to RXD"| FT
    FT ---|"Common ground"| ESP
    PSU["Regulated 5 V supply"] -->|"5 V and GND"| ESP
```

Leave FTDI VCC open. First use a computer terminal at 9600 baud to send PING to the camera. Next send DESCRIBE to test a real JPEG upload. Finally, swap the terminal for the calculator and press 4 and then 3 in VISION.

## 4. Plan the permanently mounted ESP32-S3

```mermaid
flowchart TB
    BAT["Original TI battery"] -->|"Protected branch"| BOOST["5 V boost stage"]
    BOOST --> S3["Side-mounted ESP32-S3 camera"]
    S3 <-->|"Fixed USB host to device"| CE["CE motherboard"]
    BOOST -->|"Current limit and isolation"| USB["USB host VBUS"]
```

This final design uses automatic interface detection with the ESP32-S3 as host and the CE as peripheral. See the [internal hardware design](internal-mount.md) for charging isolation and PCB verification. The included AI-Thinker sketch and VISION binary are for the bench wiring above.

## 5. Trace a full photo request

```mermaid
sequenceDiagram
    participant C as Calculator
    participant E as ESP32-CAM
    participant S as HTTPS backend
    participant A as OpenAI
    C->>E: Explain, hint or describe
    E->>S: Upload JPEG
    S->>A: Image and mode prompt
    A-->>S: Text answer
    S-->>E: Short text reply
    E-->>C: Display text
```

If the calculator gets no reply, test the same path from left to right. Use PING to test the serial link and the build guide’s curl command to test the backend independently.
