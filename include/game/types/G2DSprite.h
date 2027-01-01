#ifndef GAME_TYPES_G2DSPRITE_H
#define GAME_TYPES_G2DSPRITE_H

#include "game/types/Vec2f.h"

/* A 2D sprite description, drawn from a TPLHolder's textures by
 * G2DLoad.cpp's draw nodes (0x94 bytes). HomingMarker's markers, clEzMenu's
 * menu sprites and the attract sprites hold one each. The member functions
 * are G2DLoad.cpp's, 0x801F6C2C..0x801F7198; the constructor is at
 * 0x801F7E98; the destructor's one linked copy, SpriteHandle.cpp's,
 * is at 0x80122120. C++ only. */

/* A rectangle in texture pixels. */
struct G2DRect {
    float x, y, width, height;
};

/* The same with two leading words (clEzMenu's option art table). */
struct G2DRectEntry {
    float reserved[2];
    float x, y, width, height;
};

/* G2DDrawDesc::drawMode, by what G2DLoad.cpp sets up for it: the texture
 * times the vertex colour; the vertex colour plus the texture colour faded
 * towards the texture alpha by the vertex alpha (RESCTRL_TEV_TINT's
 * formula); the vertex colour with the texture's alpha; a clLightSpr; an
 * untextured clTile. */
enum G2DDrawMode {
    G2D_DRAW_MODULATE = 0,
    G2D_DRAW_TINT = 1,
    G2D_DRAW_SILHOUETTE = 2,
    G2D_DRAW_LIGHT = 3,
    G2D_DRAW_TILE = 4
};

struct G2DDrawDesc {
    float x, y;
    float rotSin, rotCos; /* sin(angle) and -cos(angle), set with the angle */
    float z;
    int texIndex;
    unsigned short texWidth, texHeight;
    float u0, v1, u1, v0;
    int drawMode;
    float width, height, angle, scaleX, scaleY;
    unsigned int colors[4];
};

struct G2DSprite : G2DDrawDesc {
    int blend, src, dst, logic;
    float matrix[3][4];

    G2DSprite();
    ~G2DSprite() {}
    G2DSprite(const G2DSprite &other) { *this = other; }
    G2DSprite &operator=(const G2DSprite &o);

    /* Position, wrapped into the screen extent. Taking the positions by
     * non-const pointer matters: under 2.5+ a pointer-to-const parameter
     * gets its own alias set and its loads are hoisted above the stores. */
    void SetPos(float x, float y, float z);
    void SetPos(Vec2f *pos, float z);
    void SetCenter(Vec2f *topLeft, float z);
    void SetAngle(float angle);
    void SetScale(float sx, float sy);
    void SetRGBA(int r, int g, int b, int a);
    void SetColor(unsigned int color);
    void SetBlend(int src, int dst);
    void SetRect(float x, float y, float w, float h, unsigned char flipX, unsigned char flipY);
    void SetRect(G2DRect *rect, unsigned char flipX, unsigned char flipY);
    void SetRect(G2DRectEntry *rect, unsigned char flipX, unsigned char flipY);
    void LoadMatrix();
    void Wrap();
};

#endif /* GAME_TYPES_G2DSPRITE_H */
