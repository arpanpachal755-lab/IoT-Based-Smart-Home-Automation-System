# ESP32 4-Channel Smart Relay Controller (SinricPro)

An IoT 4-channel smart relay controller built on the **ESP32** using C++ (Arduino Framework) and the **SinricPro** cloud SDK. It enables remote switching of up to four appliances over Wi-Fi and supports integration with smart home ecosystems such as Amazon Alexa and Google Home via SinricPro.

## Features
- **4-Channel Independent Control:** Maps four unique SinricPro Switch Device IDs to dedicated ESP32 GPIO pins (`GPIO 16`–`GPIO 19`).
- **Active-Low Relay Switching:** Properly drives standard active-low relay modules (`LOW` = ON, `HIGH` = OFF).
- **Safe Boot Initialization:** Pre-sets relay GPIO pins to `HIGH` (OFF) prior to configuring `OUTPUT` mode to prevent accidental appliance triggers during boot or reset.
- **Credential Isolation:** Separates Wi-Fi credentials, SinricPro API keys, and Device IDs into a git-ignored `secrets.h` header.

## Hardware & GPIO Pinout

| Relay Channel | ESP32 GPIO Pin | SinricPro Device Macro | Example Device Alias | Active State |
| :--- | :--- | :--- | :--- | :--- |
| Relay 1 (`IN1`) | `GPIO 16` | `ID1` | Bedroom Light | Active-Low (`LOW` = ON) |
| Relay 2 (`IN2`) | `GPIO 17` | `ID2` | Ceiling Fan | Active-Low (`LOW` = ON) |
| Relay 3 (`IN3`) | `GPIO 18` | `ID3` | Desk Lamp | Active-Low (`LOW` = ON) |
| Relay 4 (`IN4`) | `GPIO 19` | `ID4` | Smart Socket | Active-Low (`LOW` = ON) |

> **Power Note:** Power the 4-channel relay board's `VCC`/`JD-VCC` appropriately (5V external supply recommended for multi-relay loads) and ensure a common `GND` between the ESP32 and the relay module.

## Repository Structure

> **Arduino IDE Tip:** Naming the sketch folder `firmware/` with `firmware.ino` allows you to open `firmware/firmware.ino` directly in the Arduino IDE without folder-name mismatch prompts.

```text
IoT-Based-Smart-Home-Automation-System/
├── firmware/
│   ├── firmware.ino          # Main ESP32 firmware sketch
│   └── secrets.example.h     # Template for Wi-Fi, API keys & Device IDs
├── docs/
    └── circuitDiagram.png 
│   └── .gitkeep              # Place your wiring-diagram.png & portal screenshots here
├── .gitignore                # Excludes secrets.h and build artifacts
├── LICENSE                   # MIT License
└── README.md                 # Project documentation & SinricPro setup guide
```

## SinricPro Portal Configuration (Getting API Keys & Device IDs)

Before flashing the firmware, register your room and virtual switch devices on the SinricPro cloud dashboard:

1. **Create an Account:** Sign up or log in at the [SinricPro Portal](https://portal.sinric.pro/).
2. **Create / Select a Room:** Navigate to **Rooms** in the sidebar and create a room (e.g., *Living Room* or *Bedroom*) where your appliances will be grouped.
3. **Define Devices & Assign Aliases:**
   - Go to **Devices** → **Add Device**.
   - Decide how many relay channels you want to control (up to 4 for this firmware) and create one **Switch** device per appliance.
   - Give each device a clear **alias / friendly name** (e.g., `Bedroom Light`, `Ceiling Fan`, `Desk Lamp`, `Smart Socket`) — this is the name you will use in the SinricPro app, Alexa, or Google Home — and assign it to your selected room.
4. **Copy Your Device IDs (`ID1`–`ID4`):**
   - After saving each device, SinricPro generates a unique 24-character **Device ID** for each appliance. Copy all four IDs to map them to `ID1`, `ID2`, `ID3`, and `ID4` in `secrets.h`.
5. **Copy Your API Credentials (`APP_KEY` & `APP_SECRET`):**
   - Navigate to **Credentials** in the left sidebar and copy your **App Key** and **App Secret**.

## Setup & Installation

1. **Clone the Repository**
   ```bash
   git clone https://github.com/arpanpachal755-lab/IoT-Based-Smart-Home-Automation-System.git
   cd IoT-Based-Smart-Home-Automation-System
   ```

2. **Install Required Libraries**
   In Arduino IDE (or PlatformIO), install:
   - **ESP32 Board Package** (by Espressif Systems)
   - **SinricPro** (by Boris Jaeger) and its dependencies (`ArduinoJson`, `WebSockets`)

3. **Configure Credentials**
   Copy `firmware/secrets.example.h` to `firmware/secrets.h`:
   ```bash
   cp firmware/secrets.example.h firmware/secrets.h
   ```
   Open `firmware/secrets.h` and fill in your Wi-Fi credentials, `APP_KEY`, `APP_SECRET`, and the four specific `DEVICE_ID` values obtained from the SinricPro Portal.

4. **Flash the Firmware**
   Open `firmware/firmware.ino` in the Arduino IDE, select your ESP32 board and COM port, and upload the sketch. Open the Serial Monitor at `115200` baud to verify Wi-Fi connection status.

## License
Distributed under the MIT License. See `LICENSE` for more information.
