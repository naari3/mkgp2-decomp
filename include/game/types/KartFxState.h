#ifndef GAME_TYPES_KARTFXSTATE_H
#define GAME_TYPES_KARTFXSTATE_H

#include "game/types/Vec.h"

struct DrawEffect;
struct KartDriver;

/* The kart effect controller: a DrawEffect (KartFx_Master_Update) whose bytes
 * from 0xCC on hold this state (DrawEffect::kartFx). KartFx_Master_Update
 * passes it to the dispatch groups (DrawEffect::Dispatch*Fx), which spawn the
 * kart's effects into these slots; DrawEffect::ReleaseCallbackResources ends
 * them all. KartVisual fills terrain, drawSpecial, tireStrength, dashFx and
 * pendingTireStrength through the DrawEffect setters of the same names. */
struct KartFxState {
    /* 0x000 */ KartDriver *kart;
    /* 0x004 */ unsigned char pad_004[0x4];
    /* 0x008 */ signed char terrain[2];  /* enum TerrainType of the left and right wheels (KartVisual: SetTerrainTypes) */
    /* 0x00C */ Vec prevRoot;   /* kart root position last frame */
    /* 0x018 */ Vec travel;     /* moved since last frame */
    /* 0x024 */ float speed;    /* length of travel, at most 15 */
    /* 0x028 */ Vec viewPos;    /* kart position in view space */
    /* 0x034 */ float viewDist;
    /* 0x038 */ signed char drawSpecial;  /* SetDrawSpecialEffect */
    /* 0x03C */ float tireStrength;  /* average of both wheels (SetAverageTireStrength) */
    /* 0x040 */ signed char dashFx;  /* SetDashFx: flames, dash lines (DrawEffect::DispatchDashFx) */
    /* 0x044 */ float pendingTireStrength;  /* SetPendingTireStrength: a landing, read and cleared by DispatchLandingFx */
    /* 0x048 */ float dashLineAccum;  /* dash lines due (KartFx_DashLine_Update) */
    /* 0x04C */ DrawEffect *spin;
    /* 0x050 */ DrawEffect *elec;   /* KartFx_ElecAura_Update: dengeki stick or thunder strike */
    /* 0x054 */ unsigned char flameDelay;     /* until the next flame of ITEMFX_FIRE */
    /* 0x055 */ unsigned char flamePlace;     /* 0..3: that flame's variant */
    /* 0x056 */ unsigned char smolderTime;    /* smoke for 30 frames after the fire */
    /* 0x057 */ unsigned char flatPrevious[2]; /* rear tyres flat last frame */
    /* 0x05C */ DrawEffect *dizzyStars;
    /* 0x060 */ DrawEffect *tint;  /* KartFx_ScreenTint_Update */
    /* 0x064 */ unsigned char curseDelay;     /* until the next wisp of drawSpecial */
    /* 0x068 */ DrawEffect *kakukaku;
    /* 0x06C */ unsigned char tiyaPrevious;   /* bad tyres (ITEMFX_*_TIYA) last frame */
    /* 0x06D */ unsigned char oilDelay;       /* Effect_OilSplash_Update */
    /* 0x070 */ DrawEffect *guruSwirl;
    /* 0x074 */ DrawEffect *freeze;
    /* 0x078 */ DrawEffect *itemSeal;
    /* 0x07C */ DrawEffect *onchiSound;
    /* 0x080 */ unsigned char timer;          /* strong muffler flames while it runs; nothing starts it */
    /* 0x081 */ unsigned char previousDashFx;
    /* 0x082 */ unsigned char mutekiCooldown;
    /* 0x084 */ DrawEffect *kyuusyuu;
    /* 0x088 */ DrawEffect *unusedEffect;  /* released with the others; no spawner seen yet */
    /* 0x08C */ DrawEffect *shield;        /* KartFx_Shield_Update variant 0, while ITEMFX_SHIELD */
    /* 0x090 */ DrawEffect *reflectShield; /* variant 1, while ITEMFX_HANSYA_SHIELD */
    /* 0x094 */ unsigned char smokeCooldown;
    /* 0x098 */ DrawEffect *tireMark[3][2];  /* KartFx_TireMark_Update per mark kind (terrain 1, 3, 2) and wheel */
    /* 0x0B0 */ DrawEffect *sideWater;
    /* 0x0B4 */ unsigned char ringCooldown;   /* KartFx_WaterRingWake_Update */
    /* 0x0B5 */ unsigned char mudCooldown;  /* KartFx_Mud_Update on TERRAIN_MUD_SPLASH */
    /* 0x0B8 */ DrawEffect *grassAhead;
    /* 0x0BC */ unsigned char grassCooldown;  /* KartFx_GrassBehind_Update */
    /* 0x0BD */ unsigned char driftCooldown;
    /* 0x0BE */ unsigned char driftSide;
    /* 0x0C0 */ float driftGrowth;
    /* 0x0C4 */ DrawEffect *driftGlow;  /* KartFx_DriftGlow_Update while charged */
    /* 0x0C8 */ float blurGrowth;  /* KartFx_DriftBlur_Update strength */
    /* 0x0CC */ unsigned char pad_0CC[0x34];
    void ReleaseTrailGroup();
};

#endif /* GAME_TYPES_KARTFXSTATE_H */
