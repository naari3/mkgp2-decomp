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

struct AIPosition {
    float x, y, z;
    AIPosition() {}
    ~AIPosition() {}
};
/* KartAudioChannel_Init / AudioChannel_DtorWithSeStop. */
struct AIAudio {
    char opaque[0x38];
    AIAudio(int chara, unsigned char, unsigned char, int, float *);
    ~AIAudio();
};
/* CollisionObject (0x58 bytes). */
struct AIExtra {
    char opaque[0x58];
    AIExtra(int, int);
    ~AIExtra();
};
struct AIRun {
    virtual ~AIRun();
};
/* EnemyRunType2_Init. */
struct AIRun2 : AIRun {
    char opaque[0x194];
    AIRun2(KartDriver *, TornadoEffect *, int, int, int);
};
/* EnemyRunType1_Init. */
struct AIRun1 : AIRun {
    char opaque[0x194];
    AIRun1(KartDriver *, TornadoEffect *, int, int, int);
};
/* SteeringMgr_Init / SteerMgr_dtor. */
struct AISteering {
    char opaque[0x118];
    AISteering(KartDriver *, TornadoEffect *);
    ~AISteering();
};
/* DriveBehavior_ctor / DriveBehavior_dtor. */
struct AIAux {
    char opaque[0x8c];
    AIAux(KartDriver *, TornadoEffect *);
    ~AIAux();
};

#endif
