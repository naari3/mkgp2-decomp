#ifndef GAME_TYPES_CLGAMECOINBASE_H
#define GAME_TYPES_CLGAMECOINBASE_H

/* The owning unit declares ShotVec (a Vec3 whose Zero() uses the unit's own
 * 0.0f constant) and clNormal3D before this header. */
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

extern "C" void Object_DtorWithGXSync(void *, int);

struct clCGameCoinBase {
    virtual ~clCGameCoinBase();
    static clCGameCoinBase *CheckType(clJobRunner *);
    virtual void Update()=0;
    virtual void Draw()=0;
    clNormal3D *model;
    clNormal3D *trailModel;
    int xC;
    int x10;
    CoinShot shots[6];
    int trailCount;
    clCGameCoinBase(const char *modelFile, const char *trailFile);
    clCGameCoinBase(const char *modelFile, const char *trailFile, int trails); /* clCGameKPCoin */
};

#endif /* GAME_TYPES_CLGAMECOINBASE_H */
