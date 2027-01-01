#ifndef GAME_TYPES_RESCTRL_H
#define GAME_TYPES_RESCTRL_H

/* A 2D sprite draw request: resource id, position, size, scale, corner
 * colours. The constructor (ResCtrl::Clear) is out of line; the empty
 * destructor is inline. */
typedef struct ResCtrl ResCtrl;
/* ResCtrl::mode, the sprite's TEV setup (SpriteHandle's tevMode). Macros,
 * not an enum: an enum here adds debug records to every -sym on unit. */
#define RESCTRL_TEV_MODULATE 0 /* texture times vertex colour */
#define RESCTRL_TEV_REPLACE 1  /* texture only */
#define RESCTRL_TEV_COLOR 2    /* vertex colour only: a plain quad (resource RES_PLAIN_QUAD), sized by width/height */
#define RESCTRL_TEV_TINT 3     /* vertex colour + the texture colour, faded towards the texture alpha by vertex alpha */
#define RESCTRL_TEV_ADD 4      /* vertex colour + texture colour */

struct SpriteBox;
struct ResCtrl {
    int resId;
    int chainId;        /* resolved animation chain id, -1 until looked up */
    int mode;           /* RESCTRL_TEV_*: how the texture and the vertex colour combine */
    int depthTest;      /* != 0: depth-tested against the scene (SpriteHandle_Begin2D) */
    unsigned char centered; /* 1: x, y is the centre; 0: the top-left corner */
    float x, y, z, width, height, rotation, scaleX, scaleY;
    unsigned int colors[4];
    bool flipX;
    bool flipY;
    /* Blending (ResCtrl::CreateHandleEx): blendMode GX_BM_BLEND blends with
     * the GX factors blendSrc / blendDst (GX_BL_SRCALPHA, GX_BL_ONE =
     * additive; the default is GX_BL_INVSRCALPHA, plain alpha), else
     * blendOp is the GX logic op. Separate members, not an array, for the same
     * member-wise copy. */
    int blendMode;
    int blendSrc;
    int blendDst;
    int blendOp;
    ResCtrl();
    ~ResCtrl() {}
    void Show(float px, float py, float pz = 1.0f) {
        centered = 1;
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
    /* White at alpha 0..1. */
    void SetWhiteAlpha(float alpha) {
        unsigned char bits = (unsigned char)(255.0f * alpha);
        SetColor(0xFFFFFF00 | bits);
    }
    /* A plain quad over the whole screen, for fades. */
    void FillScreen() {
        mode = RESCTRL_TEV_COLOR;
        SetSize(640.0f, 480.0f);
        Show(320.0f, 240.0f);
    }
    void SetPos(float px, float py, float pz) {
        x = px;
        y = py;
        z = pz;
    }
    unsigned char IsOnScreen();
    void Draw(int layer); /* inline in game/ChoicePanelInline.h: DrawOnce(layer) */
    int CreateHandle(int layer);
    unsigned char DrawOnce(int layer);
    int CreateHandleEx(int type, unsigned char keep);
    void Clear();
    void FillColors(unsigned int color);
    SpriteBox *MakeTitle();
    SpriteBox *MakeDim();
};

#endif /* GAME_TYPES_RESCTRL_H */
