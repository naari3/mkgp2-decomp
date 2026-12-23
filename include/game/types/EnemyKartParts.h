#ifndef GAME_TYPES_ENEMYKARTPARTS_H
#define GAME_TYPES_ENEMYKARTPARTS_H

/*
 * The parts a computer kart (clEnemyThink) owns besides its KartDriver and
 * TornadoEffect, as the AI units see them: the constructors and
 * destructors are mapped to the real functions in
 * tools/extab_user_renames.json. C++ only.
 */

#include "game/types/KartDriver.h"
#include "game/types/TornadoEffect.h"
#include "game/types/KartAudioChannel.h"
#include "game/types/CollisionObject.h"
#include "game/types/SteerMgr.h"
#include "game/types/clEnemyRunInterface.h"

struct AIPosition {
    float x, y, z;
    AIPosition() {}
    ~AIPosition() {}
};
/* DriveBehavior_ctor / DriveBehavior_dtor. */
struct AIAux {
    char opaque[0x8c];
    AIAux(KartDriver *, TornadoEffect *);
    ~AIAux();
};

#endif
