#ifndef GAME_TYPES_CASTLEDEBRIS_H
#define GAME_TYPES_CASTLEDEBRIS_H

struct clNormal3D;
struct clLavaSplash;
struct DebrisGroup;
#include "game/types/Vec3.h"

/* The castle fragments of the KP mini-game (KP_challenge_ashi.dat, joints
 * KP_castle_hahen_*): four groups that the shells knock loose, plus the lava
 * splash they make. DebrisBurst.cpp holds the class. */
struct CastleDebris {
    clNormal3D *model;
    DebrisGroup *groups;
    clLavaSplash *splash;
    int randIdx;

    CastleDebris();
    ~CastleDebris();
    void Draw();
    void Update();
    int TriggerNear(Vec3 *at, float radius);
    int CountActive();
    unsigned char AllActive();
};

#endif /* GAME_TYPES_CASTLEDEBRIS_H */
