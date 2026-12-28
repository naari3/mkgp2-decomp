#ifndef GAME_TYPES_CLGAMECOINBASE_H
#define GAME_TYPES_CLGAMECOINBASE_H

/* The owning unit includes types/ShotVec.h (and defines ShotVec::Zero) and
 * declares clNormal3D before this header. */
struct clJobRunner;

/* One coin shot and its 20-point trail. */
struct CoinShotTrail { int age; ShotVec pos; };
struct CoinShot {
    int active;
    int x4;
    int timer;
    ShotVec pos;
    ShotVec vel;
    float rot;
    float alpha;
    CoinShotTrail trail[20];
};


struct Vec;
struct clCGameCoinBase {
    virtual ~clCGameCoinBase();
    virtual void Update()=0;
    virtual void Draw()=0;
    clNormal3D *model;
    clNormal3D *trailModel;
    int xC;   /* xC, x10: nothing in the game reads or writes them */
    int x10;
    CoinShot shots[6];
    int trailCount;
    clCGameCoinBase(const char *modelFile, const char *trailFile);
    clCGameCoinBase(const char *modelFile, const char *trailFile, int trails); /* clCGameKPCoin */
    int FindFreeShot();
    void FireShot(Vec *pos, Vec *dir);
    void Spawn(int kind, const Vec &pos, float angle);
    void Launch(Vec *pos, float kx, float kz, float spread);
};

#endif /* GAME_TYPES_CLGAMECOINBASE_H */
