#ifndef GAME_TYPES_TPLHOLDER_H
#define GAME_TYPES_TPLHOLDER_H

/* Owns one clTPLLoad: the constructor (0x801F7D50) loads it by name, the
 * destructor (0x801F7CD8) deletes it. The G2DSprite functions of
 * G2DLoad.cpp draw from its textures. C++ only. */
struct clTPLLoad;

struct TPLHolder {
    clTPLLoad *p;
    TPLHolder(const char *name);
    ~TPLHolder();
};

#endif /* GAME_TYPES_TPLHOLDER_H */
