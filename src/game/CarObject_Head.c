/* CarObject, 0x80049F3C..0x8004A0A4: the small functions that stand before
 * ItemUse_Gateway.c and auto_ONKARTHIT_block.c (the rest of the CarObject
 * file, see docs/open_work.md); to be joined with them. */
#include "game/types/CarObject.h"
#include "game/types/KartDriver.h"

extern CarObject *g_playerCarObject;
extern signed char g_coinSeAlternateInit;
extern int g_coinSeAlternate;
/* The two coin pickup sounds, played in turn. */
int g_coinAlternatingSe[2] = { 7, 8 };

extern void KartMovement_SetReverse(void *, int);
extern void SoundObj_PlaySE(void *, int);
extern int WrapInRange(int, int, int);
extern void DebugOverlay_KartPhysics(void *physics);

#pragma exceptions on

void CarObject_SetReverse(CarObject *self, int v) {
    KartMovement_SetReverse(self->movement, v);
}

void CoinEvent_PlayResultSE(CarObject *self, int result) {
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

void CoinEvent_PlayAlternatingSE(CarObject *self) {
    if (g_coinSeAlternateInit == 0) {
        g_coinSeAlternate = 0;
        g_coinSeAlternateInit = 1;
    }
    g_coinSeAlternate = WrapInRange(g_coinSeAlternate + 1, 0, 1);
    SoundObj_PlaySE(self->soundCtrl, g_coinAlternatingSe[g_coinSeAlternate]);
}

void CoinEvent_PlaySE_0x13(CarObject *self) {
    SoundObj_PlaySE(self->soundCtrl, 0x13);
}

void DebugOverlay_KartPhysicsForLocalPlayer(void) {
    if (g_playerCarObject != 0) {
        DebugOverlay_KartPhysics(g_playerCarObject->movement);
    }
}
