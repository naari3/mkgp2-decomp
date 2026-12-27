#ifndef LAKITU_START_PRIVATE_H
#define LAKITU_START_PRIVATE_H
#include "game/types/size_t.h"
#include "game/mapobject/mapobject.h"
extern "C++" {
void *operator new(size_t);
void operator delete(void *);
}
#include "game/types/LakituStart.h"
extern "C" {
#include "game/types/mtx_fns.h"
#include "game/clGame.h"
#include "game/Terrain.h"
void SetRaceStartFlag(unsigned char v);
extern unsigned char g_lakituDropStarted;
extern int g_countdownPhase;
}
#endif
