#ifndef GAME_TYPES_CLDNBRESS_H
#define GAME_TYPES_CLDNBRESS_H

#include "game/types/pmf.h"
#include "game/types/Vec3f.h"
#include "game/types/BressParticle.h"
#include "game/types/clMapEffectParts.h"

struct HSD_JObj;
struct clNormal3D;
struct clMapAnimManager;

struct clDNBress;
PMF_TYPE(SpawnFn, clDNBress, void, ());
PMF_TYPE(UpdFn, clDNBress, void, (BressParticle *p));

/* The DN course dinosaur's breath (clDNBress.cpp). */
struct clDNBress : clMapEffectParts {
    /* state: the fire breath's cycle (frames per type in
     * g_dnBressPhaseFrames) */
    enum State {
        STATE_WAIT_KART = 0,   /* until the race leader (else the player) comes near */
        STATE_WINDUP = 1,
        STATE_BREATHE = 2,     /* Breathe */
        STATE_RECOVER = 3,
        STATE_REST = 4,
        STATE_OFF = 5
    };
    clNormal3D *model;
    int type;
    unsigned char unusedC;  /* the unused* members are written, never read */
    clMapAnimManager *anim;
    clNormal3D *unusedModel14; /* deleted by the destructor, never created */
    clNormal3D *fx;
    HSD_JObj *joint;
    float unused20;
    Vec3f pos;
    Vec3f dir;
    int randIdx;
    unsigned char sePlaying;
    int cooldown;
    int state;
    int phase;              /* the g_dnBressPhaseFrames row of the current step (0 windup, 1 breath, 2 recover); written, never read */
    int timer;
    float unused54;
    Vec3f unused58;
    unsigned char hidden;
    int breathFrame;        /* frames into the current breath loop; reseeks the animation at g_dnBressPhaseFrames[1] */
    BressParticle breath[20];   /* the breath puffs (spawn / upd) */
    BressParticle smoke[4];
    BressParticle *freeSlot;
    SpawnFn spawn;
    UpdFn upd;

    clDNBress(HSD_JObj *);
    virtual ~clDNBress();
    virtual void Update();
    virtual void Draw();
    void Tick();
    void UpdFire1(BressParticle *p);
    void SpawnFire1();
    void UpdFire2(BressParticle *p);
    void SpawnFire2();
    void Breathe();
};

#endif /* GAME_TYPES_CLDNBRESS_H */
