#ifndef GAME_TYPES_CLDNBRESS_H
#define GAME_TYPES_CLDNBRESS_H

#include "game/types/pmf.h"
#include "game/types/Vec3f.h"
#include "game/types/Particle.h"
#include "game/types/clMapEffectParts.h"

struct HSD_JObj;
struct clNormal3D;
struct clMapAnimManager;

struct clDNBress;
PMF_TYPE(SpawnFn, clDNBress, void, ());
PMF_TYPE(UpdFn, clDNBress, void, (Particle *p));

/* The DN course dinosaur's breath (clDNBress.cpp). */
struct clDNBress : clMapEffectParts {
    clNormal3D *model;
    int type;
    unsigned char xc;
    clMapAnimManager *anim;
    clNormal3D *x14;
    clNormal3D *fx;
    HSD_JObj *joint;
    float x20;
    Vec3f pos;
    Vec3f dir;
    int randIdx;
    unsigned char sePlaying;
    int cooldown;
    int state;
    int x4c;
    int timer;
    float x54;
    Vec3f x58;
    unsigned char hidden;
    int x68;
    Particle parts[20];
    Particle smoke[4];
    Particle *freeSlot;
    SpawnFn spawn;
    UpdFn upd;

    clDNBress(HSD_JObj *);
    virtual ~clDNBress();
    virtual void Update();
    virtual void Draw();
    void Tick();
    void UpdFire1(Particle *p);
    void SpawnFire1();
    void UpdFire2(Particle *p);
    void SpawnFire2();
    void Breathe();
};

#endif /* GAME_TYPES_CLDNBRESS_H */
