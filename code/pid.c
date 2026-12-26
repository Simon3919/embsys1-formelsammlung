// PID-Regler mit festem Takt, D-Anteil auf dem Messwert, Begrenzung und Anti-Windup
#include <math.h>
#include "pid.h"

//<<pid
float pid(regler_t *c, float soll, float ist) { // alle Ts
  float e = soll - ist;          // ki = Ki*Ts, kd = Kd/Ts
  float s = c->sum + c->ki * e;  // zuerst summieren
  float u = c->kp*e + s - c->kd*(ist - c->alt);
  c->alt = ist;                  // D auf Messwert
  if (u >  c->max) u =  c->max;  // Ausgang begrenzen
  if (u < -c->max) u = -c->max;
  if (fabsf(u) < c->max || u*e < 0)  // Anti-Windup
    c->sum = s;                  // sonst bleibt die alte
  return u;
}
//>>pid
