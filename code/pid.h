#ifndef PID_H
#define PID_H
typedef struct { float kp, ki, kd, sum, alt, max; } regler_t;
float pid(regler_t *c, float soll, float ist);
#endif
