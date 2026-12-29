#ifndef GAME_PRELOADEFFECTRESOURCES_H
#define GAME_PRELOADEFFECTRESOURCES_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

/* The effect model sets PreloadEffectResources opens (PreloadItemResources.cpp).
 * 1 to 8 are the cups' own sets, in CUP_* order (WC, RB and YI have none);
 * the race scenes open their cup's set, then FXSET_KART and FXSET_ITEM_HIT.
 * The others are named after the archives they open; a set can open others. */
enum EffectPreloadSet {
    FXSET_CUP_MR = 1,
    FXSET_CUP_DK = 2,
    FXSET_CUP_WC = 3,
    FXSET_CUP_PC = 4,
    FXSET_CUP_KP = 5,
    FXSET_CUP_RB = 6,
    FXSET_CUP_YI = 7,
    FXSET_CUP_DN = 8,
    FXSET_KART = 9,          /* dash, drift, shield and landing effects */
    FXSET_ITEM_HIT = 10,     /* hit flashes, sparks, swing, item set */
    FXSET_LAND_SMOKE = 12,
    FXSET_DUST_A = 13,       /* smoke_normal_w and land smoke */
    FXSET_DUST_B = 14,       /* the same archives as FXSET_DUST_A */
    FXSET_SIDE_WATER = 15,
    FXSET_MUD = 16,          /* doro_s, doro_l */
    FXSET_GRASS = 17,
    FXSET_KART_SPIN = 18,
    FXSET_CHANGE_SMOKE = 19,
    FXSET_ELECTRIC = 20,
    FXSET_CURSE = 21,        /* noroi, purple smoke, kakukaku */
    FXSET_OIL = 22,
    FXSET_TIRE_CRASH = 23,
    FXSET_FIRE = 24,
    FXSET_AURA = 25,         /* maruboke_g, tip_aura_w */
    FXSET_KIRA = 26,
    FXSET_SMOKE = 27,        /* smoke_normal_w, siratama, purple */
    FXSET_KAKUKAKU = 28,
    FXSET_BAZOOKA = 29,
    FXSET_REFRESH = 30,
    FXSET_MUTEKI = 31,
    FXSET_TIP_SPARK = 32
};

extern "C" {

void PreloadEffectResources(int set); /* set: EffectPreloadSet */

}

/* The effects every race needs. */
static inline void PreloadRaceEffects()
{
    PreloadEffectResources(FXSET_KART);
    PreloadEffectResources(FXSET_ITEM_HIT);
}

#endif /* GAME_PRELOADEFFECTRESOURCES_H */
