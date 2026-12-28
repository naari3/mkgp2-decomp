#ifndef GAME_SHADOWAREAMGR_H
#define GAME_SHADOWAREAMGR_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

unsigned char ShadowAreaMgr_QueryPoint(const class clShadowManager *mgr, float x, float y, float z);
int ShadowAreaMgr_Destroy(void);
/* teSingleton<clShadowManager>::ms_instance under its symbol name
 * (clShadowManager.cpp defines it through the singleton template). */
#include "game/types/teSingleton.h"
class clShadowManager;

}

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

int ShadowAreaMgr_GetOrCreate(void *archive);

}

#endif /* GAME_SHADOWAREAMGR_H */
