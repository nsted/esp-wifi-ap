# XIAO ESP32S3 — WiFi Access Point

An Arduino sketch that turns the [Seeed XIAO ESP32S3](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/) into a WiFi Access Point and serves a simple status page over HTTP.

## Features

- Creates a password-protected soft AP (`XIAO-AP`)
- Hosts a lightweight web server on `http://192.168.4.1`
- Reports connected client count every 5 s over Serial
- Configurable SSID, password, channel, and max clients

## Hardware

| Item | Details |
|------|---------|
| Board | Seeed XIAO ESP32S3 |
| Core  | ESP32 Arduino core ≥ 2.x |

## Setup

1. Install the **ESP32 board package** in Arduino IDE:  
   `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
2. Select **Board → XIAO_ESP32S3**.
3. Open `xiao-esp32s3-ap.ino` and adjust the constants at the top if needed:

```cpp
const char* AP_SSID     = "XIAO-AP";
const char* AP_PASSWORD = "12345678";  // nullptr = open network
const uint8_t AP_CHANNEL   = 1;
const uint8_t AP_MAX_CONN  = 4;
```

4. Upload and open the Serial Monitor at **115200 baud**.

## Usage

After upload:

1. On your phone or laptop, connect to WiFi network **XIAO-AP** (password `12345678`).
2. Browse to **http://192.168.4.1** — you'll see the status page.
3. Serial output shows the AP info and client count every 5 seconds.

## License

MIT
