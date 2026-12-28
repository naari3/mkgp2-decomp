#ifndef GAME_STRPCBDEVICE_H
#define GAME_STRPCBDEVICE_H

#include "game/types/StrPcb.h"

/* The functions of StrPcbDevice.cpp (the steering-wheel board), as they are
 * defined there. */

struct StrPcb;

extern "C" {

StrPcb *StrPcb_GetInstance();
void StrPcb_Shutdown();
void StrPcb_EnsureInstance();

}

#endif /* GAME_STRPCBDEVICE_H */
