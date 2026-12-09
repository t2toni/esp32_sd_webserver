# ESP32 SD Web Server (ESP32 NAS)

A lightweight Network Attached Storage (NAS) web server for the **ESP32** built with PlatformIO and the Arduino framework. It turns an ESP32 and an SPI SD card module into a wireless file server with a modern glassmorphic web UI for browsing, uploading, downloading, and deleting files, plus JSON endpoints for storage and system telemetry.

## Features

- **Web-Based File Manager**: Responsive glassmorphic UI with grid/list views, dark mode toggle, drag-and-drop multi-file upload, upload progress bar, and toast notifications.
- **SD Card Storage**: Initializes and serves files from a FAT32-formatted SD card over SPI using `SD.h`.
- **Asynchronous HTTP Server**: Powered by `ESPAsyncWebServer` for non-blocking file transfers and API responses.
- **REST & JSON Endpoints**:
  - `/` — Serves the embedded web interface.
  - `/list` — Lists files on the SD card as JSON (`name`, `size`, `path`).
  - `/upload` — Streams chunked file uploads to the SD card.
  - `/download` — Streams file downloads with MIME-type detection.
  - `/delete` — Deletes files from the SD card.
  - `/status` — Reports Wi-Fi status, IP address, SD capacity/usage, uptime, and free heap.
- **Basic Path Security**: Rejects filenames containing `/`, `\`, or `..` to prevent directory traversal.
- **Auto-Reconnect**: Periodically monitors Wi-Fi connectivity and reconnects automatically if disconnected.

## Technology Stack

- **Hardware**: ESP32 (`esp32dev`), SPI microSD/SD card module
- **Build System & Framework**: [PlatformIO](https://platformio.org/), Arduino framework for Espressif 32 (`espressif32`)
- **Firmware Libraries**:
  - `ESPAsyncWebServer-esphome` — Asynchronous HTTP web server
  - `ArduinoJson` — JSON serialization for `/list` and `/status`
  - `SD`, `FS`, `WiFi` — Built-in ESP32 Arduino libraries
- **Frontend**: Embedded HTML5/CSS3/JavaScript, Tailwind CSS (CDN), Lucide Icons (CDN), Inter font

## Project Structure

```text
esp32_sd_webserver/
├── platformio.ini            # PlatformIO environment, board, and library configuration
├── src/
│   └── main.cpp              # ESP32 firmware (Wi-Fi, SD init, async HTTP server & embedded UI)
├── web/
│   ├── index.html            # Readable web UI template reference
│   └── optimized_index.html  # Minified HTML UI template
├── .gitignore                # PlatformIO, IDE, secrets, and OS ignore rules
└── README.md                 # Project documentation
```

## Hardware Requirements & Wiring

- ESP32 development board (`esp32dev`)
- SPI SD / microSD card module
- FAT32-formatted SD card
- Jumper wires

| ESP32 Pin | SD Card Module |
| --------- | -------------- |
| `5V`      | `VCC`          |
| `GND`     | `GND`          |
| `GPIO5`   | `CS`           |
| `GPIO18`  | `CLK` (`SCK`)  |
| `GPIO23`  | `MOSI`         |
| `GPIO19`  | `MISO`         |

> **Note:** The default Chip Select pin (`SD_CS_PIN`) is `5` in `src/main.cpp`. Update it if your board uses a different GPIO.

## Installation

1. **Install PlatformIO** (either the [PlatformIO IDE extension](https://platformio.org/install/ide?install=vscode) for VS Code or [PlatformIO Core CLI](https://platformio.org/install/cli)).
2. **Clone the repository**:
   ```bash
   git clone https://github.com/t2toni/esp32_sd_webserver.git
   cd esp32_sd_webserver
   ```
3. **Configure Wi-Fi credentials** in `src/main.cpp` (lines 9–10):
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```
   > **Security tip:** Avoid committing personal Wi-Fi credentials to version control.
4. **Build and upload** to your ESP32:
   ```bash
   pio run --target upload
   ```
5. **Open the Serial Monitor** at `115200` baud to view the assigned IP address:
   ```bash
   pio device monitor --baud 115200
   ```

## Usage

1. Wire the SD card module to the ESP32 and insert a FAT32-formatted SD card.
2. Power on the ESP32 and open the Serial Monitor (`115200` baud).
3. Wait for Wi-Fi connection and note the printed IP address (e.g., `http://192.168.1.100`).
4. Open that URL in any browser on the same local network to access the **ESP32 NAS** dashboard.

### API Reference

| Method   | Endpoint                  | Description                                        |
| -------- | ------------------------- | -------------------------------------------------- |
| `GET`    | `/`                       | Serves the web interface                           |
| `GET`    | `/list`                   | Returns JSON array of files stored on the SD card  |
| `POST`   | `/upload`                 | Uploads a file to the SD card                      |
| `GET`    | `/download?file=<name>`   | Downloads the specified file                       |
| `DELETE` | `/delete?file=<name>`     | Deletes the specified file                         |
| `GET`    | `/status`                 | Returns Wi-Fi, SD storage, uptime, and heap stats  |

## Screenshots

> Add screenshots of your running ESP32 NAS web UI (dashboard, grid/list view, dark mode, mobile view) in a `docs/screenshots/` folder and link them below:
>
> ```markdown
> ![ESP32 NAS Dashboard](docs/screenshots/dashboard.png)
> ![Dark Mode & File Grid](docs/screenshots/dark-mode.png)
> ```

## Troubleshooting

- **SD card initialization failed**: Verify SPI wiring (`CS`, `SCK`, `MOSI`, `MISO`), power supply, and that the card is formatted as **FAT32**.
- **Wi-Fi connection fails**: Double-check your SSID/password and ensure the network is 2.4 GHz (ESP32 does not support 5 GHz Wi-Fi).
- **Web page cannot be reached**: Confirm your computer or phone is on the same local network as the ESP32.

## Customization

- **SD CS Pin**: Modify `const int SD_CS_PIN = 5;` in `src/main.cpp`.
- **HTTP Port**: Change `AsyncWebServer server(80);` in `src/main.cpp`.
- **Web Interface**: Edit `web/index.html` and update `index_html` in `src/main.cpp` accordingly.
