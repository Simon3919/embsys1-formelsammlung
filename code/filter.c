// Mittelwert und Varianz über ein gleitendes Fenster, Aufwand unabhängig von der Fensterlänge
#include "filter.h"

float mittel, var;

//<<statistik
void neu(float x) {              // Fenster: N = 2^k Werte
  static float b[N], S, Q;       // Puffer, Summe, Quadrate
  static uint8_t i;
  S += x - b[i];                 // neuer dazu, ältester weg
  Q += x*x - b[i]*b[i];
  b[i] = x;  i = (i + 1) & (N - 1);
  mittel = S / N;  var = Q / N - mittel*mittel;
}
//>>statistik
