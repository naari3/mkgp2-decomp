#ifndef GAME_TYPES_TPLHOLDER_H
#define GAME_TYPES_TPLHOLDER_H

/* Owns one clTPLLoad: the constructor (0x801F7D50) loads it by name, the
 * destructor (0x801F7CD8) deletes it. C++ only. */
struct clTPLLoad;
struct G2DSprite;

struct TPLHolder {
    clTPLLoad *p;
    TPLHolder(const char *name);
    ~TPLHolder();

    /* Sprite descriptions drawn from these textures (G2DLoad.cpp). */
    void InitSprite(G2DSprite *s);
    void SelectTexture(G2DSprite *s, unsigned int index);
    void Draw(G2DSprite *s);
    void DrawAtZ(G2DSprite *s, float z);
    void LoadTexture(G2DSprite *s);
    void SelectSpriteTextureU43(G2DSprite *s);
    void SelectSpriteTexture(G2DSprite *s, unsigned int index);
};

#endif /* GAME_TYPES_TPLHOLDER_H */
