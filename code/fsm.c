// Zustandsautomat mit switch und derselbe als Tabelle: pro Ereignis höchstens ein Übergang
#include <stdint.h>
#include "fsm.h"

static state_t s = AUS;
state_t zustand(void) { return s; }

//<<switch
void fsm(event_t e) {            // 1x pro Ereignis
  state_t n = s;
  switch (s) {
  case AUS:    if (e == START && bereit()) n = LAEUFT;
               break;
  case LAEUFT: if (e == STOP)   n = AUS;
               if (e == FEHLER) n = STOER;
               break;
  case STOER:  if (e == QUITT)  n = AUS;
               break;
  }
  if (n != s) { ende(s); s = n; beginn(s); } // exit, entry
}
//>>switch

//<<tabelle
static const state_t next[3][4] = {
  //           START   STOP   FEHLER QUITT
  [AUS]    = { LAEUFT, AUS,   AUS,   AUS    },
  [LAEUFT] = { LAEUFT, AUS,   STOER, LAEUFT },
  [STOER]  = { STOER,  STOER, STOER, AUS    } };
//>>tabelle
state_t folge(state_t z, event_t e) { return next[z][e]; }
