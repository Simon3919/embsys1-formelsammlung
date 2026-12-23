// Advertising Data nach einem AD-Typ durchsuchen
#include <stdint.h>
#include <stddef.h>
#include "ble.h"

//<<adfind
// Struktur mit diesem Typ suchen, *n = Anzahl Datenbytes
const uint8_t *ad_find(const uint8_t *p, int len,
                       uint8_t typ, uint8_t *n) {
  for (int i = 0; i + 1 < len && p[i] > 0; i += p[i] + 1)
    if (p[i+1] == typ && i + p[i] < len) {
      *n = p[i] - 1;                      // Type abziehen
      return &p[i+2];
    }
  return NULL;                            // nicht vorhanden
}
//>>adfind
