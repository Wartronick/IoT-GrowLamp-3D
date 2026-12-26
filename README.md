# IoT GrowLamp 3D — Open-Source Smart Desktop Planter

An open-source, 3D-printed indoor cultivation and propagation station powered by an **ESP32**, **3x constant-current buck LED drivers**, environmental sensing (**DHT11 + LDR**), and **Arduino IoT Cloud** telemetry/dimming.

Originally created in 2021 at **Faculdades da Indústria / SENAI CIC** (Curitiba, PR, Brazil) for **Inova SENAI Paraná 2021** and presented at the **I Simpósio das Faculdades da Indústria**, this `v2.0` desktop prototype has remained running continuously online via Arduino IoT Cloud.

---

## Hardware Gallery & CAD Views

| Bench Test & Live Dashboard | Front Lit Planter |
| :---: | :---: |
| ![Bench Prototype](./images/prototype-bench-dashboard.jpg) | ![Front Lit](./images/prototype-front-lit.jpg) |

| Side Profile (CAD) | Isometric Assembly (CAD) |
| :---: | :---: |
| ![Side View](./Montagem2.JPG) | ![Isometric Assembly](./Montagem3.JPG) |

| 9 x 3 W Star LED Array (`3 x 3` Strings) | 3x Buck Drivers Wiring (`+VIN`, `GND`, `PWM`) | Top Electronics Bay (`LM2596` + `ESP32`) |
| :---: | :---: | :---: |
| ![LED Array](./images/led-array-9x3w.jpg) | ![Buck Drivers](./images/buck-drivers-wiring.jpg) | ![ESP32 & LM2596 Bay](./images/esp32-lm2596-bay.jpg) |

| Arduino IoT Cloud — Web Dashboard | Arduino IoT Cloud — Mobile App |
| :---: | :---: |
| ![Web Dashboard](./images/dashboard-web.jpg) | ![Mobile App](./images/dashboard-mobile.jpg) |

---

## 3D Model Attribution & License

The 3D-printed planter frame is an adaptation of **[Propagation station/planter](https://www.printables.com/model/58220-propagation-stationplanter)** by **Mikolas Zuza** (originally published on PrusaPrinters on March 18, 2021; updated March 29, 2021).

- **Upstream Reference & Original STLs ([`./STL Original/`](./STL%20Original/)):** preserved alongside [`./Stationplanter.pdf`](./Stationplanter.pdf), containing all 7 original unmodified files by **Mikolas Zuza**:
  - [`body_top.stl`](./STL%20Original/body_top.stl)
  - [`body_bottom.stl`](./STL%20Original/body_bottom.stl)
  - [`cup_holder.stl`](./STL%20Original/cup_holder.stl)
  - [`reservoir-pot.stl`](./STL%20Original/reservoir-pot.stl)
  - [`connecting_pin.stl`](./STL%20Original/connecting_pin.stl)
  - [`cup.stl`](./STL%20Original/cup.stl)
  - [`led_holder.stl`](./STL%20Original/led_holder.stl)
- **What Was Adapted in This Remix:**
  - Body/frame adapted in SolidWorks (`Smartpot Original .SLDPRT` → [`1.STL`](./STL/1.STL)–[`6.STL`](./STL/6.STL)) with a top bay for the ESP32 DevKit + LM2596, rear column cutout for the DHT11 sensor, and lower rim mounting for the LDR sensor.
  - Custom LED & buck-driver mounts: [`Led Holder 5 LEDs.STL`](./STL/Led%20Holder%205%20LEDs.STL) and [`New Led Holder.STL`](./STL/New%20Led%20Holder.STL) (replacing the original single-piece `led_holder.stl`).
- **Dual License ([`LICENSE`](./LICENSE)):**
  - **3D CAD / STL Files (`STL/`, `STL Original/`, `SLD/`):** **[CC BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/)** — non-commercial sharing and remixing permitted with credit to **Mikolas Zuza** (original model) and **Alexandre Domingues** (IoT GrowLamp remix). Commercial use of the derived 3D files is prohibited.
  - **ESP32 Firmware & Documentation (`Code_Esp/IoT_GrowLamp_GitHub/`, `README.md`):** **MIT License**.

---

## Repository Structure

| Path | Description |
| :--- | :--- |
| [`./Code_Esp/IoT_GrowLamp_GitHub/`](./Code_Esp/IoT_GrowLamp_GitHub/) | Clean, sanitized ESP32 firmware ready to flash (`IoT_GrowLamp_GitHub.ino`, `thingProperties.h`, `arduino_secrets.h.example`, `sketch.json`) |
| [`./STL/`](./STL/) | Remixed ready-to-print STL files (`1.STL`–`6.STL`, `Led Holder 5 LEDs.STL`, `New Led Holder.STL`) |
| [`./STL Original/`](./STL%20Original/) | Upstream STL files by **Mikolas Zuza** (`body_top.stl`, `body_bottom.stl`, `cup_holder.stl`, `reservoir-pot.stl`, `connecting_pin.stl`, `cup.stl`, `led_holder.stl`) |
| [`./SLD/`](./SLD/) | SolidWorks native parts & assembly (`Montagem3.SLDASM`, `Smartpot Original .SLDPRT`, `1.SLDPRT`–`7.SLDPRT`, LED holders) |
| [`./Eletronics/`](./Eletronics/) | 3D CAD component models (`ESP-WROOM-32`, `LM2596`, `DHT11`, Star LEDs) |
| [`./images/`](./images/) | Prototype build photos and dashboard screenshots |
| [`./.gitignore`](./.gitignore) | Blocks `arduino_secrets.h`, device secret keys, SolidWorks lock files, and legacy `.zip` archives |
| [`./LICENSE`](./LICENSE) | Dual license file (`CC BY-NC 4.0` for 3D CAD + `MIT` for firmware) |

---

## Hardware Architecture & BOM

| Qty | Component | Notes |
| :---: | :--- | :--- |
| 1 | **DOIT ESP32 DEVKIT V1** (`esp32:esp32:esp32doit-devkit-v1`) | Wi-Fi MCU, sensor telemetry, and 5 kHz LEDC PWM generation |
| 1 | **LM2596** DC-DC Buck Converter | Steps down main DC power bus to 5 V for the ESP32 and sensors |
| 3 | **Constant-Current PWM Buck LED Drivers** (`47 µH` inductor, `100 µF / 35 V` cap, `K2679`/`PT4115`-class) | Share common `+VIN`, `GND`, and `PWM` control line; each drives one series string of 3 LEDs |
| 9 | **3 W High-Power Star-PCB LEDs** *(or 5 LEDs in earlier `Led Holder 5 LEDs.STL`)* | Wired as **3 series strings × 3 LEDs** (PAR / Full Spectrum / Warm/Cool White mix) |
| 1 | **DHT11** Temperature & Humidity Module | Mounted in the rear vertical column cutout |
| 1 | **LDR** Photoresistor Module | Mounted at the lower rim facing the plant canopy |
| 1 | **3D-Printed Enclosure** (PLA / PETG) | Remixed Propagation Station body + top electronics bay + LED driver backplate |

### ESP32 Pinout

| GPIO | Macro / Cloud Variable | Direction | Function |
| :--- | :--- | :--- | :--- |
| `GPIO 2` | `LED_PIN` (`LEDC_CHANNEL_0`) | PWM Output | 12-bit, 5 kHz PWM signal wired in parallel to the 3 buck driver `DIM`/`PWM` pins |
| `GPIO 4` | `DHT_PIN` (`temperature`, `humidity`) | Digital I/O | DHT11 ambient temperature (°C) and relative humidity (%) |
| `GPIO 34` | `LDR_PIN` (`ldr`) | Analog Input | LDR light sensor (`0–4095` ADC mapped to `0–100%`) |
| `GPIO 36` *(optional)* | `GND_PIN` (`gNd`) | Analog Input | Optional soil moisture sensor (`ENABLE_SOIL_SENSOR`, input-only pin without internal pull-up) |

---

## Arduino IoT Cloud Setup & Flashing

1. **Create your Thing in Arduino IoT Cloud** with these variables (matching [`thingProperties.h`](./Code_Esp/IoT_GrowLamp_GitHub/thingProperties.h)):
   - `pWm` — `int`, **Read & Write**, *On Change* (Dashboard Slider `0–1024`)
   - `temperature` — `CloudTemperature`, **Read Only**, *Periodically (1 s)*
   - `humidity` — `CloudRelativeHumidity`, **Read Only**, *Periodically (1 s)*
   - `ldr` — `int`, **Read Only**, *On Change*
   - `gNd` — `int`, **Read Only**, *On Change*
2. **Configure credentials locally** inside [`./Code_Esp/IoT_GrowLamp_GitHub/`](./Code_Esp/IoT_GrowLamp_GitHub/):
   - Copy `arduino_secrets.h.example` to `arduino_secrets.h` (already ignored by `.gitignore`).
   - Fill in `SECRET_SSID`, `SECRET_OPTIONAL_PASS`, and `SECRET_DEVICE_KEY`.
   - Set your Thing's `DEVICE_LOGIN_NAME` UUID in `thingProperties.h`.
3. **Install Libraries & Flash:**
   - Board: **`DOIT ESP32 DEVKIT V1`** (`esp32:esp32:esp32doit-devkit-v1`)
   - Libraries: `ArduinoIoTCloud`, `Arduino_ConnectionHandler`, `DHT sensor library`
   - Upload [`IoT_GrowLamp_GitHub.ino`](./Code_Esp/IoT_GrowLamp_GitHub/IoT_GrowLamp_GitHub.ino).

### Improvements in `IoT_GrowLamp_GitHub.ino` (vs. Legacy `jan23c` / `Grow.txt` Draft)
- **Full `0–100%` PWM Range:** fixed integer division bug `(4095 / valueMax) * min(value, valueMax)` (which previously capped maximum LEDC duty at `3072/4095` = 75%) to `(4095UL * clamped) / valueMax` with negative-value clamping.
- **No Variable Shadowing:** removed local `int pWm = 0;` inside `setup()` so cloud state synchronizes properly.
- **Non-Blocking Sensor Polling:** replaced blocking `delay(200)` loops with a `2000 ms` `millis()` timer tailored for DHT11 sampling while keeping `ArduinoCloud.update()` responsive.
- **Clean `LDR` Mapping & Safe `GPIO 36` Handling:** reads `LDR_PIN` into a local variable before assigning `0–100%` to `ldr`, and gates optional soil sensor reads on `ENABLE_SOIL_SENSOR` without invalid `INPUT_PULLUP` calls on input-only ESP32 pins (`GPIO 34–39`).

---

## Video Demos (YouTube — [@Wartronick](https://www.youtube.com/@Wartronick))

- **[Projeto Grow Lamp - Apresentação do Protótipo](https://www.youtube.com/watch?v=IAv2Z-_nbv4)** (`2021-11-25`, `2:58`) — Official Inova SENAI 2021 prototype walkthrough (3D CAD assembly, printed planter, and live Arduino IoT Cloud dashboard).
- **[Projeto Grow Lamp - Etapa 1](https://www.youtube.com/watch?v=5xerqxmq8jM)** (`2021-03-27`, `1:56:49`) — Power-stage prototyping and bench measurements with 3 W LEDs.
- **[Eletrônica de Potência - Introdução ao projeto GROWLAMP](https://www.youtube.com/watch?v=o2fe1wCVTIM)** (`2021-03-02`, `3:00:56`) — Kickoff lecture by Prof. Marcos Alfred Brehm at SENAI CIC introducing the GrowLamp concept.

---

## Funding, Research Impact & Related Publication

- **CNPq / CATALISA ICT Grant (`TEC2020261000066`):** This open-source prototype served as the technical proof-of-concept that secured a **CNPq** research grant under the **Edital CATALISA ICT – Planos de Inovação** (*SEBRAE / CNPq / Fundep*), funding the **Urban Farm 4.0** R&D project (`R$ 316,520.00`, `2022–2024`, in partnership with Broto Fácil — later commercial prototypes transitioned to a custom mechanical structure independent of the `CC BY-NC 4.0` upstream STLs).
- **Journal Paper (2024):** Domingues, A., Brehm, M. A., Kirilo, C. Z., & Espirito Santo, J. F. C. (2024). *Protótipo Growlamp com Interface IoT para Cultivo Urbano de Plantas* / *Growlamp Prototype with IoT Interface*. **South American Development Society Journal (SADSJ)**, 10(29), 47–59. DOI: `10.24325/issn.2446-5763.v10i29p47-59`.

---

## Author & Acknowledgments

- **Author:** **Alexandre Domingues** ([Portfolio](https://wartronick.duckdns.org/))
- **Honorable Mention:** **Prof. Marcos Alfred Brehm** (*Faculdades da Indústria / SENAI CIC*) — honored for his mentorship, technical guidance, and essential support as academic advisor throughout the development and validation of the GrowLamp project.
