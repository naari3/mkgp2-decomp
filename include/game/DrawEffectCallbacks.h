#ifndef GAME_DRAWEFFECTCALLBACKS_H
#define GAME_DRAWEFFECTCALLBACKS_H

struct ItemObject;

/* How hard an item hit something: the size and number of the pieces. */
enum HitFxStrength {
    HITFX_NONE,
    HITFX_SMALL,
    HITFX_MEDIUM,
    HITFX_LARGE
};

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;

extern "C" {

void DrawEffect_ItemHitBurst_Spawn(Vec pos, Vec vel, signed char strength);
void DrawEffect_ItemHitFx_Spawn(Vec at, ItemObject *owner);
void DrawEffect_ItemHitOriented_Spawn(Vec pos, Vec vel, signed char strength);

}

#endif /* GAME_DRAWEFFECTCALLBACKS_H */
