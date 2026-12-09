#pragma once
#include <Arduino.h>

// ==================== PINOUT (TechSanti original) ====================
static constexpr uint8_t X360_RF_SYNC_PIN  = 2;
static constexpr uint8_t X360_RF_DATA_PIN  = 3;
static constexpr uint8_t X360_RF_CLOCK_PIN = 4;

// Tap USB pasivo: D+ en GPIO10 (via R1 75-100R), D- en GPIO11 (via R2 75-100R).
static constexpr uint8_t X360_USB_DP_PIN = 10;
static constexpr uint8_t X360_USB_DM_PIN = 11;

// ==================== BOOT / ESTADO NORMAL ====================
static constexpr uint32_t X360_POST_ORIGINAL_BOOT_GUARD_MS = 7000;
static constexpr uint32_t X360_PLAYER_MASK_STABLE_MS       = 40;

// ==================== BOTON SYNC (SHORT = SYNC, LONG = OFF) ====================
static constexpr uint32_t X360_SYNC_DEBOUNCE_MS      = 20;
static constexpr uint32_t X360_SYNC_REARM_HIGH_MS    = 35;
static constexpr uint32_t X360_SYNC_LONG_PRESS_MS    = 3000;

// ==================== SESSAO DE SINCRONISMO ====================
static constexpr uint32_t X360_SYNC_TIMEOUT_MS       = 15000;
static constexpr uint32_t X360_SYNC_ROTATE_STEP_US   = 100000;

// Ordem fisica horaria: P1 (sup.esq) -> P2 (sup.dir) -> P4 (inf.dir) -> P3 (inf.esq).
static constexpr uint8_t X360_SYNC_ROTATE_MASKS[4]   = {0x01, 0x02, 0x08, 0x04};

// Confirmacao: todos 3x; depois TODOS os Players conectados 4x e ficam fixos.
static constexpr uint8_t  X360_CONFIRM_ALL_FLASH_COUNT    = 3;
static constexpr uint8_t  X360_CONFIRM_PLAYER_FLASH_COUNT = 4;
static constexpr uint32_t X360_CONFIRM_ALL_ON_MS          = 300;
static constexpr uint32_t X360_CONFIRM_ALL_OFF_MS         = 300;
static constexpr uint32_t X360_CONFIRM_PLAYER_ON_MS       = 300;
static constexpr uint32_t X360_CONFIRM_PLAYER_OFF_MS      = 300;
static constexpr uint32_t X360_CONFIRM_STAGE_GAP_MS       = 20;

// Safety timeout por fase de confirmacao/shutdown caso o barramento RF trave.
static constexpr uint32_t X360_STAGE_SAFETY_TIMEOUT_MS    = 6000;

// Hold curto para manter o Player visivel enquanto a mascara V6 consolida.
static constexpr uint32_t X360_DETECTED_HOLD_MS           = 1800;

// ==================== SHUTDOWN DE CONTROLES (LONG PRESS 3s) ====================
static constexpr uint8_t  X360_SHUTDOWN_FLASH_COUNT       = 2;
static constexpr uint32_t X360_SHUTDOWN_FLASH_ON_MS       = 150;
static constexpr uint32_t X360_SHUTDOWN_FLASH_OFF_MS      = 150;

// ==================== BORON (SLIM) IDLE GLOW ====================
// Desactivado por defecto: 0x0BF activa un override en placas Slim 1409 que
// enciende Q1 y puede interferir con el comando de Sync consecutivo.
#define X360_ENABLE_BORON_IDLE_GLOW 0
static constexpr uint32_t X360_BORON_IDLE_GLOW_DELAY_MS   = 1000;

#define X360_RF_DEBUG 0
