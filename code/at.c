// AT-Befehle an das ESP32: senden, Antwort prüfen, Messwert mit MQTT publizieren
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "at.h"

//<<at
bool at_ok(const char *cmd, uint32_t ms) {
  return 1 == ATC_SendReceive(&esp, cmd, 100, NULL, ms, 2,
    "\r\nOK\r\n", "\r\nERROR\r\n");     // 1 = OK, 2 = ERROR
}
bool publizieren(float t) {    // kommt an als {"temp":21.5}
  char s[80];
  snprintf(s, sizeof s, "AT+MQTTPUB=0,\"haus/bad\","
    "\"{\\\"temp\\\":%.1f}\",1,0\r\n", t);     // QoS 1
  return at_ok(s, 1000);
}
//>>at
