#ifndef GAME_TYPES_CLGAMECOINBASE_H
#define GAME_TYPES_CLGAMECOINBASE_H

#include "game/types/ShotVec.h"
struct clNormal3D;

/* One coin shot and its 20-point trail. */
struct CoinShotTrail {
    int age; /* -1: free */
    ShotVec pos;
    bool Spawn(float turn, float height);
};
struct CoinShot {
    int active;
    int x4;      /* cleared with the shot (CGameCoin.hpp), never read */
    int timer;
    ShotVec pos;
    ShotVec vel;
    float rot;
    float alpha;
    CoinShotTrail trail[20];
};

struct Vec;
/* clCGameCoinBase::Spawn: slower, flatter, or higher with a trail. */
enum CoinShotKind { COINSHOT_SLOW, COINSHOT_FLAT, COINSHOT_HIGH };

struct clCGameCoinBase {
    virtual ~clCGameCoinBase();
    virtual void Update()=0;
    virtual void Draw()=0;
    clNormal3D *model;
    clNormal3D *trailModel;
    int rnd64; /* cursors into g_randTable64 and g_randTable48 */
    int rnd48;
    CoinShot shots[6];
    int trailCount;
    clCGameCoinBase(const char *modelFile, const char *trailFile, int trails = 5);
    int FindFreeShot();
};

#endif /* GAME_TYPES_CLGAMECOINBASE_H */
