/*
  XBOX 360 SLIM (BORON) RF + RP2040 - CUSTOM EDITION
  Basado en TechSanti/XBOX-360-RF-RP2040 V29 + comandos Boron de EmiMods/RFBoardPico

  Mejoras agregadas:
  1. Pulsacion larga (3s) en boton SYNC -> envia 0x009 (CTRLR_OFF) para apagar
     todos los joysticks inalambricos + confirmacion visual (2 destellos).
  2. Timeout de seguridad en fases de confirmacion de LEDs (HANDOFF/FLASH).
  3. Efecto glow/breathing verde en el LED central (Boron 0x0BF) cuando no hay
     controles conectados, volviendo automaticamente a verde fijo al conectar o sincronizar.
*/

#include <Arduino.h>
#include <hardware/watchdog.h>
#include "x360_rf_config.h"
#include "rf_bus.h"
#include "sync_button.h"
#include "x360_usb_monitor.h"
#include "ring_logic.h"

#if !__has_include(<USBSnifferPIO_RP2040.h>)
#error "Falta la libreria USBSnifferPIO_RP2040 en lib/."
#endif

void setup() {
#if X360_RF_DEBUG
  Serial.begin(115200);
#endif

  X360RfBus::beginPinsOriginal();
  delay(2500);

  // Watchdog hardware (4s): auto-reinicia la Pico ante cualquier cuelgue o glitch electrico.
  watchdog_enable(4000, 1);
  watchdog_update();

  (void)X360RfBus::startBootAnimationOriginal();
  watchdog_update();
  x360RingBegin();
}

void loop() {
  watchdog_update();
  x360RingService();
  delay(1);
}

void setup1() {
  x360UsbMonitorSetupCore1();
}

void loop1() {
  x360UsbMonitorLoopCore1();
}
