// Prüft die Codebeispiele der Formelsammlung auf dem PC (ohne Mikrocontroller)
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include "../ringbuffer.h"
#include "../lut.h"
#include "../crc.h"
#include "../fsm.h"
#include "../filter.h"
#include "../taster.h"
float drehzahl(uint16_t cnt);
#include "../pid.h"
#include "../ble.h"
#include "../at.h"
#include "../modbus.h"

static int fehler = 0;
#define PRUEFE(b) do { if (!(b)) { printf("FEHLER Zeile %d: %s\n", __LINE__, #b); fehler++; } } while (0)
#define NAHE(a, b, tol) PRUEFE(fabs((double)(a) - (double)(b)) <= (tol))

static uint32_t zeit = 0; static int pegel = 0;
int HAL_GPIO_ReadPin(int port, uint16_t pin) { (void)port; (void)pin; return pegel; }
uint32_t HAL_GetTick(void) { return zeit; }

int bereit(void) { return 1; }
static int anz_entry = 0, anz_exit = 0;
void ende(state_t s) { (void)s; anz_exit++; }
void beginn(state_t s) { (void)s; anz_entry++; }

struct ATC { int x; }; ATC_HandleTypeDef esp;             // Ersatz für die ATC-Bibliothek
static char at_gesendet[128]; static int at_antwort = 1;
int ATC_SendReceive(ATC_HandleTypeDef *h, const char *cmd, uint32_t tx_ms, char **antwort, uint32_t rx_ms, uint8_t anzahl, ...) {
  (void)h; (void)tx_ms; (void)antwort; (void)rx_ms; PRUEFE(anzahl == 2); PRUEFE(strlen(cmd) < 80);
  snprintf(at_gesendet, sizeof at_gesendet, "%s", cmd); return at_antwort; }

int main(void) {
  // Ringbuffer: 15 Werte passen, Reihenfolge bleibt, auch über das Ende hinaus
  uint8_t c;
  PRUEFE(!get(&c));
  for (int runde = 0; runde < 5; runde++) {
    for (int i = 0; i < 15; i++) PRUEFE(put((uint8_t)(10*runde + i)));
    PRUEFE(!put(99));
    for (int i = 0; i < 15; i++) { PRUEFE(get(&c)); PRUEFE(c == 10*runde + i); }
    PRUEFE(!get(&c));
  }
  // LUT: Stützstellen, Zwischenwerte, ausserhalb
  PRUEFE(lut(0) == -400); PRUEFE(lut(1000) == 520); PRUEFE(lut(1500) == 1065); PRUEFE(lut(4095) == 8000); PRUEFE(lut(5000) == 8000);
  // CRC: Prüfwert von CRC-16/MODBUS und ein Rahmen (Low-Byte zuerst: 84 0A)
  PRUEFE(crc16((const uint8_t *)"123456789", 9) == 0x4B37);
  const uint8_t r[] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x01};
  PRUEFE(crc16(r, 6) == 0x0A84);
  const uint8_t r2[] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x01, 0x84, 0x0A};
  PRUEFE(crc16(r2, 8) == 0);
  // Beispielrahmen der Formelsammlung: Rest über alles ist 0
  const uint8_t m1[] = {5,3,0,0x0A,0,2,0xE5,0x8D}, m2[] = {5,3,4,1,0x2C,0,0x64,0x7E,0x2D}, m3[] = {5,0x83,2,0x81,0x30};
  PRUEFE(crc16(m1, sizeof m1) == 0); PRUEFE(crc16(m2, sizeof m2) == 0); PRUEFE(crc16(m3, sizeof m3) == 0);
  uint16_t reg[2] = {0};
  PRUEFE(mb_lesen(m2, sizeof m2, 5, reg) == 0 && reg[0] == 300 && reg[1] == 100); PRUEFE(mb_lesen(m3, sizeof m3, 5, reg) == 2);
  PRUEFE(mb_lesen(m2, sizeof m2, 6, reg) == -1); PRUEFE(mb_lesen(m2, sizeof m2 - 1, 5, reg) == -1); PRUEFE(mb_lesen(m1, sizeof m1, 5, reg) == -1);
  // Advertising Data: Beispiel der Formelsammlung, fehlender Typ, abgeschnittenes Paket, Nullen am Ende
  const uint8_t ad[31] = {2,1,6, 5,9,'S','O','L','7', 3,3,0x0F,0x18};  uint8_t n = 99;
  const uint8_t *q = ad_find(ad, 13, 0x09, &n);
  PRUEFE(q && n == 4 && !memcmp(q, "SOL7", 4));
  q = ad_find(ad, 31, 0x03, &n); PRUEFE(q && n == 2 && (q[0] | q[1] << 8) == 0x180F);
  PRUEFE(ad_find(ad, 31, 0xFF, &n) == NULL); PRUEFE(ad_find(ad, 12, 0x03, &n) == NULL); PRUEFE(ad_find(ad, 0, 0x01, &n) == NULL);
  const uint8_t kaputt[] = {255,1,6}; PRUEFE(ad_find(kaputt, 3, 0x01, &n) == NULL);
  // AT-Befehl: Zeichenfolge auf der Leitung, Auswertung der Antwort
  at_antwort = 1; PRUEFE(publizieren(21.5f));
  PRUEFE(!strcmp(at_gesendet, "AT+MQTTPUB=0,\"haus/bad\",\"{\\\"temp\\\":21.5}\",1,0\r\n"));
  at_antwort = 2; PRUEFE(!publizieren(0)); at_antwort = 0; PRUEFE(!publizieren(0)); at_antwort = -1; PRUEFE(!publizieren(-40.0f));
  // Zustandsautomat
  fsm(STOP); PRUEFE(zustand() == AUS); fsm(START); PRUEFE(zustand() == LAEUFT); fsm(FEHLER); PRUEFE(zustand() == STOER);
  fsm(START); PRUEFE(zustand() == STOER); fsm(QUITT); PRUEFE(zustand() == AUS); PRUEFE(anz_entry == 3 && anz_exit == 3);
  for (int z = 0; z < 3; z++) for (int e = 0; e < 4; e++) {        // Tabelle und switch müssen dasselbe tun
    fsm(FEHLER); fsm(QUITT); fsm(STOP); if (z > 0) fsm(START); if (z > 1) fsm(FEHLER);
    PRUEFE(zustand() == (state_t)z); fsm((event_t)e); PRUEFE(zustand() == folge((state_t)z, (event_t)e)); }
  // Mittelwert und Varianz über 8 Werte, mit direkter Rechnung verglichen
  float w[40]; for (int i = 0; i < 40; i++) w[i] = (float)((i*37) % 23);
  for (int i = 0; i < 40; i++) { neu(w[i]); if (i < 7) continue;
    double m = 0, v = 0; for (int k = 0; k < 8; k++) m += w[i-k]/8.0; for (int k = 0; k < 8; k++) v += (w[i-k]-m)*(w[i-k]-m)/8.0;
    NAHE(mittel, m, 1e-3); NAHE(var, v, 1e-2); }
  // Taster: prellt 20 ms, dann 200 ms gedrückt, dann Loslassen mit Prellen: genau ein Druck
  int druck = 0;
  for (zeit = 1000; zeit < 1600; zeit++) { uint32_t t = zeit - 1000;
    pegel = (t < 100) ? 0 : (t < 120) ? (int)(t/3 % 2) : (t < 320) ? 1 : (t < 335) ? (int)(t/2 % 2) : 0;
    if (gedrueckt()) { druck++; PRUEFE(t >= 150 && t <= 172); } }
  PRUEFE(druck == 1);
  // Drehzahl mit Überlauf: 200 Schritte in 10 ms bei 2000 Schritten pro Umdrehung = 600 U/min
  drehzahl(65500); NAHE(drehzahl(164), 600, 0.01); NAHE(drehzahl(65500), -600, 0.01);
  // PID an einer Strecke 1. Ordnung: keine bleibende Abweichung, Begrenzung hält, kein Windup
  const float T = 0.01f;
  regler_t r1 = {.kp = 2, .ki = 4*T, .kd = 0.01f/T, .max = 10};
  float y = 0, umax = 0, ymax = 0;
  for (int i = 0; i < 3000; i++) { float u = pid(&r1, 5, y); if (fabsf(u) > umax) umax = fabsf(u); y += T*(u - y)/0.5f; if (y > ymax) ymax = y; }
  NAHE(y, 5, 0.01); PRUEFE(umax <= 10); PRUEFE(ymax < 5.5f);
  // Windup: Sollwert 20 s lang unerreichbar, danach muss der Ausgang rasch zurückkommen
  regler_t r3 = {.kp = 2, .ki = 4*T, .max = 10};  y = 0;
  for (int i = 0; i < 2000; i++) y += T*(pid(&r3, 50, y) - y)/0.5f;
  NAHE(y, 10, 0.01); int k = 0; while (fabsf(y - 5) > 0.25f && k < 2000) { y += T*(pid(&r3, 5, y) - y)/0.5f; k++; }
  PRUEFE(k < 200);
  // Zuerst summieren: ohne Begrenzung gleiche Ausgänge wie die Geschwindigkeitsform der Formelsammlung
  regler_t r4 = {.kp = 2, .ki = 0.5f, .max = 100};  const float ist[] = {4, 5, 7, 9};  float ua = 0, ea = 0;
  for (int i = 0; i < 4; i++) { float e = 8 - ist[i]; ua += 2*(e - ea) + 0.5f*e; ea = e; NAHE(pid(&r4, 8, ist[i]), ua, 1e-5); }
  // Anti-Windup: Solange der Ausgang am Anschlag ist, bleibt die Summe stehen
  regler_t r5 = {.kp = 1, .ki = 0.5f, .max = 5};  const float soll_u[] = {5, 5, 1.5f}, soll_s[] = {0, 0, 0.5f}, ist2[] = {0, 4, 7};
  for (int i = 0; i < 3; i++) { NAHE(pid(&r5, 8, ist2[i]), soll_u[i], 1e-6); NAHE(r5.sum, soll_s[i], 1e-6); }
  printf(fehler ? "%d Fehler\n" : "Alle Tests in Ordnung.\n", fehler);
  return fehler != 0;
}
