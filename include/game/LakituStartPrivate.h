#ifndef LAKITU_START_PRIVATE_H
#define LAKITU_START_PRIVATE_H
#include "game/types/size_t.h"
#include "game/mapobject/mapobject.h"
void *operator new(size_t);
void operator delete(void *);
#include "game/types/LakituStart.h"
extern "C" {
void PSMTXIdentity(Mtx);
void GetStartPosition(int, float *, int, float *);
void Terrain_GetGroundHeight(Vec3f *, float *, int, int);
void SetRaceStartFlag(int);
extern unsigned char g_lakituDropStarted;
extern int g_countdownPhase;
extern float LakituStart_Init_data_806CEDD0, LakituStart_data_806CEDC0, LakituStart_data_806CEDC8, LakituStart_data_806CEDC4;
extern const float lbl_806D2510, lbl_806D2538;
}
#endif
