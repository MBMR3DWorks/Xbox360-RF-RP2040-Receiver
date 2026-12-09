#pragma once
#include <Arduino.h>

enum class SyncButtonEvent : uint8_t {
  NONE = 0,
  SHORT_PRESS,
  LONG_PRESS
};

void x360SyncButtonBegin();
SyncButtonEvent x360SyncButtonConsumeEvent();
