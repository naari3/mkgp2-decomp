#ifndef GAME_TYPES_KARTFXSTATE_H
#define GAME_TYPES_KARTFXSTATE_H

#include "game/types/DrawEffect.h"
#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* The kart effect controller: a DrawEffect (KartFx_Master_Update) whose bytes
 * from 0xCC on hold this state. KartFx_Master_Update passes it to the
 * dispatch groups (KartFxDispatchA/B, DrawEffect::DispatchStateBitFx, D, E),
 * which spawn the kart's effects into these slots;
 * DrawEffect::ReleaseCallbackResources ends them all. KartVisual fills
 * terrain, drawSpecial, tireStrength, dashFx and pendingTireStrength
 * through the DrawEffect setters of the same names. */
typedef struct KartFxState KartFxState;
struct KartFxState {
    /* 0x000 */ KartDriver *kart;
    /* 0x004 */ unsigned char pad_004[0x4];
    /* 0x008 */ signed char terrain[2];  /* enum TerrainType of the left and right wheels (KartVisual: SetTerrainTypes) */
    /* 0x00A */ unsigned char pad_00A[0x2];
    /* 0x00C */ Vec prevRoot;   /* kart root position last frame */
    /* 0x018 */ Vec travel;     /* moved since last frame */
    /* 0x024 */ float speed;    /* length of travel, at most 15 */
    /* 0x028 */ Vec viewPos;    /* kart position in view space */
    /* 0x034 */ float viewDist;
    /* 0x038 */ signed char drawSpecial;  /* SetDrawSpecialEffect */
    /* 0x039 */ unsigned char pad_039[0x3];
    /* 0x03C */ float tireStrength;  /* average of both wheels (SetAverageTireStrength) */
    /* 0x040 */ signed char dashFx;  /* SetDashFx: flames, dash lines (DrawEffect::DispatchDashFx) */
    /* 0x041 */ unsigned char pad_041[0x3];
    /* 0x044 */ float pendingTireStrength;  /* SetPendingTireStrength; the ring burst reads and clears it */
    /* 0x048 */ float sparkAccum;  /* drift spark spawn accumulator */
    /* 0x04C */ DrawEffect *spin;
    /* 0x050 */ DrawEffect *elec;   /* KartFx_ElecTick: dengeki stick or thunder strike */
    /* 0x054 */ unsigned char flashDelay;
    /* 0x055 */ unsigned char flashIndex;
    /* 0x056 */ unsigned char landDelay;
    /* 0x057 */ unsigned char boostPrevious[2];
    /* 0x059 */ unsigned char pad_059[0x3];
    /* 0x05C */ DrawEffect *dizzyStars;
    /* 0x060 */ DrawEffect *tint;  /* KartFx_KartTint_Update: red, green or blue kart tint */
    /* 0x064 */ unsigned char auxDelay;
    /* 0x065 */ unsigned char pad_065[0x3];
    /* 0x068 */ DrawEffect *kakukaku;
    /* 0x06C */ unsigned char wheelPrevious;
    /* 0x06D */ unsigned char wheelDelay;
    /* 0x06E */ unsigned char pad_06E[0x2];
    /* 0x070 */ DrawEffect *guruSwirl;
    /* 0x074 */ DrawEffect *freeze;
    /* 0x078 */ DrawEffect *itemSeal;
    /* 0x07C */ DrawEffect *onchiSound;
    /* 0x080 */ unsigned char timer;
    /* 0x081 */ unsigned char previousDashFx;
    /* 0x082 */ unsigned char mutekiCooldown;
    /* 0x083 */ unsigned char pad_083[0x1];
    /* 0x084 */ DrawEffect *kyuusyuu;
    /* 0x088 */ DrawEffect *effect88;  /* released with the others; no spawner seen yet */
    /* 0x08C */ DrawEffect *shield;        /* KartFx_Shield_Update variant 0, while ITEMFX_SHIELD */
    /* 0x090 */ DrawEffect *reflectShield; /* variant 1, while ITEMFX_HANSYA_SHIELD */
    /* 0x094 */ unsigned char smokeCooldown;
    /* 0x095 */ unsigned char pad_095[0x3];
    /* 0x098 */ DrawEffect *tireMark[3][2];  /* KartFx_TireMark_Update per mark kind (terrain 1, 3, 2) and wheel */
    /* 0x0B0 */ DrawEffect *sideWater;
    /* 0x0B4 */ unsigned char hitCooldown;
    /* 0x0B5 */ unsigned char mudCooldown;  /* KartFx_Mud_Update on TERRAIN_MUD_SPLASH */
    /* 0x0B6 */ unsigned char pad_0B6[0x2];
    /* 0x0B8 */ DrawEffect *grassAhead;
    /* 0x0BC */ unsigned char starCooldown;
    /* 0x0BD */ unsigned char driftCooldown;
    /* 0x0BE */ unsigned char driftSide;
    /* 0x0BF */ unsigned char pad_0BF[0x1];
    /* 0x0C0 */ float driftGrowth;
    /* 0x0C4 */ DrawEffect *driftGlow;  /* KartFx_DriftGlow_Update while charged */
    /* 0x0C8 */ float exhaustGrowth;  /* KartFx_DriftBlur_Update strength */
    /* 0x0CC */ unsigned char pad_0CC[0x34];
    void ReleaseTrailGroup();
};

/* The state of a kart effect controller; effects linked to the controller
 * (star aura, sub-flames) read it through this. */
#define KartFx_StateOf(controller) ((KartFxState *)&(controller)->work)

#endif /* GAME_TYPES_KARTFXSTATE_H */
