#ifndef GAME_TYPES_CLENEMYFACE_H
#define GAME_TYPES_CLENEMYFACE_H
#include <memory>
#include <dolphin/gx.h>

#include "game/singleton/DrawManager.h"

// Shared class definitions for the converted EnemyFace methods and face destructor.
// The remaining renderer units retain their existing private views.

#include "game/types/size_t.h"
#include "game/Scene3D.h"
extern "C++" {
void *operator new(size_t size);
void operator delete(void *p) throw();
}

#include "game/types/MtxTypes.h"

#include "game/texPalette.h"
#include "game/types/WGPipe.h"
#define GXFIFO (*(volatile WGPipe *)0xCC008000)

#include "game/types/Vec3c.h"

#include "game/types/Vec.h"


#include "game/types/KartDriver.h"
#include "game/ItemEffectBusPrivate.h"


#include "game/types/TireSprite.h"

#include "game/EnemyFaceClasses.h"

extern "C" {
extern GXTexObj *g_tireSpriteTextures[2];
extern TEXPalette *g_tireSpritePalettes[2];
extern GXTlutObj *g_tireSpriteTluts[2];

extern FaceRequest g_enemyFaceRequests[4];
extern int g_gameMode;
extern KartDriver *g_playerRenderObj;
void DebugPrintf(const char *fmt, ...);
const char *ResourceTable_GetFilePathPtr(int id);
#include "game/MemoryManager_Alloc.h"
void HSD_StateInvalidate(int state);
#include "sysdolphin/baselib/cobj.h"
struct clCamera;
clCamera *GetCourseScene3D(void);
#include "game/clNormal3D.h"
unsigned char IsRaceStarted(void);
#include "game/KartItem.h"
#include "game/SpriteHandle.h"
int GetDisplayBufferIndex(void);
#include "game/FaceEffect.h"
}


#endif
