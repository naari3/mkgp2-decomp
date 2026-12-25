#ifndef GAME_TYPES_DRAWEFFECT_H
#define GAME_TYPES_DRAWEFFECT_H

#include "game/types/Vec.h"
#include "game/types/VfxSlot.h"

struct KartDriver;
struct AnimState;
struct ItemObject;
struct DebrisResponder;

/* An effect: one entry of the DrawEffect pool (0x200 entries of 0x1CC
 * bytes at g_drawEffectSlots, DrawEffectPool.h). The callback runs once a
 * frame with the entry. The header up to the slot matches ItemObject. The
 * members from 0x120 on mean what each callback makes of them; the names
 * are the common use. */
typedef struct DrawEffect DrawEffect;
/* The per-frame update an entry runs (DrawEffect_SpawnDirect). */
typedef void (*DrawEffectCallback)(DrawEffect *);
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
        unsigned char *target;  /* object the effect follows */
        struct ItemObject *item;  /* item the effect follows (hit and homing effects) */
        struct DebrisResponder *responder;  /* item-box debris (DebrisArray_Update) */
        struct AnimState *animations[2];
    };
    /* 0x0D4 */ unsigned char pad_0D4[0x8];
    /* 0x0DC */ union {
        unsigned char *child;   /* first effect this one spawned */
        DrawEffect *children[16];  /* effects this one spawned */
    };
    /* 0x11C */ struct KartDriver *driver;  /* kart the effect belongs to */
    /* 0x120 */ Vec offset;   /* from the kart or the origin; also a velocity */
    /* 0x12C */ Vec origin;
    /* 0x138 */ Vec kartPos;
    /* 0x144 */ unsigned char pad_144[0xC];
    /* 0x150 */ union {
        float param[6];  /* per effect: grow, base scale, spin, phase... */
        struct {
            float time;       /* frames x 2/3 since the spawn */
            float keyOffset;  /* added to the key times (footBase) */
        } foot;  /* KartFootEffect */
        struct {
            float base;  /* scale = base * grow */
            float grow;
        } scaled;  /* spark descend, flat burst, spark tiers, dust ring */
        struct {
            float base;        /* scale = base * grow */
            float grow;
            float fadeFrames;  /* frames the alpha takes to fade out */
        } scaledFade;  /* timed smoke ring */
        struct {
            float t;     /* 0 to 1 over the flash; alpha is 1 - t */
            float size;  /* scale = 2 * t * size */
        } flash;  /* hit flash */
        struct {
            float x, y;  /* added to rot.x / rot.y each frame */
        } spin;  /* rotating sparkle */
        struct {
            float step;  /* added to rot.z each frame */
        } roll;  /* spin burst */
        struct {
            float yaw;  /* turned a step each frame */
        } turn;  /* resource 0x25 (Effect_BuildYawPitchScaleMtx_48) */
        struct {
            float t;  /* grows a step each frame; the scale follows it */
        } ramp;  /* kart trail resource 0x3A */
        struct {
            float base;       /* scale = base * grow */
            float fadeStep;   /* alpha lost per frame when fading */
            float peakAlpha;  /* alpha it fades in to */
            float grow;
        } sparkle;  /* sparkle spray */
    };
    /* 0x168 */ unsigned char pad_168[0x8];
    /* 0x170 */ union {
        int id;     /* texture / sprite id, -1 = none */
        void *ptr;  /* sprite handle */
    } handle[2];
    /* 0x178 */ unsigned char pad_178[0x8];
    /* 0x180 */ unsigned int timers[4];
    /* 0x190 */ signed char flags[4];  /* per effect: phase, character, mode */
    /* 0x194 */ unsigned char pad_194[0x38];
};

/* The members from 0x0CC on as the callbacks that take their address see
 * them: such a callback keeps `&self->target` in a register and reaches the
 * effects it spawned, its parameters and its timers from there. */
typedef struct DrawEffectLinks {
    /* 0x00 */ void *target;
    /* 0x04 */ unsigned char pad_04[0xC];
    /* 0x10 */ DrawEffect *children[16];
    /* 0x50 */ struct KartDriver *driver;
    /* 0x54 */ Vec offset;
    /* 0x60 */ Vec origin;
    /* 0x6C */ Vec kartPos;
    /* 0x78 */ unsigned char pad_78[0xC];
    /* 0x84 */ float param[6];
    /* 0x9C */ unsigned char pad_9C[0x18];
    /* 0xB4 */ unsigned int timers[4];
    /* 0xC4 */ signed char flags[4];
} DrawEffectLinks;

/* The first two values of DrawEffect::state (and step): the first case of an
 * effect's `switch (state)` binds its resources and advances (falling
 * through); the second only waits for the per-frame code after it. */
enum DrawEffectStatePhase {
    DRAWEFFECT_STATE_SETUP = 0,
    DRAWEFFECT_STATE_RUN = 1
};

#endif /* GAME_TYPES_DRAWEFFECT_H */
