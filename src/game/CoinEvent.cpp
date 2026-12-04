/* ---- CoinEvent.cpp ---- */
#include "game/types/CarObject.h"
#include "game/types/KartDriver.h"
extern "C" {
extern void SoundObj_PlaySE(void*, int);
extern int WrapInRange(int, int, int);
extern signed char g_coinSeAlternateInit;
extern int g_coinSeAlternate;
extern int g_coinAlternatingSe[2];
void CoinEvent_PlayResultSE(CarObject* self, int result) {
    int se;
    if (self->driver->chara == 12) {
        if (result == 0) se = 0x13; else se = 4;
    } else {
        if (result == 0) se = 0x13; else se = 0xf;
    }
    SoundObj_PlaySE(self->soundCtrl, se);
    self->resultSePlayed = 1;
    self->coinSePending = 0;
}
void CoinEvent_PlayAlternatingSE(CarObject* self) {
    if (g_coinSeAlternateInit == 0) {
        g_coinSeAlternate = 0;
        g_coinSeAlternateInit = 1;
    }
    g_coinSeAlternate = WrapInRange(g_coinSeAlternate + 1, 0, 1);
    SoundObj_PlaySE(self->soundCtrl, g_coinAlternatingSe[g_coinSeAlternate]);
}

void CoinEvent_PlaySE_0x13(CarObject* self) {
    SoundObj_PlaySE(self->soundCtrl, 0x13);
}
}
