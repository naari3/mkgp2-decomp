#ifndef GAME_CLPLANEHITMANAGER_H
#define GAME_CLPLANEHITMANAGER_H

#include "game/types/Vec.h"
#include "game/types/teSingleton.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct SpecialFaceSource;
struct clPlaneHitManager;
struct FaceSourceGroup;

extern "C" {

void clPlaneHitManager_Create(FaceSourceGroup *src, int extra);

}

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
class clPlaneHitManager;
}

#endif /* GAME_CLPLANEHITMANAGER_H */
