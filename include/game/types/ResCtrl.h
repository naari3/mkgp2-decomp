#ifndef GAME_TYPES_RESCTRL_H
#define GAME_TYPES_RESCTRL_H

/* A 2D sprite draw request: resource id, position, size, scale, corner
 * colours. The constructor (ResCtrl_Clear) is out of line; the empty
 * destructor is inline.
 *
 * RESCTRL_EXTERN_DTOR: only declare the destructor. A -sym on unit then
 * defines it where its copy must be placed: inline in the unit's own file
 * (csSceneCoinMilage.cpp, clCSPartsChallenge.cpp), or out of line in
 * game/ResCtrlDtor.h (CreditMgr.c). */
typedef struct ResCtrl ResCtrl;
/* ResCtrl::mode, the sprite's TEV setup (SpriteHandle's tevMode). Macros,
 * not an enum: an enum here adds debug records to every -sym on unit. */
#define RESCTRL_TEV_MODULATE 0 /* texture times vertex colour */
#define RESCTRL_TEV_REPLACE 1  /* texture only */
#define RESCTRL_TEV_COLOR 2    /* vertex colour only: a plain quad (resource 0x1B8C), sized by width/height */
#define RESCTRL_TEV_TINT 3     /* vertex colour + the texture colour, faded towards the texture alpha by vertex alpha */
#define RESCTRL_TEV_ADD 4      /* vertex colour + texture colour */

struct ResCtrl {
    int resId;
    int chainId;        /* resolved animation chain id, -1 until looked up */
    int mode;           /* RESCTRL_TEV_*: how the texture and the vertex colour combine */
    int textMode;
    unsigned char flag; /* 1: x, y is the centre; 0: the top-left corner */
    float x, y, z, width, height, rotation, scaleX, scaleY;
    unsigned int colors[4];
#ifdef __cplusplus
    bool flipX;
    bool flipY;
#else
    unsigned char flipX;
    unsigned char flipY;
#endif /* 0x46..0x47 padding: no pad arrays, so a struct copy stays member-wise */
    /* Blending (SpriteHandle_CreateEx): blendMode 1 blends with
     * blendSrc / blendDst (GX blend factors, e.g. 4, 1 = additive), else
     * blendOp is the logic op. Separate members, not an array, for the same
     * member-wise copy. */
    int blendMode;
    int blendSrc;
    int blendDst;
    int blendOp;
#ifdef __cplusplus
    ResCtrl();
#ifdef RESCTRL_EXTERN_DTOR
    ~ResCtrl();
#else
    ~ResCtrl() {}
#endif
    void Show(float px, float py, float pz) {
        flag = 1;
        x = px;
        y = py;
        z = pz;
    }
    void SetScale(float s) {
        scaleX = s;
        scaleY = s;
    }
    void SetScaleXY(float sx, float sy) {
        scaleX = sx;
        scaleY = sy;
    }
    void SetSize(float w, float h) {
        width = w;
        height = h;
    }
    void SetColor(unsigned int c) {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
    void SetPos(float px, float py, float pz) {
        x = px;
        y = py;
        z = pz;
    }
#endif
    unsigned char IsOnScreen();
#ifdef __cplusplus
    void Reset();
    void Draw(int layer); /* inline in game/ChoicePanelInline.h: SpriteHandle_DrawOnce(this, layer) */
    int CreateHandle(int layer);
    unsigned char DrawOnce(int layer);
    int CreateHandleEx(int type, unsigned char keep);
    void Clear();
#endif
};

#endif /* GAME_TYPES_RESCTRL_H */
