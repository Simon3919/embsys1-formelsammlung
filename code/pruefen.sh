#!/usr/bin/env bash
# Prüft alle Codebeispiele.   Aufruf:  bash code/pruefen.sh
#   GCC=...      Compiler, falls gcc nicht im Pfad ist
#   HAL_G4=...   Ordner eines CubeIDE-Projekts für den STM32G4 (mit Core/Inc und Drivers):
#                prüft zusätzlich die Beispiele mit HAL-Aufrufen gegen die echten Header.
#                CubeIDE kopiert nur die Header der benutzten Module, der Rest wird übersprungen.
set -u
cd "$(dirname "$0")" || exit 1
GCC="${GCC:-gcc}"
BAU="../build/code"; mkdir -p "$BAU"
WARN="-Wall -Wextra -Werror"
"$GCC" -std=c11 $WARN -o "$BAU/test" ringbuffer.c lut.c filter.c crc.c fsm.c taster.c encoder.c pid.c modbus.c ble.c at.c test/test.c -lm && "$BAU/test" || exit 1

if [ -n "${HAL_G4:-}" ]; then
  T="$HAL_G4/Drivers/STM32G4xx_HAL_Driver/Inc"; C="$HAL_G4/Drivers/CMSIS"
  [ -f "$T/stm32g4xx_hal.h" ] || { echo "HAL_G4: kein Projekt für den STM32G4 gefunden."; exit 1; }
  hal() {   # hal datei MODUL ...
    local f="$1.c" d="" m; shift
    for m in "$@"; do
      [ -f "$T/stm32g4xx_hal_$(echo "$m" | tr 'A-Z' 'a-z').h" ] || { echo "$f: übersprungen, Header von $m fehlt."; return 0; }
      d="$d -DHAL_${m}_MODULE_ENABLED="
    done
    "$GCC" -std=gnu11 $WARN -Wno-unused-parameter -fsyntax-only -DSTM32G474xx -DUSE_HAL_DRIVER $d -isystem "$HAL_G4/Core/Inc" \
      -isystem "$T" -isystem "$C/Device/ST/STM32G4xx/Include" -isystem "$C/Include" "$f" && echo "$f: in Ordnung."
  }
  hal adc ADC TIM && hal imu I2C && hal can FDCAN && hal stop RTC IWDG || exit 1
fi
