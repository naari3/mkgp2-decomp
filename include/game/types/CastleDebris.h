#ifndef GAME_TYPES_CASTLEDEBRIS_H
#define GAME_TYPES_CASTLEDEBRIS_H
#include "game/types/Vec.h"

struct clNormal3D;
struct clLavaSplash;
struct DebrisGroup;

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
    float Rand();  /* a random 0..1 (DebrisBurst.cpp) */
    /* Bursts the first intact group within radius + 10 of at (XZ); its
     * index, or -1 when none is near. */
    int TriggerNear(Vec *at, float radius);
    int CountBroken();
    unsigned char AllBroken();
};

#endif /* GAME_TYPES_CASTLEDEBRIS_H */
