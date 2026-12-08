# Firmware – PlatformIO Commands

The firmware is located in:

`firmware/IAQ-Firmware/`

The project uses PlatformIO with the ESP8266 NodeMCU V3 development board and the Arduino framework.

When opening the entire IAQ_Slutarbete project root folder in VS Code, PlatformIO commands can be executed through the integrated PowerShell terminal.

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