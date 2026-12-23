#ifndef FSM_H
#define FSM_H
typedef enum { AUS, LAEUFT, STOER } state_t;
typedef enum { START, STOP, FEHLER, QUITT } event_t;
int bereit(void);
void ende(state_t s);
void beginn(state_t s);
void fsm(event_t e);
state_t zustand(void);
state_t folge(state_t z, event_t e);     // Tabelle
#endif
