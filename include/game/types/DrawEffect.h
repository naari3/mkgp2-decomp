#ifndef GAME_TYPES_DRAWEFFECT_H
#define GAME_TYPES_DRAWEFFECT_H

#include "game/types/Vec.h"
#include "game/types/VfxSlot.h"
#include "game/types/DrawEffectParams.h"
#include "game/types/KartFxState.h"

struct KartDriver;
struct AnimState;
struct ItemObject;
struct DebrisResponder;
struct BurstParticle;
struct ItemEffectBus;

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
struct DrawEffectWork {
    /* 0x00 */ union {
        struct KartDriver *target;  /* kart the effect follows */
        struct ItemObject *item;  /* item the effect follows (hit and homing effects) */
        struct DebrisResponder *responder;  /* item-box debris (Effect_DebrisArray_Update) */
        struct BurstParticle *particles;  /* Effect_ParticleBurst_Update's 36 particles */
        struct AnimState *animations[2];
    };
    /* 0x08 */ unsigned char pad_08[0x8];
    /* 0x10 */ DrawEffect *children[16];  /* effects this one spawned; [0] can be the effect it belongs to */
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
    /* 0xC4 */ union {
        signed char flags[4];  /* per effect; the named views follow */
        struct {               /* Effect_SmokePiece_Update */
            signed char grows; /* 1: grows from nothing; 0: fades in at full size */
            signed char size;  /* SmokeSize */
            signed char kind;  /* SmokeKind */
            signed char shade; /* SmokeShade */
        } smoke;
        struct {               /* Effect_ItemHitFlashPart_Update */
            signed char bank;  /* HitFlashBank */
            signed char role;  /* HitFlashRole */
            signed char slot;  /* the part's place among its role's */
        } flashPart;
        struct {               /* the flashes, drops and rings of an item hit */
            signed char strength; /* HitFxStrength */
            signed char ground;   /* TerrainType */
        } impact;
        struct {
            signed char big;   /* Effect_HitSplash_Update: three times the size */
        } hitSplash;
        struct {               /* a looping sound of the effect's own */
            signed char channel; /* its SE channel; -1: not playing */
        } loopSe;
        struct {               /* effects that switch with the kart's or item's state */
            signed char on;
        } gate;
        struct {               /* smoke, mud and water off the ground */
            signed char ground;   /* TerrainType */
            signed char fromTire; /* KartFx_MudOrWaterTip_Update: starts at the tyre, not under it */
        } spray;
        struct {               /* KartFx_TireMark_Update */
            signed char place;     /* 0: the mark at the wheel; 1..5: a piece of its trail */
            signed char ground;    /* TerrainType */
            signed char drawn;     /* the piece has a place on the ground */
            signed char halfWidth;
        } tireMark;
        struct {
            signed char right; /* KartFx_DriftSpark_Update: at the right rear wheel */
        } driftSide;
        struct {
            signed char left;  /* Effect_InkSplat_Update: flies to the left of the screen */
        } inkSplat;
        struct {
            signed char strong; /* KartFx_TipFire_Update: larger and faster flame */
        } tipFire;
        struct {
            signed char towardCamera; /* KartFx_Tubu_Update: flies at the camera, not backwards */
        } grain;
        struct {
            signed char outer; /* KartFx_LandSmoke_Update: starts further from the kart */
        } landSmoke;
        struct {
            signed char kartColors; /* KartFx_DriftBlur_Update: row of s_rayColors */
        } driftBlur;
        struct {               /* KartFx_Shield_Update */
            signed char opened;    /* 1: it has had its opening turn */
            signed char seChannel; /* of SE_SHIELD_LOOP; -1: not playing */
        } shield;
        struct {
            signed char placement; /* KartFx_Swing_Update: row of g_swingPlacements */
        } swing;
        struct {
            signed char count; /* smoke piece spawners: bursts so far */
        } spawner;
        struct {               /* KartFx_ScreenTint_Update */
            signed char color;    /* ScreenTintColor */
            signed char covering; /* the screen quad is coloured */
        } screenTint;
        struct {
            signed char wide;  /* KartFx_Curse_Update: a larger wisp, off to any side */
        } curse;
        struct {
            signed char reverse; /* Effect_MutekiStarOrbit_Update: turns the other way */
        } orbitStar;
        struct {               /* Effect_ItemSmoke4Phase_Update */
            signed char period;   /* which of the four first periods */
            signed char fadeNear; /* fades out near the camera */
            signed char again;    /* has run once: the period is random */
        } itemSmoke;
        struct {
            signed char raining; /* Effect_RainOrSnow_Init: fades in, else out */
        } cloud;
        struct {               /* Effect_ThunderUp_Init */
            signed char hidden; /* never set: only tested, so always 0 */
            signed char strike; /* restart the lightning */
        } thunder;
        struct {
            signed char small; /* the explosion's parts: not a bomb's */
        } explosion;
        struct {
            signed char shown; /* Effect_ExplosionDrops_Update: joint of the chain; -1 = none */
        } jointChain;
        struct {
            signed char used; /* Effect_HeartCompound_Update: the heart item was used */
        } heartRing;
        struct {
            signed char active;
        } puffState;           /* the eight puffs of a smoke trail */
        struct {
            signed char star;  /* Effect_StarBurst_Update: FXMODEL_MUTEKI, not FXMODEL_KIRA2 */
        } starBurst;
        struct {
            signed char ending; /* Effect_PompInkDrip_Update: fading out */
        } inkDrip;
        struct {
            signed char frame; /* Effect_WaraiLine: 0..14, five frames a pose */
        } wobble;
    };
    /* 0xC8 */ unsigned char pad_C8[0x38];
};

/* The work area of the rotating magnet ring that follows the magnet
 * item: its two model effects, the arms' sizes and the item's matrix. */
struct MagnetRingWork {
    /* 0x00 */ DrawEffect *glow;   /* ef_magnet_glow.dat; never drawn */
    /* 0x04 */ DrawEffect *arms;   /* ef_magnet_ring.dat */
    /* 0x08 */ float masterPhase;  /* counts 0..90 by one a frame */
    /* 0x0C */ float wave;     /* one sine every 30 frames; never used */
    /* 0x10 */ float armScales[3]; /* 1.5 down to 0 every 45 frames, staggered */
    /* 0x1C */ float mtx[4][4];    /* the item's matrix (4x4) */
};

struct GrowFadeCurve;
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
        MagnetRingWork ring;  /* MagnetRing_* (DrawEffectSpriteFx.cpp) */
        KartFxState kartFx;   /* the kart's effect controller (KartFx_Master_Update) */
    };

    void ReleaseCallbackResources();
    DrawEffect *SetTarget(struct KartDriver *kart);
    void SetAverageTireStrength(float left, float right);
    void SetTerrainTypes(signed char left, signed char right);
    void SetDrawSpecialEffect(unsigned char value);
    void SetDashFx(unsigned char value);
    void SetPendingTireStrength(float value);
    void SetVariant(unsigned char variant);
    void Free();

    /* The steps the effects share, inline in the headers named. */
    /* game/DrawEffectScatter.h */
    void Scatter(float low, float high);
    void ThrowFrom(Vec *const &from, float speed, float low, float high);
    void SetSmoke(int size, int kind, struct KartDriver *&driver, float r, float g, float b, int shade);
    /* game/DrawEffectAccess.h */
    void TickTimers();
    /* game/DrawEffectSlotInline.h */
    void UpdateSlotRotScale();
    void PlaceSlot();
    void Move();
    void MoveOffset();
    void TiltAtRandom(float range);
    void KeepOffsetFrom(Vec &anchor);
    void StayByAnchor(Vec &anchor);
    void UpdateGrownScale();
    void PlaceSlotUnturned();
    void HideInFirstPerson(struct KartDriver *kart);
    void HideInFirstPerson(); /* of its own kart */
    void LayOnGround(float (*matrix)[4]);
    void HideAndFree();
    void GoTo(int state);
    void MoveTowardCamera(float distance);
    void BindEither(int a, int b);
    void BindNote();
    void FadeOut(float step);
    int FadeStep(float step);
    int FadeStepToZero(float step);
    void FadeIn(float step);
    void MoveWithKart(Vec &now, Vec &delta);
    void StandByKart(Vec &kart);
    void ReleaseSprayChildren(DrawEffectWork *group);
    void ResetScreenTint();
    void UpdateChild(DrawEffectWork *group, Vec *delta, int i, const GrowFadeCurve *curve, const Vec *eye);
    void PlaceAtNozzle(ItemObject *self);
    void GlowTrail_SetVariantAndColor(unsigned char variant, float x, float y, float z);
    void GlowTrail_FollowItem(Vec position, float scale, float intensity);
    void SparkSpray_PlaceChildren(Vec position, float scale, float alpha);
    void OnchiSoundWave_FollowItem(Vec origin, float size, float alpha);
    void RainOrSnow_FollowItem(Vec position, float scale, float alpha);
    void ThunderUp_FollowItem(Vec pos, float scale, float alpha);
    void TipSparkPair_FollowItem(Vec position, float scale, float alpha);
    void SmokeCloud_DriveSubslots(Vec pos, Vec dir, float alpha);
    void Kakukaku_FollowItem(Vec pos, float scale, float alpha);
    void ChainBuildMatrix(float m[4][4]);
    void ChainUpdateEnds();
    void ChainLink(DrawEffect *prev);
    void DispatchDashFx(KartFxState *fx, ItemEffectBus *bus, int active);
    void DispatchLandingFx(KartFxState *fx, ItemEffectBus *bus, int active);
    void DispatchTerrainFx(KartFxState *fx, ItemEffectBus *bus, int active);
    void DispatchBusFlagFx(KartFxState *fx, ItemEffectBus *bus, int active);
    void DispatchStateBitFx(KartFxState *fx, ItemEffectBus *bus, int active);
    void BossGaraga_FollowItem(float matrix[4][4], float phase);
    void DengekiStickGlow_FollowItem(float (*mtx)[4], float alpha);
    void FlameTip_FollowItem(float (*mtx)[4]);
    void GuruSwirl_FollowItem(Vec position, float scale, float alpha);
    void HeartCompound_PlaceChildren(float (*source)[4], float angle, float scale, float opacity);
    void KillerFire_FollowItem(float (*matrix)[4]);
    void Kyuusyuu_FollowItem(Vec position, float scale, float alpha);
    void MagnetRing_FollowItem(float itemMtx[3][4], float alpha);
    void MutekiRings_FollowItem(Vec position, float scale, float alpha);
    void RefreshStandby_FollowItem(Vec position, float scale, float alpha);
    void ShieldSphere_FollowItem(Vec position, float scale, float alpha);
    void UsoAlarmLights_FollowItem(float matrix[4][4], float alpha);
    void WaraiLine_FollowItem(Vec pos, unsigned char visible, float scale, float alpha);
};

/* A smoke puff's size, model and opacity (DrawEffectWork::smoke). */
enum SmokeSize {
    SMOKE_SMALL = 1, /* half size */
    SMOKE_NORMAL,
    SMOKE_LARGE, /* 1.5 times */
    SMOKE_HUGE   /* 2.5 times */
};
enum SmokeKind {
    SMOKE_WHITE,    /* FXMODEL_SMOKE_NORMAL_W */
    SMOKE_SIRATAMA, /* FXMODEL_SMOKE_SIRATAMA_W */
    SMOKE_CURSE     /* FXMODEL_SMOKE_CURSE_PURPLE */
};
enum SmokeShade {
    SMOKE_HALF, /* half opaque */
    SMOKE_FULL,
    SMOKE_THIN /* a fifth */
};

/* DrawEffect::variant of the effects that come in pairs. */
enum DrawEffectSide { /* which muffler, wheel or side of the kart */
    DRAWFXSIDE_LEFT,
    DRAWFXSIDE_RIGHT
};
enum ShieldVariant { /* KartFx_Shield_Update and Effect_ShieldSphere_Init */
    SHIELDFX_PLAIN,
    SHIELDFX_REFLECT /* the shield that throws hits back (ITEMFX_HANSYA_SHIELD) */
};
enum DriftBlurVariant { /* the pair of tires it is under */
    DRIFTBLUR_FRONT,
    DRIFTBLUR_REAR
};
enum SideWaterVariant { SIDEWATER_IN, SIDEWATER_OUT };
enum RefreshVariant {
    REFRESHFX_GLOW,
    REFRESHFX_RISE /* narrows and grows upwards */
};
enum ExplosionVariant {
    EXPLOSIONFX_RED,
    EXPLOSIONFX_WHITE /* a flash nearer to the camera */
};
enum WeatherVariant { /* what the cloud item lets fall */
    WEATHERFX_RAIN,
    WEATHERFX_SNOW
};
enum KyuusyuuVariant { /* what the magnet's rings are on */
    KYUUSYUUFX_ITEM,
    KYUUSYUUFX_KART /* with wind */
};
enum CourseSmokeVariant { COURSESMOKE_SMALL, COURSESMOKE_LARGE };
enum SparkSprayVariant {
    SPARKSPRAY_STARS,
    SPARKSPRAY_PLAIN
};
enum SmokeBurstVariant { /* the smoke of ITEM_ENRAKU, ITEM_ONARA and ITEM_KINOKO_NO_KONA */
    SMOKEBURST_PINK,
    SMOKEBURST_YELLOW,
    SMOKEBURST_PURPLE
};

/* Of KartFx_Cream_Update; the small blots are 1 to 6. */
#define CREAM_BIG 0

/* DrawEffect::variant of Effect_HitSplash_Update. */
enum HitSplashVariant {
    HITSPLASH_OIL,
    HITSPLASH_PIE,
    HITSPLASH_INK,
    HITSPLASH_MARIO_SPARK, /* the fire balls' sparks */
    HITSPLASH_LUIGI_SPARK
};

/* DrawEffect::variant of Effect_GlowTrail_Update. */
enum GlowTrailVariant {
    GLOWTRAIL_BLUR, /* a blurred disc (FXMODEL_MARUBOKE_G) */
    GLOWTRAIL_AURA,
    GLOWTRAIL_MARIO_SPARK, /* the fire balls' sparks */
    GLOWTRAIL_LUIGI_SPARK
};

/* The values of DrawEffect::state (the first two also of step): the first
 * case of an effect's `switch (state)` binds its resources and advances
 * (falling through); the second only waits for the per-frame code after it.
 * In the third most effects fade, shrink or fall away. Effects with other
 * states name them next to their function. */
enum DrawEffectStatePhase {
    DRAWEFFECT_STATE_SETUP = 0,
    DRAWEFFECT_STATE_RUN = 1,
    DRAWEFFECT_STATE_OUT = 2,
    DRAWEFFECT_STATE_END = 3 /* over: freed, or left idle */
};

/* What an owner writes in DrawEffect::finished to end an effect that can end
 * in more than one way; for the rest any value but 0 ends it. */
enum ItemSmokeEnd {        /* Effect_ItemSmokeSwarm_Update and its puffs */
    ITEMSMOKE_END_FREE = 1,
    ITEMSMOKE_END_TO_KART = 2,   /* drawn into the kart `driver` */
    ITEMSMOKE_END_WITH_ITEM = 3  /* carried off by the item */
};
enum HeartCompoundEnd {    /* Effect_HeartCompound_Update */
    HEARTS_END_RELEASE = 1, /* the hearts go on to the kart by themselves */
    HEARTS_END_FREE = 2
};
enum OilPoolEnd {          /* Effect_OilPool_Update */
    OILPOOL_END_SHRINK = 1,
    OILPOOL_END_FADE = 2
};

#endif /* GAME_TYPES_DRAWEFFECT_H */
