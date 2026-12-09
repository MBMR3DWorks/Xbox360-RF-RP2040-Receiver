#include "sync_button.h"
#include "x360_rf_config.h"
#include <Arduino.h>

namespace {
volatile bool g_irqSeenFalling = false;
uint32_t g_lowSinceMs = 0;
uint32_t g_highSinceMs = 0;
bool g_pressed = false;
bool g_longFired = false;
bool g_waitRearm = false;

void onSyncFalling() {
  // ISR minimo: apenas registra que houve borda de descida (clique muito curto).
  g_irqSeenFalling = true;
}
}

void x360SyncButtonBegin() {
  g_irqSeenFalling = false;
  g_lowSinceMs = 0;
  g_highSinceMs = millis();
  g_pressed = false;
  g_longFired = false;
  g_waitRearm = false;

  attachInterrupt(digitalPinToInterrupt(X360_RF_SYNC_PIN), onSyncFalling, FALLING);
}

SyncButtonEvent x360SyncButtonConsumeEvent() {
  const uint32_t nowMs = millis();
  const bool low = (digitalRead(X360_RF_SYNC_PIN) == LOW);

  if (g_waitRearm) {
    if (!low) {
      if (g_highSinceMs == 0) g_highSinceMs = nowMs;
      if (nowMs - g_highSinceMs >= X360_SYNC_REARM_HIGH_MS) {
        g_waitRearm = false;
        g_irqSeenFalling = false;
      }
    } else {
      g_highSinceMs = 0;
    }
    return SyncButtonEvent::NONE;
  }

  if (low) {
    g_highSinceMs = 0;
    if (g_lowSinceMs == 0) g_lowSinceMs = nowMs;

    if (!g_pressed && (nowMs - g_lowSinceMs >= X360_SYNC_DEBOUNCE_MS)) {
      g_pressed = true;
      g_longFired = false;
      g_irqSeenFalling = false;
    }

    if (g_pressed && !g_longFired && (nowMs - g_lowSinceMs >= X360_SYNC_LONG_PRESS_MS)) {
      g_longFired = true;
      g_pressed = false;
      g_waitRearm = true;
      g_lowSinceMs = 0;
      return SyncButtonEvent::LONG_PRESS;
    }

    return SyncButtonEvent::NONE;
  }

  // Pino esta em HIGH (solto)
  if (g_highSinceMs == 0) g_highSinceMs = nowMs;

  if (g_pressed) {
    // Soltou antes de 3s -> clique curto (Sync).
    if (nowMs - g_highSinceMs >= X360_SYNC_REARM_HIGH_MS) {
      g_pressed = false;
      g_lowSinceMs = 0;
      g_irqSeenFalling = false;
      return SyncButtonEvent::SHORT_PRESS;
    }
    return SyncButtonEvent::NONE;
  }

  // Fallback para cliques ultracurtos capturados pela IRQ entre ciclos de polling.
  if (g_irqSeenFalling && (nowMs - g_highSinceMs >= X360_SYNC_REARM_HIGH_MS)) {
    g_irqSeenFalling = false;
    g_lowSinceMs = 0;
    return SyncButtonEvent::SHORT_PRESS;
  }

  g_lowSinceMs = 0;
  return SyncButtonEvent::NONE;
}
