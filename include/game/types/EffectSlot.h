#ifndef GAME_TYPES_EFFECTSLOT_H
#define GAME_TYPES_EFFECTSLOT_H

/* One 2D sprite instance of an EffectObj (0x94: G2DSprite_Init,
 * SpriteParams_SetColor; HomingMarker's markers, clEzMenu's menu sprites). */
struct EffectSlot {
    EffectSlot();
    ~EffectSlot();
    char pad00[0x2C];
    int mode;
    char pad30[0x64];
};

#endif /* GAME_TYPES_EFFECTSLOT_H */
