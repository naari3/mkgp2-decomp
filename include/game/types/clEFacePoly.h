#ifndef GAME_TYPES_CLEFACEPOLY_H
#define GAME_TYPES_CLEFACEPOLY_H

#include <dolphin/mtx.h>

/* clEFacePoly, the face polygon of a rival drawn by clEnemyFace, and
 * clEFacePolyEffect, its reaction to an item hit (EnmyFaceEffect.cpp has
 * the members). The includer defines Vec3c, Mtx and KartDriver first.
 * C++ only. */
struct clNormal3D;

extern "C" int rand(void);

class clEFacePolyEffect {
public:
    /* type: the Upd* step Update runs (1-8, from the hit posture), or the
     * item whose own animation it plays (9-15, from the item id). */
    enum Type {
        TYPE_NONE = 0,
        TYPE_DROP_SMALL = 1,      /* UpdDrop, POSTURE_SMALL */
        TYPE_DROP_MEDIUM = 2,     /* UpdDrop, POSTURE_MEDIUM */
        TYPE_FLIP = 3,
        TYPE_SPIN = 4,
        TYPE_SQUASH = 5,
        TYPE_STAR = 6,
        TYPE_BANANA = 7,
        TYPE_WOBBLE = 8,
        TYPE_PIE = 9,
        TYPE_PUMP = 10,
        TYPE_RAKUGAKI_PEN = 11,
        TYPE_DODEKA_ENPITU = 12,
        TYPE_KAMEN = 13,
        TYPE_HIGE_MISSILE = 14,
        TYPE_HANAKUSO_BAKUDAN = 15
    };
    /* state of the item faces that fade in, stay 600 frames and fade out
     * (TYPE_PIE, TYPE_PUMP, TYPE_HANAKUSO_BAKUDAN); the Upd* steps number
     * their own. */
    enum ItemFaceStep {
        ITEMFACE_START = 0,
        ITEMFACE_FADE_IN = 1,
        ITEMFACE_HOLD = 2,
        ITEMFACE_FADE_OUT = 3
    };
    enum BananaFaceStep { BANANAFACE_TIP, BANANAFACE_SHAKE, BANANAFACE_REAR, BANANAFACE_SETTLE };
    enum WobbleFaceStep { WOBBLEFACE_SHAKE, WOBBLEFACE_REAR, WOBBLEFACE_SETTLE };
    /* UpdDrawing: the pen moves over the face, then what it drew stays. */
    enum DrawingFaceStep { DRAWFACE_PEN, DRAWFACE_DRAWN };
    enum KamenFaceStep { KAMENFACE_START, KAMENFACE_RISE, KAMENFACE_HOLD };
    /* UpdDrawing's `sub`: the rakugaki pen draws until clEFacePoly says done,
     * the pencil swings, then shrinks away. */
    enum PenFaceStep { PENFACE_START, PENFACE_DRAW, PENFACE_SWING, PENFACE_LEAVE };
    /* Below this UpdSquash drops the face as UpdDrop does. */
    enum SquashFaceStep { SQUASHFACE_ROLL = 10 };
    /* Below these the face still drops as the UpdDrop types do. */
    enum HigeFaceStep { HIGEFACE_START = 10, HIGEFACE_RISE, HIGEFACE_HOLD, HIGEFACE_END };
    /* The picture over the face, an index into sFaceSprites. */
    enum FacePicture {
        PICTURE_PIE = 0,
        PICTURE_PUMP = 1,
        PICTURE_PEN = 2,
        PICTURE_PENCIL = 3,
        PICTURE_MASK = 4, /* 4 to 6, one for each mask */
        PICTURE_HIGE = 7,
        PICTURE_HANAKUSO = 8
    };
    /* clEFacePoly::models, the one drawn over the face */
    enum Pen {
        PEN_NONE = -1,
        PEN_RAKUGAKI = 0,
        PEN_PENCIL = 1
    };
    virtual ~clEFacePolyEffect();

    int timer;
    int state;
    int type;
    int sub;         /* the step within the state (each effect's *FaceStep), or a frame count */
    int unused14;    /* unused14, unused1C: cleared, never read */
    float speed;
    float unused1C;
    float faceScale; /* set by clEnemyFace next to clEFacePoly::scale; nothing reads it */
    Vec3c pos;
    Vec3c rot;
    float scale;
    Mtx mtx[2];
    Vec3c pos2;      /* the pen's position, or the missile's rise */
    float penScale;
    Mtx penMtx;
    Pen pen;
    unsigned char done;
    float alpha;
    int picture; /* enum FacePicture, -1 none */
    Vec3c riseOffset; /* moved by RiseStart / RiseStep (TYPE_KAMEN), added to the overlay matrices */
    KartDriver *owner;

    clEFacePolyEffect(KartDriver *o) : timer(0), state(0), type(0), sub(0) {
        speed = 0.0f;
        scale = 1.0f;
        penScale = 1.0f;
        pen = PEN_NONE;
        done = 0;
        alpha = 1.0f;
        picture = -1;
        owner = o;
        pos.x = pos.y = pos.z = 0.0f;
        rot.x = rot.y = rot.z = 0.0f;
        pos2.x = pos2.y = pos2.z = 0.0f;
        riseOffset.x = riseOffset.y = riseOffset.z = 0.0f;
        PSMTXIdentity(mtx[0]);
        PSMTXIdentity(mtx[1]);
        PSMTXIdentity(penMtx);
    }

    void Clear() {
        sub = 0;
        unused14 = 0;
        speed = 0.0f;
        unused1C = 0.0f;
        timer = 0;
        state = 0;
        scale = 1.0f;
        penScale = 1.0f;
        alpha = 1.0f;
        pen = PEN_NONE;
        picture = -1;
        type = 0;
        done = 0;
        pos.x = pos.y = pos.z = 0.0f;
        rot.x = rot.y = rot.z = 0.0f;
        pos2.x = pos2.y = pos2.z = 0.0f;
        riseOffset.x = riseOffset.y = riseOffset.z = 0.0f;
        PSMTXIdentity(mtx[0]);
        PSMTXIdentity(mtx[1]);
        PSMTXIdentity(penMtx);
    }

    void Shake() {
        pos.x = 0.5f * (rand() % 10 - 5);
        pos.z = 0.5f * (rand() % 10 - 5);
    }

    void UpdSpin();
    void UpdDrop();
    void UpdFlip();
    void UpdSquash();
    void UpdStar();
    void UpdBanana();
    void UpdWobble();
    void UpdDrawing();
    void Update();
    void UpdPie();
    void UpdPump();
    void UpdKamen();
    void UpdHanakuso();
    void Start(int item);
    void FadeInAndHold();
    void HoldPicture();
    void TipBack(float turn, float grow, float limit, int next);
    void Settle(float shrink, float turn);
    void FadeIn();

    void FadeOutSlow();

    void FadeOutFast();
    void ClearIfFaded();
    void EndFlat();
};

struct clEFace3D;
class clEFacePoly {
public:
    virtual ~clEFacePoly();

    unsigned char hasPal;
    int nameRes;   /* FaceEffect_GetRes: the name plate (or emblem) */
    int photoRes;  /* the NamCam photo, -1 without one */
    int emblemRes;
    Vec3c pos;
    float scale;
    int palIdx;
    KartDriver *kart;
    clEFacePolyEffect *effect;
    clNormal3D *models[2];
    int timer;

    clEFacePoly(KartDriver *o, int nameRes, int photoRes, int emblemRes);
    void Update();
    void Draw();
    void DrawPen(const int &pen, float (&projection)[3][4], float (&translation)[3][4], float (&temporary)[3][4]);
    void DrawPoly();
    /* DrawPoly's vertices (EnmyFaceEffect.cpp). */
    inline void BuildFaceQuads(Vec *vertexBase, const Vec *alternateBase, Mtx *world);
    inline void BuildOverlayQuads(Vec *vertexBase, const Vec *&alternateBase, Mtx scale, Mtx translation, Mtx temporary,
                                  Mtx copy);
    void Trigger(int item);
    void FaceScale(float scale);
    void FacePosition(clEFace3D *face);
};

#endif /* GAME_TYPES_CLEFACEPOLY_H */
