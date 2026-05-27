# ESP32 WiFi Access Point

An Arduino sketch that turns any ESP32-family board into a WiFi Access Point and serves a simple status page over HTTP.

## Features

- Creates a password-protected soft AP (`ESP32-AP`)
- Hosts a lightweight web server on `http://192.168.4.1`
- Reports connected client count every 5 s over Serial
- Configurable SSID, password, channel, and max clients

## Compatible Boards

Any ESP32-family board supported by the ESP32 Arduino core, including:

- ESP32 DevKit
- Seeed XIAO ESP32S3 / C3
- ESP32-S2, S3, C3, C6, H2
- Adafruit Feather ESP32, etc.

## Setup

1. Install the **ESP32 board package** in Arduino IDE:  
   `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
2. Select your specific board under **Tools → Board**.
3. Adjust the constants at the top of `esp-wifi-ap.ino` if needed:

```cpp
const char* AP_SSID     = "ESP32-AP";
const char* AP_PASSWORD = "12345678";  // nullptr = open network
const uint8_t AP_CHANNEL   = 1;
const uint8_t AP_MAX_CONN  = 4;
```

4. Upload and open the Serial Monitor at **115200 baud**.

## Usage

1. On your phone or laptop, connect to WiFi network **ESP32-AP** (password `12345678`).
2. Browse to **http://192.168.4.1** — you'll see the status page.
3. Serial output logs AP info and client count every 5 seconds.

## License

MIT
