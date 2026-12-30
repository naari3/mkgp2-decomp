#ifndef GAME_TYPES_CLDNSTARTDINO_H
#define GAME_TYPES_CLDNSTARTDINO_H

#include "game/types/Vec.h"
#include "game/types/FirePuff.h"
#include "game/types/clMapEffectParts.h"

struct HSD_JObj;
struct clNormal3D;
struct clMapAnimManager;
struct Hinoko;

/* Waluigi Stadium's start gate dinosaur and its fire (clDNStartDino.cpp). */
struct clDNStartDino : clMapEffectParts {
    clNormal3D *gate;
    clMapAnimManager *anim;
    clNormal3D *unused;
    clNormal3D *fire;
    HSD_JObj *fireL;
    HSD_JObj *fireR;
    float unused1C;
    Vec firePos[2];
    Vec fireDir[2];
    int rnd;
    unsigned char fireOn;
    int cooldown;
    unsigned char hideGate;
    unsigned char hideFire;
    int timer;
    FirePuff puffs[20];
    FirePuff *freePuffs[2];
    Hinoko *hinoko;
    int jointSet;
    unsigned char challenge;

    clDNStartDino(HSD_JObj *at);
    virtual ~clDNStartDino();
    virtual void Update();
    virtual void Draw();
    void SpawnFire();
    void MovePuff(FirePuff *p);
    void UpdateVisible();
    void Animate();
};

#endif /* GAME_TYPES_CLDNSTARTDINO_H */
