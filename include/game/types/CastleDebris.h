#ifndef GAME_TYPES_CASTLEDEBRIS_H
#define GAME_TYPES_CASTLEDEBRIS_H

struct clNormal3D;
struct clLavaSplash;
struct DebrisGroup;

/* The castle fragments of the KP mini-game (KP_challenge_ashi.dat, joints
 * KP_castle_hahen_*): four groups that the shells knock loose, plus the lava
 * splash they make. DebrisBurst.cpp holds the class and its C helpers. */
struct CastleDebris {
    clNormal3D *model;
    DebrisGroup *groups;
    clLavaSplash *splash;
    int randIdx;

    CastleDebris();
    ~CastleDebris();
};

#endif /* GAME_TYPES_CASTLEDEBRIS_H */
