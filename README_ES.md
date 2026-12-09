<p align="right">
  <a href="README.md">🇺🇸 English</a> | <strong>🇦🇷 Español</strong>
</p>

# 🎮 Receptor Inalámbrico Xbox 360 RF + Raspberry Pi Pico (RP2040)

Convierte cualquier módulo RF interno de **Xbox 360** (**Slim S**, **Slim E** o **Fat / Argon**) en un **receptor inalámbrico USB nativo para PC** con **un solo cable USB**, cero *input lag*, soporte de hasta **4 joysticks simultáneos**, anillo de luces dinámico (P1–P4), sincronización física sin consola, **apagado masivo de controles (3 s)** y **carcasas 3D imprimibles sin soportes**.

<p align="center">
  <img src="media/photos/finished_top.jpg" width="46%" alt="Carcasa terminada vista superior" />
  <img src="media/photos/inside_closeup.jpg" width="46%" alt="Ensamble interno Slim S + Raspberry Pi Pico" />
</p>

---

## ✨ Características principales

- **Un solo cable USB y cero latencia:** Las líneas `D+` y `D-` van directo de la PC al módulo RF nativo de Microsoft (driver oficial de Windows, hasta 4 controles, vibración, headsets y ~10 m de alcance).
- **Sniffer USB pasivo por PIO (Core 1):** La Raspberry Pi Pico espía pasivamente el tráfico USB de 12 Mbps a través de dos resistencias (`R1`/`R2` de `75–120 Ω`) en `GP10`/`GP11`, actualizando en tiempo real los cuadrantes **P1–P4** sin software en segundo plano en Windows.
- **Control nativo del Anillo de Luces (Core 0):**
  - Animación de arranque original de Xbox 360.
  - **Pulsación corta en Sync:** giro horario (~100 ms/cuadrante), 3 destellos de confirmación y 4 destellos de los jugadores conectados.
  - **Pulsación larga en Sync (3 segundos):** envía el comando `0x009` (`CTRLR_OFF`) para **apagar todos los joysticks inalámbricos** a la vez y limpia automáticamente los LEDs.
  - **Fix de timing para placas Slim (Boron 1409):** agrega 1 ciclo completo extra de `CLOCK` al final de cada comando de 10 bits para evitar que el último bit (cuadrante Q1) quede trabado encendido.
  - **Estabilidad total:** incluye **Watchdog por hardware (4 s)** y auto-recuperación del bus RF (`0x084`) ante cualquier glitch eléctrico.
- **Colección completa de carcasas 3D (`.step` + `.stl`):** diseñadas para **Slim S**, **Slim E** (con alojamiento aislado para pulsador `6×6×5 mm`) y **Fat (Argon)**, todas imprimibles con **0% soportes** y con punteras deslizables con ventana USB-C.

---

## 🧰 Materiales necesarios (BOM)

- 1× **Módulo RF de Xbox 360** (Slim S `Model 1409`, Slim E `Model 1529`, o Fat `Argon RF01`).
- 1× **Raspberry Pi Pico (RP2040)** (USB-C o Micro-USB estándar).
- 2× **Resistencias de `75 Ω`, `82 Ω`, `100 Ω` o `120 Ω`** (1/4W o SMD) para el tap USB pasivo (`R1` y `R2`).
- 1× **Cable USB-A** de buena calidad (vaina de `~3.5 mm`).
- *(Solo para Slim E)* 1× **Pulsador táctil estándar `6 × 6 × 5 mm`** (o `4.3 mm`) conectado entre `GP2` y `GND`.
- Cinta aisladora / Kapton para proteger soldaduras.

---

## 🔌 Esquema de conexiones

> ⚠️ **Importante:**
> - El módulo RF funciona **estrictamente a `3.3V`** (alimentado desde `3V3(OUT)` Pin 36 de la Pico). **Nunca conectar `5V` al módulo RF.**
> - Las resistencias **`R1` y `R2`** van en **"T" (derivación)** desde `D+`/`D-` hacia `GP10`/`GP11`, **NO** en serie en el camino principal del USB.
> - **Nunca conectes el puerto USB-C de la Pico y el cable USB principal al mismo tiempo** (evitá retorno de 5V entre puertos).

<p align="center">
  <img src="media/wiring_diagram.png" width="95%" alt="Esquema de conexiones Xbox 360 RF + Raspberry Pi Pico" />
</p>

### Tabla rápida de pines

| Señal | Raspberry Pi Pico | Slim S (1409) / Slim E (1529) | Fat (Argon RF01) | Cable USB (PC) |
| :--- | :--- | :--- | :--- | :--- |
| **5V** | `VBUS` (Pin 40) | ❌ *No conectar* | ❌ *No conectar* | **Rojo (+5V)** |
| **3.3V** | `3V3(OUT)` (Pin 36) | Pin 12 | Pin 1 | — |
| **GND** | `GND` (Pin 38 / 3) | Pin 11 | Pin 4 | **Negro (GND)** |
| **USB D+** | `GP10` *(via R1 75–120 Ω)* | Pin 6 *(directo)* | Pin 3 *(directo)* | **Verde (D+)** |
| **USB D-** | `GP11` *(via R2 75–120 Ω)* | Pin 5 *(directo)* | Pin 2 *(directo)* | **Blanco (D-)** |
| **SYNC** | `GP2` | Pin 13 *(Slim E: botón externo a GND)* | Pin 5 | — |
| **DATA** | `GP3` | Pin 2 | Pin 6 | — |
| **CLOCK** | `GP4` | Pin 3 | Pin 7 | — |

---

## ⚡ Instalación del Firmware

### Opción rápida (arrastrar y soltar `.uf2`)
1. Con el **cable USB principal desconectado**, mantené apretado **`BOOTSEL`** en la Raspberry Pi Pico y conectala a la PC por su puerto USB-C.
2. Arrastrá [`firmware/XBOX360_RF_RP2040_CUSTOM_V2_1.uf2`](firmware/XBOX360_RF_RP2040_CUSTOM_V2_1.uf2) dentro de la unidad `RPI-RP2`.
3. La Pico se reiniciará sola. Desenchufá el USB-C y ya podés conectar el cable USB principal del receptor.

### Compilar desde código fuente (PlatformIO)
El proyecto completo está en [`firmware/`](firmware/). Colocá [`USBSnifferPIO_RP2040`](https://github.com/angeloINTJ/USBSnifferPIO_RP2040) dentro de `firmware/lib/` y ejecutá:
```bash
pio run -d firmware
```

---

## 💻 Driver en Windows (una sola vez)

1. Abrí el **Administrador de dispositivos** (`Win + X`).
2. Clic derecho en **Dispositivo desconocido** → **Actualizar controlador**.
3. **Examinar mi PC** → **Elegir de una lista de controladores disponibles**.
4. Seleccioná **Periféricos de Xbox 360** → **Receptor inalámbrico Xbox 360 para Windows** → aceptar la advertencia.

---

## 🖨️ Carcasas 3D (0% Soportes)

| Modelo | Carpeta | Dimensiones | Notas |
| :--- | :--- | :--- | :--- |
| **Slim S (1409)** | [`cases/Slim_S/`](cases/Slim_S/) | `109.5 × 60.0 × 12.6 mm` | Admite el difusor negro original o papel/acetato interno + punteras deslizables con USB-C. |
| **Slim E (1529)** | [`cases/Slim_E/`](cases/Slim_E/) | `109.5 × 60.0 × 12.6 mm` | Pedestal aislado para pulsador `6×6×5 mm` entre los PCBs. Usa las mismas punteras que Slim S. |
| **Fat (Argon)** | [`cases/Fat_Argon/`](cases/Fat_Argon/) | `101.6 × 84.2 × 12.6 mm` | Admite la placa Fat con difusor blanco original (`6 mm`), botón central `SW1` y punteras propias. |

<p align="center">
  <img src="cases/Slim_S/preview_endcaps_top.png" width="32%" alt="Slim S Case" />
  <img src="cases/Slim_E/preview_slime_inside.png" width="32%" alt="Slim E Switch Cradle" />
  <img src="cases/Fat_Argon/preview_fat_assembly.png" width="32%" alt="Fat Argon Case" />
</p>

**Parámetros recomendados:** PETG o PLA, capa `0.2 mm`, boquilla `0.4 mm`, generador de paredes **Arachne**, **0% soportes**.

---

## 🙏 Créditos y agradecimientos

- **Diseño del proyecto, armado, pruebas e impresión 3D:** **MBMR 3D Works — Rodrigo Gelso**
- **Mejoras de firmware, CAD paramétrico y documentación:** **Google Antigravity (Gemini)**
- **[TechSanti/XBOX-360-RF-RP2040](https://github.com/TechSanti/XBOX-360-RF-RP2040)** — Arquitectura base V29 (dual-core + sniffer USB pasivo + máquina de estados del anillo).
- **[angeloINTJ/USBSnifferPIO_RP2040](https://github.com/angeloINTJ/USBSnifferPIO_RP2040)** — Librería de sniffer USB pasivo por PIO para RP2040.
- **[EmiMods/RFBoardPico](https://github.com/EmiMods/RFBoardPico)** & **DrTrinity** — Documentación del protocolo Argon/Boron y timing de ciclo extra.
- **DrEaD (Printables #1143008)** — Referencia inicial de cotas de anclaje del PCB Slim.

---

## 📄 Licencia

Distribuido bajo licencia **MIT**. Consultá [LICENSE](LICENSE) para más detalles.
