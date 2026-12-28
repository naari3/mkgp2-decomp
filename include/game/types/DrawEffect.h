#ifndef GAME_TYPES_DRAWEFFECT_H
#define GAME_TYPES_DRAWEFFECT_H

#include "game/types/Vec.h"
#include "game/types/VfxSlot.h"
#include "game/types/DrawEffectParams.h"

struct KartDriver;
struct AnimState;
struct ItemObject;
struct DebrisResponder;
struct BurstParticle;

/* An effect: one entry of the DrawEffect pool (0x200 entries of 0x1CC
 * bytes at g_drawEffectSlots, DrawEffectPool.h). The callback runs once a
 * frame with the entry. The header up to the slot matches ItemObject. */
typedef struct DrawEffect DrawEffect;
/* The per-frame update an entry runs (DrawEffect_SpawnDirect). */
typedef void (*DrawEffectCallback)(DrawEffect *);
/* The 0x100 bytes each callback uses its own way: what the effect follows, the
 * effects it spawned, positions, parameters, timers. Most callbacks take
 * `DrawEffectWork *work = &self->work;` once and go through it. The members
 * from 0x54 on mean what each callback makes of them; the names are the
 * common use. */
typedef struct DrawEffectWork {
    /* 0x00 */ union {
        unsigned char *target;  /* object the effect follows */
        struct ItemObject *item;  /* item the effect follows (hit and homing effects) */
        struct DebrisResponder *responder;  /* item-box debris (DebrisArray_Update) */
        struct BurstParticle *particles;  /* ParticleBurst_Update's 36 particles */
        struct AnimState *animations[2];
    };
    /* 0x08 */ unsigned char pad_08[0x8];
    /* 0x10 */ union {
        unsigned char *child;   /* first effect this one spawned */
        DrawEffect *children[16];  /* effects this one spawned */
    };
    /* 0x50 */ struct KartDriver *driver;  /* kart the effect belongs to */
    /* 0x54 */ Vec offset;   /* from the kart or the origin; also a velocity */
    /* 0x60 */ Vec origin;
    /* 0x6C */ Vec kartPos;
    /* 0x78 */ unsigned char pad_78[0xC];
    /* 0x84 */ union {
        float param[6];  /* per effect; the named views are below */
#include "game/types/DrawEffectParamViews.inc"
    };
    /* 0x9C */ unsigned char pad_9C[0x8];
    /* 0xA4 */ int handle[2];  /* sprite handles, or texture ids (-1 = none) */
    /* 0xAC */ unsigned char pad_AC[0x8];
    /* 0xB4 */ unsigned int timers[4];
    /* 0xC4 */ signed char flags[4];  /* per effect: phase, character, mode */
    /* 0xC8 */ unsigned char pad_C8[0x38];
} DrawEffectWork;

/* The work area of the rotating six-blade ring that follows the magnet
 * item: its two blade effects, the phases and the item's matrix. */
typedef struct TripleBladeRingWork {
    /* 0x00 */ DrawEffect *slotA;  /* blade model 0x90 */
    /* 0x04 */ DrawEffect *slotB;  /* blade model 0x91 */
    /* 0x08 */ float masterPhase;  /* counts 0..90 by one a frame */
    /* 0x0C */ float phaseSin;     /* sin-shaped phase */
    /* 0x10 */ float phases[3];    /* per-arm blade phases */
    /* 0x1C */ float mtx[16];      /* the item's matrix (4x4) */
} TripleBladeRingWork;

struct DrawEffect {
    /* 0x000 */ signed char active;
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ DrawEffectCallback callback;
    /* 0x008 */ int type;        /* index into the spawn table, g_drawEffectTypeCallbacks */
    /* 0x00C */ unsigned char pad_00C[0x4];
    /* 0x010 */ int variant;     /* which joint / colour / part */
    /* 0x014 */ VfxSlot slot;
    /* 0x08C */ Vec pos;
    /* 0x098 */ Vec rot;
    /* 0x0A4 */ Vec vel;
    /* 0x0B0 */ float scale;
    /* 0x0B4 */ signed char state;
    /* 0x0B5 */ signed char step;
    /* 0x0B6 */ unsigned char pad_0B6[0x2];
    /* 0x0B8 */ Vec cullCenter;  /* bounding sphere tested each frame */
    /* 0x0C4 */ float cullRadius;
    /* 0x0C8 */ signed char inView;  /* result of the test */
    /* 0x0C9 */ signed char finished;  /* set by the owner to end the effect */
    /* 0x0CA */ unsigned char pad_0CA[0x2];
    /* 0x0CC */ union {
        DrawEffectWork work;
        TripleBladeRingWork ring;  /* TripleBladeRing_* (DrawEffectSpriteFx.cpp) */
    };

    void ReleaseCallbackResources();
    DrawEffect *SetTarget(int value);
    void SetAverageTireStrength(float left, float right);
    void SetTerrainTypes(signed char left, signed char right);
    void SetDrawSpecialEffect(unsigned char value);
    void SetWarpTransit(unsigned char value);
    void SetPendingTireStrength(float value);
    void SetVariant(unsigned char variant);
    void Free();
};

/* The first two values of DrawEffect::state (and step): the first case of an
 * effect's `switch (state)` binds its resources and advances (falling
 * through); the second only waits for the per-frame code after it. */
enum DrawEffectStatePhase {
    DRAWEFFECT_STATE_SETUP = 0,
    DRAWEFFECT_STATE_RUN = 1
};

#endif /* GAME_TYPES_DRAWEFFECT_H */
