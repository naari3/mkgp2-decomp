#ifndef GAME_TYPES_CLENEMYFACE_H
#define GAME_TYPES_CLENEMYFACE_H

#include "game/Debug.h"
#include "sysdolphin/baselib/state.h"
#include "game/clGame.h"
#include "game/ResourceTable.h"

#include <memory>
#include <dolphin/gx.h>

#include "game/types/teSingleton.h"
class clDrawManager;

// Shared class definitions for the converted EnemyFace methods and face destructor.
// The remaining renderer units retain their existing private views.

#include "game/types/size_t.h"
#include "game/Scene3D.h"
extern "C++" {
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
#include "game/types/operator_new.h"
#include "sysdolphin/baselib/cobj.h"
struct clCamera;
#include "game/clNormal3D.h"
#include "game/KartItem.h"
#include "game/SpriteHandle.h"
#include "game/FaceEffect.h"
}

#endif
