# Firmware – PlatformIO Commands

The firmware is located in:

`firmware/IAQ-Firmware/`

The project uses PlatformIO with the ESP8266 NodeMCU V3 development board and the Arduino framework.

When opening the entire project root folder in VS Code, PlatformIO commands can be executed through the integrated PowerShell terminal.

## Build Firmware

Compile the firmware and check for errors:

```powershell
& "$env:USERPROFILE\.platformio\penv\Scripts\platformio.exe" run --project-dir ".\firmware\IAQ-Firmware"
```

## Upload Firmware

Compile and upload the firmware to the connected ESP8266:

```powershell
& "$env:USERPROFILE\.platformio\penv\Scripts\platformio.exe" run --target upload --project-dir ".\firmware\IAQ-Firmware"
```

## Serial Monitor

Open the serial monitor to view output from the ESP8266:

```powershell
& "$env:USERPROFILE\.platformio\penv\Scripts\platformio.exe" device monitor --project-dir ".\firmware\IAQ-Firmware"
```

The serial monitor uses a baud rate of 115200, configured in `platformio.ini`.

## Project Configuration

Display the current PlatformIO project configuration:

```powershell
& "$env:USERPROFILE\.platformio\penv\Scripts\platformio.exe" project config --project-dir ".\firmware\IAQ-Firmware"
```

## Important Notes

- Run commands from the IAQ_Slutarbete root directory.

- Make sure the ESP8266 is connected via USB before uploading firmware.

- The PlatformIO executable path assumes a standard Windows PlatformIO installation.

- The firmware project directory is `firmware/IAQ-Firmware/`.

These commands allow firmware development while keeping the entire project open in a single VS Code workspace.

## OLED Display Wiring

The 128x64 SSD1306 display uses SPI. Connect it to the NodeMCU V3 as follows:

| OLED pin | NodeMCU pin | Function |
| --- | --- | --- |
| GND | GND | Ground |
| VCC | 3V3 | Power |
| SCL | D5 (GPIO14) | SPI clock |
| SDA | D7 (GPIO13) | SPI data (MOSI) |
| RES | D0 (GPIO16) | Display reset |
| DC | D4 (GPIO2) | Data/command select |
| CS | D6 (GPIO12) | SPI chip select |

Power off the board before wiring. On this SPI display, the OLED's `SCL` and `SDA` labels mean SPI clock and data; they are not the NodeMCU's I2C pins. The STCC4 and SGP30 continue to use I2C on D1 (SCL) and D2 (SDA).

The display shows the STCC4 CO2, temperature, humidity, and sensor status. Build the firmware after adding the display libraries, upload it, and verify the readings on the display and in the Serial Monitor.