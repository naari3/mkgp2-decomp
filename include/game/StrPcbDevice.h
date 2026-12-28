#ifndef GAME_STRPCBDEVICE_H
#define GAME_STRPCBDEVICE_H

/* The functions of StrPcbDevice.cpp (the steering-wheel board), as they are
 * defined there. */

struct StrPcb;

#ifdef __cplusplus
extern "C" {
#endif

int Clamp_Int(int, int, int);
float Saturate_Double(float v, float lo, float hi);

struct StrPcb *StrPcb_GetInstance(void);
void StrPcb_Shutdown(void);
void StrPcb_EnsureInstance(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "game/types/StrPcb.h"
extern "C" {
#endif
/* Methods of StrPcb (C++ calls the members), by the C names their symbols
 * keep: the C units call these. */
#ifdef __cplusplus
}
#endif

#endif /* GAME_STRPCBDEVICE_H */
