#include "game/types/CarObject.h"
#include "game/types/KartDriver.h"
extern "C" {
extern void SoundObj_PlaySE(void*, int);
extern int WrapInRange(int, int, int);
extern signed char CoinEvent_PlayAlternatingSE_bss_806D1094;
extern int CoinEvent_PlayAlternatingSE_bss_806D1090;
extern int CoinEvent_PlayAlternatingSE_data_806CEDF8[2];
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
    if (CoinEvent_PlayAlternatingSE_bss_806D1094 == 0) {
        CoinEvent_PlayAlternatingSE_bss_806D1090 = 0;
        CoinEvent_PlayAlternatingSE_bss_806D1094 = 1;
    }
    CoinEvent_PlayAlternatingSE_bss_806D1090 = WrapInRange(CoinEvent_PlayAlternatingSE_bss_806D1090 + 1, 0, 1);
    SoundObj_PlaySE(self->soundCtrl, CoinEvent_PlayAlternatingSE_data_806CEDF8[CoinEvent_PlayAlternatingSE_bss_806D1090]);
}
}
