<p align="right">
  <strong>🇺🇸 English</strong> | <a href="README_ES.md">🇦🇷 Español</a>
</p>

# 🎮 Xbox 360 RF Wireless Receiver + Raspberry Pi Pico (RP2040)

Turn any salvaged internal **Xbox 360 RF module** (**Slim S**, **Slim E**, or **Fat / Argon**) into a **native single-cable USB wireless receiver for PC** with zero input lag, up to **4 simultaneous wireless controllers**, real-time Ring of Light player LEDs (P1–P4), hardware Sync button without a console, **3-second hold mass controller shutdown**, and **support-free 3D-printable enclosures**.

<p align="center">
  <img src="media/photos/finished_top.jpg" width="46%" alt="Finished Slim S enclosure top view" />
  <img src="media/photos/inside_closeup.jpg" width="46%" alt="Internal assembly Slim S + Raspberry Pi Pico" />
</p>

---

## ✨ Key Features

- **Single USB Cable & Zero Input Lag:** USB `D+` and `D-` go directly from your PC to Microsoft's native RF board (uses the official Windows Xbox 360 Wireless Receiver driver, full 4-player support, rumble, headsets, and ~10 m range).
- **Passive PIO USB Sniffer (Core 1):** The Raspberry Pi Pico passively taps the 12 Mbps Full-Speed USB bus through two isolation resistors (`R1`/`R2`, `75–120 Ω`) on `GP10`/`GP11`, tracking connected players **P1–P4** in real time with zero background software required on Windows.
- **Native Ring of Light Control (Core 0):**
  - Authentic Xbox 360 startup boot animation.
  - **Short-press Sync:** smooth clockwise pairing spin (~100 ms/quadrant), 3× confirmation flashes, and 4× connected-player flashes.
  - **Long-press Sync (3 seconds):** sends `0x009` (`CTRLR_OFF`) to **power off all wireless controllers at once** and immediately clears all quadrant LEDs.
  - **Boron (Slim 1409) Bit-9 Hold-Time Fix:** adds 1 full trailing `CLOCK` cycle on 10-bit commands so the last bit (Q1 LED / LSB) never corrupts on fast RP2040 timing.
  - **Rock-Solid Reliability:** includes a **4-second Hardware Watchdog** and automatic RF bus LED re-initialization (`0x084`) on consecutive bus errors.
- **Complete 3D-Printable Enclosure Family (`.step` + `.stl`):** custom-designed for **Slim S**, **Slim E** (with an isolated cradle for a `6×6×5 mm` tactile switch), and **Fat (Argon)** — all **100% support-free** with slip-on protective end-caps and a side USB-C cutout for easy reflashing.

---

## 🧰 Bill of Materials (BOM)

- 1× **Xbox 360 RF Module** (Slim S `Model 1409`, Slim E `Model 1529`, or Fat `Argon RF01`).
- 1× **Raspberry Pi Pico (RP2040)** (USB-C or standard Micro-USB).
- 2× **Resistors: `75 Ω`, `82 Ω`, `100 Ω`, or `120 Ω`** (1/4W through-hole or SMD) for the passive USB tap (`R1` & `R2`).
- 1× **USB-A Cable** (standard `~3.5 mm` outer jacket).
- *(Slim E only)* 1× **Standard `6 × 6 × 5 mm` (or `4.3 mm`) tactile switch** wired between `GP2` and `GND`.
- Kapton / electrical tape to insulate solder joints.

---

## 🔌 Wiring Diagram

> ⚠️ **Important Notes:**
> - The RF board operates **strictly at `3.3V`** (powered from the Pico's `3V3(OUT)` Pin 36). **Never connect `5V` to the RF board.**
> - Resistors **`R1` and `R2`** are wired in a **"T" branch (passive tap)** from `D+`/`D-` to `GP10`/`GP11`, **NOT** in series with the main USB data lines.
> - **Never plug in the Pico's USB-C port and the main project USB cable at the same time** to avoid 5V backfeeding between ports.

<p align="center">
  <img src="media/wiring_diagram.png" width="95%" alt="Xbox 360 RF + Raspberry Pi Pico Wiring Diagram" />
</p>

### Quick Pinout Reference

| Signal | Raspberry Pi Pico | Slim S (1409) / Slim E (1529) | Fat (Argon RF01) | USB Cable (PC) |
| :--- | :--- | :--- | :--- | :--- |
| **5V** | `VBUS` (Pin 40) | ❌ *Do not connect* | ❌ *Do not connect* | **Red (+5V)** |
| **3.3V** | `3V3(OUT)` (Pin 36) | Pin 12 | Pin 1 | — |
| **GND** | `GND` (Pin 38 / 3) | Pin 11 | Pin 4 | **Black (GND)** |
| **USB D+** | `GP10` *(via R1 75–120 Ω)* | Pin 6 *(direct)* | Pin 3 *(direct)* | **Green (D+)** |
| **USB D-** | `GP11` *(via R2 75–120 Ω)* | Pin 5 *(direct)* | Pin 2 *(direct)* | **White (D-)** |
| **SYNC** | `GP2` | Pin 13 *(Slim E: ext. switch to GND)* | Pin 5 | — |
| **DATA** | `GP3` | Pin 2 | Pin 6 | — |
| **CLOCK** | `GP4` | Pin 3 | Pin 7 | — |

---

## ⚡ Flashing the Firmware

### Quick Flash (Drag & Drop `.uf2`)
1. With the **main USB cable unplugged**, hold **`BOOTSEL`** on the Raspberry Pi Pico and plug it into your PC via USB-C.
2. Drag [`firmware/XBOX360_RF_RP2040_CUSTOM_V2_1.uf2`](firmware/XBOX360_RF_RP2040_CUSTOM_V2_1.uf2) into the `RPI-RP2` drive.
3. The Pico will reboot automatically. Unplug USB-C, plug in the main project USB cable, and you're ready to go!

### Building from Source (PlatformIO)
Full PlatformIO source is included in [`firmware/`](firmware/). Place [`USBSnifferPIO_RP2040`](https://github.com/angeloINTJ/USBSnifferPIO_RP2040) inside `firmware/lib/` and run:
```bash
pio run -d firmware
```

---

## 💻 Windows Driver Setup (One-Time)

Because internal Xbox 360 RF boards use a different USB PID than the retail PC dongle, Windows initially lists it as *"Unknown Device"*:
1. Open **Device Manager** (`Win + X`).
2. Right-click **Unknown Device** → **Update driver**.
3. **Browse my computer for drivers** → **Let me pick from a list of available drivers**.
4. Select **Xbox 360 Peripherals** → **Xbox 360 Wireless Receiver for Windows** → accept the compatibility warning.

You only need to pair each controller **once**; after that, pressing the Xbox Guide button reconnects automatically!

---

## 🖨️ 3D-Printable Enclosures (0% Supports)

All models include pre-oriented print-ready `.stl` files and full editable `.step` assemblies:

| Console Model | Folder | Outer Dimensions | Highlights |
| :--- | :--- | :--- | :--- |
| **Slim S (1409)** | [`cases/Slim_S/`](cases/Slim_S/) | `109.5 × 60.0 × 12.6 mm` | Fits the original black diffuser ring (or paper/acetate), integrated Sync button, slip-on end-caps with USB-C window. |
| **Slim E (1529)** | [`cases/Slim_E/`](cases/Slim_E/) | `109.5 × 60.0 × 12.6 mm` | Isolated plastic cradle for a `6×6×5 mm` tactile switch between both PCBs. Shares end-caps with Slim S. |
| **Fat (Argon)** | [`cases/Fat_Argon/`](cases/Fat_Argon/) | `101.6 × 84.2 × 12.6 mm` | Fits the Fat PCB with its original white diffuser (`6 mm`), center `SW1` cantilever button, and dedicated slip-on end-caps. |

<p align="center">
  <img src="cases/Slim_S/preview_endcaps_top.png" width="32%" alt="Slim S Case" />
  <img src="cases/Slim_E/preview_slime_inside.png" width="32%" alt="Slim E Switch Cradle" />
  <img src="cases/Fat_Argon/preview_fat_assembly.png" width="32%" alt="Fat Argon Case" />
</p>

**Recommended Print Settings:** PETG or PLA, `0.2 mm` layer height, `0.4 mm` nozzle, **Arachne** perimeter generator (for crisp `XBOX 360` logo engraving), **0% supports**.

---

## 🙏 Credits & Acknowledgments

- **Project Design, Hardware Build, Testing & 3D Printing:** **MBMR 3D Works — Rodrigo Gelso**
- **Firmware Enhancements, Parametric CAD & Documentation Co-Design:** **Google Antigravity (Gemini)**
- **[TechSanti/XBOX-360-RF-RP2040](https://github.com/TechSanti/XBOX-360-RF-RP2040)** — Base V29 dual-core passive USB sniffer & Ring of Light state machine architecture.
- **[angeloINTJ/USBSnifferPIO_RP2040](https://github.com/angeloINTJ/USBSnifferPIO_RP2040)** — RP2040 PIO passive USB 1.1 sniffer library.
- **[EmiMods/RFBoardPico](https://github.com/EmiMods/RFBoardPico)** & **DrTrinity** — Low-level Argon/Boron protocol documentation and trailing clock cycle timing.
- **DrEaD (Printables #1143008)** — Initial Slim RF PCB mounting hole reference.

---

## 📄 License

Licensed under the **MIT License**. See [LICENSE](LICENSE) for details.
