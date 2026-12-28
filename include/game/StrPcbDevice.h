#ifndef GAME_STRPCBDEVICE_H
#define GAME_STRPCBDEVICE_H

/* The functions of StrPcbDevice.cpp (the steering-wheel board), as they are
 * defined there. */

struct StrPcb;

extern "C" {

int Clamp_Int(int, int, int);
float Saturate_Double(float v, float lo, float hi);

struct StrPcb *StrPcb_GetInstance(void);
void StrPcb_Shutdown(void);
void StrPcb_EnsureInstance(void);

}

#include "game/types/StrPcb.h"

#endif /* GAME_STRPCBDEVICE_H */
