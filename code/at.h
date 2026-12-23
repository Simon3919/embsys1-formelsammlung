#ifndef AT_H
#define AT_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
typedef struct ATC ATC_HandleTypeDef;
extern ATC_HandleTypeDef esp;
// aus der ATC-Bibliothek: Nummer der gefundenen Antwort, 0 = Timeout, negativ = Sendefehler
int ATC_SendReceive(ATC_HandleTypeDef *h, const char *cmd, uint32_t tx_ms, char **antwort,
                    uint32_t rx_ms, uint8_t anzahl, ...);
bool at_ok(const char *cmd, uint32_t ms);
bool publizieren(float t);
#endif
