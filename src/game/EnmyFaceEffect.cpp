/*
 * 0x8022CE04..0x802300C8: clEFacePoly / clEFacePolyEffect, the item
 * reaction drawn over a rival's face icon (pen scribble, pencil, ...).
 * Source file name from the rodata strings: imamura/EnmyFaceEffect.cpp.
 * The TU owns .rodata 0x803DAB54..0x803DAE88 and .bss 0x80679CE0..0x80679DE8.
 *
 * Built with -inline deferred -RTTI on -rostr: each vtable and RTTI name is
 * emitted with its class's destructor, which puts __vt__11clEFacePoly before
 * the switch tables and __vt__17clEFacePolyEffect after them, as in the
 * target. The real TU probably starts earlier (EnemyFaceDraw at 0x8022BFA8
 * reads the pool 0x803DA710 that ends where this .rodata starts). The
 * .rodata keeps MWCC's 8-byte alignment; the linker's padding before it is
 * the zero word at 0x803DA70C after EnemyFace.cpp's names.
 */

#include "game/GameIds.h"
#include "game/types/size_t.h"
#include "game/Scene3D.h"
#include "libc/stddef.h"
#include "game/types/clCamera.h"
#include "game/types/operator_new.h"


#include <dolphin/mtx.h>
#include "game/LUT_Trig.h"
#include "game/SpriteHandle.h"
#include "game/texPalette.h"
#include "game/EnemyItemTable.h"

#include "game/types/Vec.h"
#include "game/types/Vec3c.h"
#include "game/types/KartDriver.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/KartVariantBindings.h"
#include "game/FaceEffect.h"
#include "game/types/clNormal3D.h"

/* Shared float table of a common header: every TU that includes it carries a
 * copy at the start of its .rodata (here 0x803DA710, never referenced). */
#include "game/unused_zero.h"
#include "game/speed_curves.h"
#include "game/kart_bounds.h"

/* Sprite ids: [0..8] item faces, [9] the crown (rank 1), [10] RES_CP_FACE_MARIO, [11] RES_CP_MARIO_CAP. */
static const int sFaceSprites[24] = {RES_FACEFX_PIE, RES_FACEFX_PUMP, RES_FACEFX_PEN, RES_FACEFX_PENCIL, RES_FACEFX_MASK_1, RES_FACEFX_MASK_3, RES_FACEFX_MASK_2, RES_FACEFX_WALUIGI, RES_FACEFX_WARIO, RES_CP_CROWN, RES_CP_FACE_MARIO, RES_CP_MARIO_CAP, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};
/* Quads: two rows of four corners each (upper half, lower half). */
static const Vec sQuadNormal[16] = {
    {-31.0f, 0.0f, 0.0f},
    {31.0f, 0.0f, 0.0f},
    {31.0f, 38.0f, 0.0f},
    {-31.0f, 38.0f, 0.0f},
    {-31.0f, -38.0f, 0.0f},
    {31.0f, -38.0f, 0.0f},
    {31.0f, 0.0f, 0.0f},
    {-31.0f, 0.0f, 0.0f},
    {-35.649998f, 0.0f, 0.0f},
    {35.649998f, 0.0f, 0.0f},
    {35.649998f, 35.649998f, 0.0f},
    {-35.649998f, 35.649998f, 0.0f},
    {-35.649998f, -35.649998f, 0.0f},
    {35.649998f, -35.649998f, 0.0f},
    {35.649998f, 0.0f, 0.0f},
    {-35.649998f, 0.0f, 0.0f}
};
static const Vec sQuadStandard[8] = {
    {-35.649998f, 0.0f, 0.0f},
    {35.649998f, 0.0f, 0.0f},
    {35.649998f, 42.877224f, 0.0f},
    {-35.649998f, 42.877224f, 0.0f},
    {-35.649998f, -22.877224f, 0.0f},
    {35.649998f, -22.877224f, 0.0f},
    {35.649998f, 0.0f, 0.0f},
    {-35.649998f, 0.0f, 0.0f}
};
static const Vec sQuadRight[8] = {
    {-35.649998f, 0.0f, 0.0f},
    {35.649998f, 0.0f, 0.0f},
    {35.649998f, 43.17611f, 0.0f},
    {-35.649998f, 43.17611f, 0.0f},
    {-35.649998f, -43.17611f, 0.0f},
    {35.649998f, -43.17611f, 0.0f},
    {35.649998f, 0.0f, 0.0f},
    {-35.649998f, 0.0f, 0.0f}
};
static const Vec sQuadWide[8] = {
    {-50.70222f, 0.0f, 0.0f},
    {50.70222f, 0.0f, 0.0f},
    {50.70222f, 50.70222f, 0.0f},
    {-50.70222f, 50.70222f, 0.0f},
    {-50.70222f, -50.70222f, 0.0f},
    {50.70222f, -50.70222f, 0.0f},
    {50.70222f, 0.0f, 0.0f},
    {-50.70222f, 0.0f, 0.0f}
};
static const Vec sQuadTop[4] = {
    {-31.0f, 20.0f, 0.0f},
    {31.0f, 20.0f, 0.0f},
    {31.0f, 61.0f, 0.0f},
    {-31.0f, 61.0f, 0.0f}
};

struct PalSlot {
    unsigned char free;
    void *data;
    TEXPalette *pal;
};

static Vec3c sPosA = Vec3c(0.0f, 0.0f, 0.0f);
static Vec3c sPosB = Vec3c(0.0f, 13.0f, 15.0f);
static void *sBuffers[12];
static TEXPalette *sPalettes[12];
static PalSlot sPalSlots[10];
static unsigned char sLoaded;

/* The rotation part of a face matrix from three angles. */
#include "game/FaceRotMtx.h"

/* Scale, then rotation, then position. */
template <class V> static inline void MakeMtx(Mtx out, float s, const V &p, V &r) {
    Mtx tr, sc, rot;
    PSMTXIdentity(rot);
    PSMTXScale(sc, s, s, s);
    PSMTXTrans(tr, p.x, p.y, p.z);
    FaceEffect_RotMtx(rot, r.x, r.y, r.z);
    PSMTXConcat(rot, sc, out);
    PSMTXConcat(tr, out, out);
}

/* As MakeMtx with pivot applied before the scale. */
static void MakeMtxPivot(Mtx out, Mtx pivot, float s, const Vec &p, const Vec &r) {
    Mtx tr, sc, rot;
    PSMTXIdentity(rot);
    PSMTXScale(sc, s, s, s);
    FaceEffect_RotMtx(rot, r.x, r.y, r.z);
    PSMTXTrans(tr, p.x, p.y, p.z);
    PSMTXConcat(pivot, sc, sc);
    PSMTXConcat(rot, sc, out);
    PSMTXConcat(tr, out, out);
}

#include "game/types/clEFacePoly.h"

/* Frees the face palettes and buffers once the last face is gone.
 * Note: a PalSlot is released only when its free flag is already set, and
 * nothing sets it; nothing fills the slots either, so nothing is lost. */
static void ReleaseFacePalettes() {
    if (sLoaded) {
        sLoaded = 0;
        for (int i = 0; i < 12; i++) {
            if (sPalettes[i]) {
                TEXReleasePalette(&sPalettes[i]);
                sPalettes[i] = 0;
            }
            if (sBuffers[i]) {
                operator delete[](sBuffers[i]);
                sBuffers[i] = 0;
            }
        }
        for (int i = 0; i < 10; i++) {
            if (sPalSlots[i].free) {
                if (sPalSlots[i].pal) {
                    TEXReleasePalette(&sPalSlots[i].pal);
                    sPalSlots[i].pal = 0;
                }
                if (sPalSlots[i].data) {
                    operator delete[](sPalSlots[i].data);
                    sPalSlots[i].data = 0;
                }
                sPalSlots[i].free = 1;
            }
        }
    }
}

#include "game/Debug.h"

/* Built with -inline deferred: functions are emitted in reverse source order. */
clEFacePolyEffect::~clEFacePolyEffect() {}

/* Picks the face animation for an item hit: by the item's posture, then a
 * picture on the face for the pie, pump, scribble pen, giant pencil, beard
 * missile, nose bomb and mask. A kart already struck (bus bit 4) starts the
 * squash at once. */
void clEFacePolyEffect::Start(int item) {
    Clear();
    switch (EnemyItemTable::Get()->GetPosture(item)) {
    case POSTURE_NORMAL:
        type = TYPE_NONE;
        break;
    case POSTURE_SMALL:
        type = TYPE_DROP_SMALL;
        break;
    case POSTURE_MEDIUM:
        type = TYPE_DROP_MEDIUM;
        break;
    case POSTURE_LARGE:
        type = TYPE_BOUNCE;
        break;
    case POSTURE_SLIP:
        type = TYPE_SPIN;
        break;
    case POSTURE_FUTTOBI:
        type = TYPE_STAR;
        break;
    case POSTURE_PRESS:
        type = TYPE_BANANA;
        break;
    case POSTURE_TORNADO:
        type = TYPE_WOBBLE;
        break;
    case POSTURE_JUMP:
        type = TYPE_WOBBLE;
        break;
    case POSTURE_GARAGA:
        type = TYPE_WOBBLE;
        break;
    case POSTURE_AIR:
        type = TYPE_WOBBLE;
        break;
    }
    ItemEffectBus ks = *owner->itemBus;
    if (ks.HasFlag(4) == 1) {
        UpdSquash();
    }
    switch (item) {
    case ITEM_PIE:
        type = TYPE_PIE;
        break;
    case ITEM_PUMP:
    case ITEM_PUMP_HIT:
        type = TYPE_PUMP;
        break;
    case ITEM_RAKUGAKI_PEN:
        type = TYPE_RAKUGAKI_PEN;
        break;
    case ITEM_DODEKA_ENPITU:
        type = TYPE_DODEKA_ENPITU;
        break;
    case ITEM_HIGE_MISSILE:
        type = TYPE_HIGE_MISSILE;
        break;
    case ITEM_HANAKUSO_BAKUDAN:
        type = TYPE_HANAKUSO_BAKUDAN;
        break;
    case ITEM_KAMEN: {
        type = TYPE_KAMEN;
        int n = owner->GetMaskVariant();
        if (n < 0) {
            anim = 4;
        } else {
            anim = n + 4;
        }
        break;
    }
    }
}

static void RiseStep(Vec3c &v);
static void RiseStart(Vec3c &v);

/* Fade in, then on to state 2, which holds the picture. */
inline void clEFacePolyEffect::FadeInAndHold() {
    alpha += 0.1f;
    if (alpha >= 1.0f) {
        alpha = 1.0f;
        state = ITEMFACE_HOLD;
        timer = 0;
    }
}

/* One frame of the face animation. The pictures fade in, stay 600 frames and go. */
void clEFacePolyEffect::Update() {
    switch (type) {
    case TYPE_DROP_SMALL:
    case TYPE_DROP_MEDIUM:
        UpdDrop();
        break;
    case TYPE_BOUNCE:
        UpdBounce();
        break;
    case TYPE_SPIN:
        UpdSpin();
        break;
    case TYPE_SQUASH:
        UpdSquash();
        break;
    case TYPE_STAR:
        UpdStar();
        break;
    case TYPE_BANANA:
        UpdBanana();
        break;
    case TYPE_WOBBLE:
        UpdWobble();
        break;
    case TYPE_PIE:
        switch (state) {
        case ITEMFACE_START:
            anim = 0;
            state = ITEMFACE_FADE_IN;
            break;
        case ITEMFACE_FADE_IN:
            FadeInAndHold();
            break;
        case ITEMFACE_HOLD:
            if (++timer >= 600) {
                state = ITEMFACE_FADE_OUT;
                timer = 0;
            }
            break;
        case ITEMFACE_FADE_OUT:
            FadeOutSlow();
            if (alpha < 0.0f) {
                alpha = 0.0f;
                Clear();
            }
            break;
        }
        break;
    case TYPE_PUMP:
        switch (state) {
        case ITEMFACE_START:
            anim = 1;
            state = ITEMFACE_FADE_IN;
            break;
        case ITEMFACE_FADE_IN:
            FadeInAndHold();
            break;
        case ITEMFACE_HOLD:
            if (++timer >= 600) {
                state = ITEMFACE_FADE_OUT;
                timer = 0;
            }
            break;
        case ITEMFACE_FADE_OUT:
            FadeOutFast();
            if (alpha < 0.0f) {
                alpha = 0.0f;
                Clear();
            }
            break;
        }
        break;
    case TYPE_RAKUGAKI_PEN:
    case TYPE_DODEKA_ENPITU:
        UpdSlide();
        break;
    case TYPE_KAMEN:
        switch (state) {
        case KAMENFACE_START:
            RiseStart(riseOffset);
            riseOffset.x = 0.0f;
            alpha = 1.0f;
            state = KAMENFACE_RISE;
            timer = 0;
            break;
        case KAMENFACE_RISE:
            RiseStep(riseOffset);
            if (++timer >= 40) {
                state = KAMENFACE_HOLD;
                timer = 0;
                riseOffset.y = 0.0f;
                riseOffset.z = 0.0f;
            }
            break;
        case KAMENFACE_HOLD:
            if (++timer >= 600) {
                Clear();
            }
            break;
        }
        break;
    case TYPE_HIGE_MISSILE:
        if (state < HIGEFACE_START) {
            UpdDrop();
            if (type == TYPE_NONE) {
                state = HIGEFACE_START;
                type = TYPE_HIGE_MISSILE;
            }
            break;
        }
        switch (state) {
        case HIGEFACE_START:
            RiseStart(pos2);
            anim = 7;
            state = HIGEFACE_RISE;
            break;
        case HIGEFACE_RISE:
            RiseStep(pos2);
            FadeIn();
            if (alpha >= 1.0f) {
                alpha = 1.0f;
                state = HIGEFACE_HOLD;
                timer = 0;
                pos2.y = 0.0f;
                pos2.z = 0.0f;
            }
            break;
        case HIGEFACE_HOLD:
            if (++timer >= 600) {
                state = HIGEFACE_END;
                timer = 0;
            }
            break;
        case HIGEFACE_END:
            alpha = 0.0f;
            Clear();
            break;
        }
        break;
    case TYPE_HANAKUSO_BAKUDAN:
        switch (state) {
        case ITEMFACE_START:
            anim = 8;
            state = ITEMFACE_FADE_IN;
            break;
        case ITEMFACE_FADE_IN:
            FadeInAndHold();
            break;
        case ITEMFACE_HOLD:
            if (++timer >= 600) {
                state = ITEMFACE_FADE_OUT;
                timer = 0;
            }
            break;
        case ITEMFACE_FADE_OUT:
            alpha = 0.0f;
            Clear();
            break;
        }
        break;
    }
}

/* state in UpdDrop. */
enum FaceDropStep {
    FACEDROP_TIP,
    FACEDROP_SHAKE,
    FACEDROP_TIP_BACK,
    FACEDROP_SETTLE
};

/* The face tips forward 60 degrees, shakes 40 frames (medium: 60) and tips back. */
void clEFacePolyEffect::UpdDrop() {
    switch (state) {
    case FACEDROP_TIP:
        rot.x += 8.0f;
        if (rot.x >= 60.0f) {
            int n = 40;
            state = FACEDROP_SHAKE;
            if (type == TYPE_DROP_MEDIUM) {
                n = 60;
            }
            sub = n;
        }
        break;
    case FACEDROP_SHAKE:
        Shake();
        if (++timer >= sub) {
            pos.x = pos.y = pos.z = 0.0f;
            state = FACEDROP_TIP_BACK;
            timer = 0;
        }
        break;
    case FACEDROP_TIP_BACK:
        rot.x -= 8.0f;
        scale += 0.07f;
        if (rot.x <= -20.0f) {
            rot.x = 0.0f;
            state = FACEDROP_SETTLE;
        }
        break;
    case FACEDROP_SETTLE:
        if (scale > 1.0f) {
            scale -= 0.1f;
        }
        if (rot.x < 0.0f) {
            rot.x += 8.0f;
        }
        if (scale <= 1.0f && rot.x >= 0.0f) {
            scale = 1.0f;
            rot.x = 0.0f;
            PSMTXIdentity(mtx[0]);
            PSMTXIdentity(mtx[1]);
            Clear();
            return;
        }
        break;
    }
    float y = pos.y;
    pos.y -= 38.0f;
    Mtx pivot;
    PSMTXIdentity(pivot);
    PSMTXTrans(pivot, 0.0f, 38.0f, 0.0f);
    MakeMtxPivot(mtx[1], pivot, scale, pos, rot);
    MakeMtxPivot(mtx[0], pivot, scale, pos, rot);
    pos.y = y;
}

/* state in UpdBounce. */
enum FaceFlipStep {
    FACEFLIP_ROLL,
    FACEFLIP_ROLL_TO_TIP,
    FACEFLIP_TIP_BACK,
    FACEFLIP_SETTLE
};

/* Somersaults for 120 frames, then rights itself. */
void clEFacePolyEffect::UpdBounce() {
    switch (state) {
    case FACEFLIP_ROLL:
        rot.x += 10.0f;
        if (rot.x >= 360.0f) {
            rot.x -= 360.0f;
        }
        if (++timer >= 120) {
            if (rot.x >= 60.0f) {
                rot.x -= 360.0f;
            }
            state = FACEFLIP_ROLL_TO_TIP;
        }
        break;
    case FACEFLIP_ROLL_TO_TIP:
        rot.x += 10.0f;
        if (rot.x >= 360.0f) {
            rot.x -= 360.0f;
        }
        if (rot.x >= 60.0f) {
            state = FACEFLIP_TIP_BACK;
        }
        break;
    case FACEFLIP_TIP_BACK:
        rot.x -= 8.0f;
        scale += 0.07f;
        if (rot.x <= -20.0f) {
            rot.x = 0.0f;
            state = FACEFLIP_SETTLE;
        }
        break;
    case FACEFLIP_SETTLE:
        if (scale > 1.0f) {
            scale -= 0.1f;
        }
        if (rot.x < 0.0f) {
            rot.x += 8.0f;
        }
        if (scale <= 1.0f && rot.x >= 0.0f) {
            scale = 1.0f;
            rot.x = 0.0f;
            Clear();
        }
        break;
    }
    MakeMtx(mtx[0], scale, pos, rot);
    MakeMtx(mtx[1], scale, pos, rot);
}

/* state in UpdSpin. */
enum FaceSpinStep {
    FACESPIN_TURN,
    FACESPIN_FINISH
};

/* Spins round for 90 frames, then to the next full turn. */
void clEFacePolyEffect::UpdSpin() {
    switch (state) {
    case FACESPIN_TURN:
        rot.y += 10.0f;
        if (rot.y >= 360.0f) {
            rot.y -= 360.0f;
        }
        if (++timer >= 90) {
            state = FACESPIN_FINISH;
        }
        break;
    case FACESPIN_FINISH:
        rot.y += 10.0f;
        if (rot.y >= 360.0f) {
            rot.y = 0.0f;
            state = FACESPIN_TURN;
            type = TYPE_NONE;
        }
        break;
    }
    MakeMtx(mtx[0], scale, pos, rot);
    MakeMtx(mtx[1], scale, pos, rot);
}

/* UpdDrop, then rolls until the kart is no longer struck. */
void clEFacePolyEffect::UpdSquash() {
    if (state >= HIGEFACE_START) {
        rot.z += 8.0f;
        if (rot.z >= 360.0f) {
            rot.z -= 360.0f;
        }
        ItemEffectBus ks = *owner->itemBus;
        if (!ks.HasFlag(4) && rot.z <= 8.0f) {
            Clear();
        }
        return;
    }
    UpdDrop();
    if (type == TYPE_NONE) {
        state = HIGEFACE_START;
    }
}

/* state in UpdStar. */
enum FaceStarStep {
    FACESTAR_SPIN,
    FACESTAR_BOUNCE,
    FACESTAR_TIP_BACK,
    FACESTAR_SETTLE
};

/* Shrinks and spins 120 frames, then bounces 30 frames. */
void clEFacePolyEffect::UpdStar() {
    switch (state) {
    case FACESTAR_SPIN:
        if (1.0f == scale) {
            scale = 0.8f;
            speed = 3.0f;
        }
        rot.z += speed;
        if (++timer >= 120) {
            rot.z = 0.0f;
            sub = 0;
            speed = -0.4f;
            timer = 30;
            state = FACESTAR_BOUNCE;
        }
        break;
    case FACESTAR_BOUNCE:
        pos.y += speed;
        speed -= 0.4f;
        if (pos.y < 1.2f) {
            speed = -speed;
        }
        if (--timer < 0) {
            pos.y = 0.0f;
            timer = 10;
            state = FACESTAR_TIP_BACK;
        }
        break;
    case FACESTAR_TIP_BACK:
        rot.x -= 6.0f;
        scale += 0.05f;
        if (rot.x <= -30.0f) {
            rot.x = 0.0f;
            state = FACESTAR_SETTLE;
        }
        break;
    case FACESTAR_SETTLE:
        if (scale > 1.0f) {
            scale -= 0.05f;
        }
        if (rot.x < 0.0f) {
            rot.x += 6.0f;
        }
        if (scale <= 1.0f && rot.x >= 0.0f) {
            scale = 1.0f;
            rot.x = 0.0f;
            Clear();
        }
        break;
    }
    MakeMtx(mtx[0], scale, pos, rot);
    MakeMtx(mtx[1], scale, pos, rot);
}

/* Tips forward 65 degrees, shakes 60 frames, then tips back growing. */
void clEFacePolyEffect::UpdBanana() {
    switch (state) {
    case BANANAFACE_TIP:
        rot.x += 10.0f;
        if (rot.x >= 65.0f) {
            rot.x = 65.0f;
            timer = 0;
            state = BANANAFACE_SHAKE;
        }
        break;
    case BANANAFACE_SHAKE:
        Shake();
        if (++timer >= 60) {
            timer = 0;
            pos.x = pos.y = pos.z = 0.0f;
            state = BANANAFACE_REAR;
        }
        break;
    case BANANAFACE_REAR:
        rot.x -= 6.0f;
        scale += 0.05f;
        if (rot.x <= 0.0f) {
            sub = 1;
        }
        if (rot.x <= -30.0f) {
            rot.x = 0.0f;
            state = BANANAFACE_SETTLE;
        }
        break;
    case BANANAFACE_SETTLE:
        if (scale > 1.0f) {
            scale -= 0.05f;
        }
        if (rot.x < 0.0f) {
            rot.x += 6.0f;
        }
        if (scale <= 1.0f && rot.x >= 0.0f) {
            scale = 1.0f;
            rot.x = 0.0f;
            Clear();
            return;
        }
        break;
    }
    if (sub == 0) {
        Vec3c r(rot);
        Vec3c p(pos);
        p.y = -(38.0f * (r.x / 65.0f) - p.y);
        r.x *= 0.9f;
        MakeMtx(mtx[1], scale, p, r);
        r.x = 1.1f * -rot.x;
        MakeMtx(mtx[0], scale, p, r);
        return;
    }
    MakeMtx(mtx[0], scale, pos, rot);
    MakeMtx(mtx[1], scale, pos, rot);
}

/* Shakes 50 frames, then rears back growing and settles. */
void clEFacePolyEffect::UpdWobble() {
    switch (state) {
    case WOBBLEFACE_SHAKE:
        Shake();
        if (++timer >= 50) {
            pos.x = pos.y = pos.z = 0.0f;
            state = WOBBLEFACE_REAR;
            timer = 0;
        }
        break;
    case WOBBLEFACE_REAR:
        rot.x -= 8.0f;
        scale += 0.07f;
        if (rot.x <= -20.0f) {
            rot.x = 0.0f;
            state = WOBBLEFACE_SETTLE;
        }
        break;
    case WOBBLEFACE_SETTLE:
        if (scale > 1.0f) {
            scale -= 0.1f;
        }
        if (rot.x < 0.0f) {
            rot.x += 8.0f;
        }
        if (scale <= 1.0f && rot.x >= 0.0f) {
            scale = 1.0f;
            rot.x = 0.0f;
            PSMTXIdentity(mtx[0]);
            PSMTXIdentity(mtx[1]);
            Clear();
            return;
        }
        break;
    }
    MakeMtx(mtx[1], scale, pos, rot);
    MakeMtx(mtx[0], scale, pos, rot);
}

/* Plain static helpers: generated where they are defined (in reverse,
 * under -inline deferred), so their constants are pooled here, then
 * inlined into Update. */
void clEFacePolyEffect::FadeOutSlow() { alpha -= 1.0f / 30.0f; }

void clEFacePolyEffect::FadeOutFast() { alpha -= 0.04f; }

/* The scribble pen or the giant pencil draws on the face, which then keeps
 * the scribble for 600 frames. Bug: the pen's tilt, 210 or 150, is given in
 * degrees to PSMTXRotRad, which takes radians. */
void clEFacePolyEffect::UpdSlide() {
    switch (state) {
    case SLIDEFACE_PEN:
        switch (sub) {
        case PENFACE_START:
            timer = 0;
            if (type == TYPE_RAKUGAKI_PEN) {
                mode = PEN_RAKUGAKI;
                pos2 = sPosA;
                penScale = 1.5f;
                sub = PENFACE_DRAW;
            } else {
                mode = PEN_PENCIL;
                pos2 = sPosB;
                penScale = 1.5f;
                sub = PENFACE_SWING;
            }
            break;
        case PENFACE_DRAW:
            if (done == 1) {
                state = SLIDEFACE_DRAWN;
                mode = PEN_NONE;
                anim = 2;
            }
            break;
        case PENFACE_SWING:
            pos2.x = 20.0f * LUTTrig_SinDeg(7.0f * timer) + sPosB.x;
            pos2.y -= 0.3f;
            if (++timer >= 120) {
                timer = 0;
                sub = PENFACE_LEAVE;
            }
            break;
        case PENFACE_LEAVE:
            penScale -= 0.02f;
            pos2.x += 0.1f;
            if (++timer >= 30) {
                state = SLIDEFACE_DRAWN;
                timer = 0;
                mode = PEN_NONE;
                anim = 3;
            }
            break;
        }
        break;
    case SLIDEFACE_DRAWN:
        if (++timer >= 600) {
            Clear();
            return;
        }
        break;
    }
    if (mode != PEN_NONE) {
        Mtx sc, rot;
        PSMTXRotRad(rot, 'X', type == TYPE_RAKUGAKI_PEN ? 210.0f : 150.0f);
        PSMTXScale(sc, penScale, penScale, penScale);
        PSMTXTrans(penMtx, pos2.x, pos2.y, pos2.z);
        PSMTXConcat(rot, sc, sc);
        PSMTXConcat(penMtx, sc, penMtx);
    }
}

void clEFacePolyEffect::FadeIn() { alpha += 0.025f; }

static void RiseStep(Vec3c &v) {
    v.z += -0.25f;
    v.y += 0.75f;
}

static void RiseStart(Vec3c &v) {
    v.z = 10.0f;
    v.y = -30.0f;
}

clEFacePoly::clEFacePoly(KartDriver *o, int name, int photo, int emblem) {
    hasPal = 0;
    nameRes = name;
    photoRes = photo;
    emblemRes = emblem;
    scale = 0.0f;
    palIdx = 0;
    kart = o;
    effect = 0;
    effect = new clEFacePolyEffect(o);
    pos.x = pos.y = pos.z = 0.0f;
    models[0] = new clNormal3D("it_j_00_rakugaki_pen.dat", 0);
    models[1] = new clNormal3D("it_v_02_pencil.dat", 0);
    PreloadResource(RES_CP_CROWN);
    PreloadResource(RES_CP_FACE_MARIO);
    PreloadResource(RES_CP_MARIO_CAP);
    PreloadResource(nameRes);
    PreloadResource(photoRes);
    hasPal = FaceEffect_IsEmblemId(nameRes);
    if (hasPal) {
        palIdx = FaceEffect_EmblemIndex(nameRes);
    }
}

clEFacePoly::~clEFacePoly() {
    for (int i = 0; i < 2; i++) {
        if (models[i]) {
            delete models[i];
            models[i] = 0;
        }
    }
    /* Bug: releases sFaceSprites[12] (an empty entry) 12 times, where
     * sFaceSprites[i] was surely meant, so the face sprites stay loaded. */
    for (int i = 0; i < 12; i++) {
        ReleaseResource(sFaceSprites[12]);
    }
    if (effect) {
        delete effect;
        effect = 0;
    }
    if (hasPal) {
        int idx = palIdx;
        if (idx >= 0 && idx < 10) {
            PalSlot *s = &sPalSlots[idx];
            if (s->free) {
                if (sPalSlots[idx].pal) {
                    TEXReleasePalette(&sPalSlots[idx].pal);
                    sPalSlots[idx].pal = 0;
                }
                if (sPalSlots[idx].data) {
                    operator delete[](sPalSlots[idx].data);
                    sPalSlots[idx].data = 0;
                }
                s->free = 1;
            }
        }
    }
    ReleaseFacePalettes();
}

void clEFacePoly::Update() {
    if (kart) {
        effect->Update();
    }
}

/* Drawing. -inline deferred emits the functions below first. */
typedef Vec FaceDrawVec;
typedef Mtx FaceMtx;
union FaceDrawPipe { float f32; unsigned int u32; };
#include "game/types/at_address.h"
#include "game/ResourceTable.h"
#include "dolphin/gx/GXVert.h"
/* The face quads write their vertices through a float temporary `f`: with
 * GXPosition3f32 / GXColor1u32 / GXTexCoord2f32, or with the stores written
 * straight to GXWGFifo, the loads are scheduled differently (tried 2026-12-27). */
#define FIFO GXWGFifo
#include "game/clGame.h"
#include "game/clNormal3D.h"
extern "C" {
#include <dolphin/gx.h>
#include "sysdolphin/baselib/state.h"
#include "sysdolphin/baselib/cobj.h"
}

/* Transforms the two quads of the face by their two matrices: the plain
 * quads without a photo, the paletted photo's or the standard photo's. */
static inline void BuildFaceQuads(clEFacePoly *self, FaceDrawVec *vertexBase, const FaceDrawVec *alternateBase,
                                  FaceMtx *world) {
    FaceMtx *matrix;
    const FaceDrawVec *standard;
    const FaceDrawVec *alternate;
    const FaceDrawVec *normal;
    FaceDrawVec *out;
    const FaceDrawVec *s, *a, *n;
    out = vertexBase;
    normal = sQuadNormal;
    alternate = alternateBase;
    standard = sQuadStandard;
    matrix = world;
    for (int i = 0; i < 2; ++i) {
        int j;
        FaceDrawVec *q = out;
        n = normal;
        a = alternate;
        s = standard;
        for (j = 0; j < 4; ++j) {
            if (self->photoRes < 0) {
                PSMTXMultVec(*matrix, n, q);
            } else if (self->hasPal == 1) {
                PSMTXMultVec(*matrix, a, q);
            } else {
                PSMTXMultVec(*matrix, s, q);
            }
            ++q;
            ++n;
            ++a;
            ++s;
        }
        out += 4;
        normal += 4;
        alternate += 4;
        standard += 4;
        ++matrix;
    }
}
/* Transforms the two quads by their two matrices. */
static void TransformQuads(FaceDrawVec *vertices, const FaceDrawVec *quads, FaceMtx *world, int &i, int &j) {
    FaceMtx *matrix;
    const FaceDrawVec *src = quads;
    matrix = world;
    FaceDrawVec *out = vertices;
    for (i = 0; i < 2; ++i) {
        const FaceDrawVec *p;
        FaceDrawVec *q = out;
        p = src;
        for (j = 0; j < 4; ++j) {
            PSMTXMultVec(*matrix, p, q);
            ++q;
            ++p;
        }
        out += 4;
        src += 4;
        ++matrix;
    }
}
/* UVs of the two quads from rect (left, top, right, bottom): the upper
 * quad from the middle line up to the top, the lower from the bottom up to
 * the middle. */
static void FillFaceUV(float *uv, const float *rect) {
    float mid = 0.5f * (rect[3] - rect[1]) + rect[1];
    uv[0] = rect[0];
    uv[1] = mid;
    uv[2] = rect[2];
    uv[3] = mid;
    uv[4] = rect[2];
    uv[5] = rect[1];
    uv[6] = rect[0];
    uv[7] = rect[1];
    uv[8] = rect[0];
    uv[9] = rect[3];
    uv[10] = rect[2];
    uv[11] = rect[3];
    uv[12] = rect[2];
    uv[13] = mid;
    uv[14] = rect[0];
    uv[15] = mid;
}

/* The same UVs as FillFaceUV (a second copy, written with locals); the
 * name is ours. */
static void FillFaceUVExpanded(float *uv, const float *rect) {
    float bottom, left, mid, right;
    float top = rect[1];
    bottom = rect[3];
    left = rect[0];
    mid = 0.5f * (bottom - top) + top;
    right = rect[2];
    uv[0] = left;
    uv[1] = mid;
    uv[2] = right;
    uv[3] = mid;
    uv[4] = right;
    uv[5] = top;
    uv[6] = left;
    uv[7] = top;
    uv[8] = left;
    uv[9] = bottom;
    uv[10] = right;
    uv[11] = bottom;
    uv[12] = right;
    uv[13] = mid;
    uv[14] = left;
    uv[15] = mid;
}

/* The same with the offset doubled. */
static void FillDisplacedFaceUV(float *uv, const float *rect, FaceDrawVec *offset) {
    FillFaceUVExpanded(uv, rect);
    offset->x += offset->x;
    offset->z += offset->z;
}

/* UVs of one quad covering the whole rect. */
static void FillTopFaceUV(float *uv, const float *rect) {
    float top, left, right;
    left = rect[0];
    float bottom = rect[3];
    right = rect[2];
    top = rect[1];
    uv[0] = left;
    uv[1] = bottom;
    uv[2] = right;
    uv[3] = bottom;
    uv[4] = right;
    uv[5] = top;
    uv[6] = left;
    uv[7] = top;
}

/* Sends one quad, shifted by offset's x and z, with one colour and its UVs.
 * DrawFaceQuadPlain is the same without the shift. */
static void DrawFaceQuad(FaceDrawVec *p, float *uv, FaceDrawVec *offset, unsigned int color) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    float z, x;
    x = offset->x;
    z = offset->z;
    for (int k = 0; k < 4; ++k) {
        float f = x + p[k].x;
        FIFO.f32 = f;
        f = p[k].y;
        FIFO.f32 = f;
        f = z + p[k].z;
        FIFO.f32 = f;
        FIFO.u32 = color;
        f = uv[k * 2];
        FIFO.f32 = f;
        f = uv[k * 2 + 1];
        FIFO.f32 = f;
    }
}
/* One quad in a single colour (offset is not used). */
static void DrawFaceQuadPlain(FaceDrawVec *p, float *uv, FaceDrawVec *offset, unsigned int color) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (int k = 0; k < 4; ++k) {
        float f = p[k].x;
        FIFO.f32 = f;
        f = p[k].y;
        FIFO.f32 = f;
        f = p[k].z;
        FIFO.f32 = f;
        FIFO.u32 = color;
        f = uv[k * 2];
        FIFO.f32 = f;
        f = uv[k * 2 + 1];
        FIFO.f32 = f;
    }
}

static void DrawPlainQuads(FaceDrawVec *&draw, float *tex, FaceDrawVec *offset, int &i) {
    for (i = 0; i < 2; ++i) {
        DrawFaceQuadPlain(draw, tex, offset, 0xffffffff);
        tex += 8;
        draw += 4;
    }
}
static void DrawQuads(FaceDrawVec *&draw, float *tex, FaceDrawVec *offset, int &i) {
    for (i = 0; i < 2; ++i) {
        DrawFaceQuad(draw, tex, offset, 0xffffffff);
        tex += 8;
        draw += 4;
    }
}
/* A matrix by its rows. The class is assumed: built by value from the local
 * `source`, it keeps that a variable of its own, the one neighbour more that
 * colours DrawPoly's `kind` ahead of `this`. */
struct FaceMtxRef {
    float (*rows)[4];
    FaceMtxRef(float (*matrix)[4]) : rows(matrix) {}
};
/* Transforms the overlay quads by each effect matrix raised by the rise
 * offset, then scaled and moved. */
static void BuildOverlayQuads(clEFacePoly *self, FaceDrawVec *vertexBase, const FaceDrawVec *&alternateBase,
                                     FaceMtx scale, FaceMtx translation, FaceMtx temporary, FaceMtx copy) {
    int j;
    int i;
    FaceDrawVec *dstRow = vertexBase;
    int matrixOffset;
    for (i = 0, matrixOffset = 0; i < 2; ++i) {
        float(*source)[4] = ((clEFacePolyEffect *)((char *)self->effect + matrixOffset))->mtx[0];
        PSMTXCopy(FaceMtxRef(source).rows, copy);
        Vec3c localOffset(self->effect->riseOffset);
        copy[0][3] += localOffset.x;
        copy[1][3] += localOffset.y;
        copy[2][3] += localOffset.z;
        PSMTXConcat(scale, copy, temporary);
        PSMTXConcat(translation, temporary, temporary);
        const FaceDrawVec *p;
        FaceDrawVec *q = dstRow;
        p = alternateBase;
        for (j = 0; j < 4; ++j) {
            PSMTXMultVec(temporary, p, q);
            ++q;
            ++p;
        }
        matrixOffset += sizeof(FaceMtx);
        dstRow += 4;
        alternateBase += 4;
    }
}
static void DrawCachedQuads(FaceDrawVec *&vertexBase, float *&uvBase, FaceDrawVec *offset, unsigned int color) {
    for (int i = 0; i < 2; ++i) {
        DrawFaceQuad(vertexBase, uvBase, offset, color);
        uvBase += 8;
        vertexBase += 4;
    }
}
void clEFacePoly::Draw() { DrawPoly(); }

/* The pen or the pencil that scribbles on the face, while it is out. */
inline void clEFacePoly::DrawPen(const int &pen, FaceMtx &projection, FaceMtx &translation, FaceMtx &temporary) {
    if (pen != clEFacePolyEffect::PEN_NONE) {
        float frame = ++timer;
        if (pen == clEFacePolyEffect::PEN_RAKUGAKI) {
            frame += 360.0f;
        }
        PSMTXConcat(projection, effect->penMtx, temporary);
        PSMTXConcat(translation, temporary, temporary);
        models[pen]->SetAnimBinding(temporary);
        models[pen]->SetAnimFrame(frame);
        if (pen == clEFacePolyEffect::PEN_RAKUGAKI) {
            models[pen]->Exec();
            if (timer >= 160) {
                effect->done = 1;
            }
        } else if (pen == clEFacePolyEffect::PEN_PENCIL) {
            models[pen]->Exec();
            if (timer >= 360) {
                effect->done = 1;
            }
        }
        models[pen]->DriveAnimMatrix();
        models[pen]->RenderJObjTree(7);
    }
}

/* The quad writers are loops over the four vertices, unrolled by the compiler,
 * with one float for every value written. */
void clEFacePoly::DrawPoly() {
    FaceDrawVec vertices[8];
    FaceMtx world[2], view, temporary, scale, translation, projection;
    float uv[16];
    FaceMtx copy;
    float rect[4];
    FaceDrawVec offset, eye;
    if (!kart) {
        return;
    }
    if (this->scale <= 0.0f) {
        if (effect->mode == clEFacePolyEffect::PEN_RAKUGAKI) {
            if (++timer >= 160) {
                effect->done = 1;
            }
        } else if (effect->mode == clEFacePolyEffect::PEN_PENCIL) {
            if (++timer >= 360) {
                effect->done = 1;
            }
        }
        return;
    }
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGB, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    GXSetCurrentMtx(GX_PNMTX0);
    HSD_CObjGetViewingMtx(GetCourseScene3D()->cobj, view);
    GXLoadPosMtxImm(view, GX_PNMTX0);
    PSMTXScale(scale, this->scale * g_faceIconScaleX, this->scale * g_faceIconScaleY, this->scale);
    PSMTXTrans(translation, pos.x, pos.y, pos.z);
    PSMTXCopy(GetCourseScene3D()->GetInvViewMatrix(), projection);
    projection[2][3] = 0.0f;
    projection[1][3] = 0.0f;
    projection[0][3] = 0.0f;
    PSMTXConcat(projection, scale, scale);
    PSMTXConcat(scale, effect->mtx[0], world[0]);
    PSMTXConcat(translation, world[0], world[0]);
    PSMTXConcat(scale, effect->mtx[1], world[1]);
    PSMTXConcat(translation, world[1], world[1]);
    offset.z = 0.0f;
    offset.y = 0.0f;
    offset.x = 0.0f;
    clCamera *scene = GetCourseScene3D();
    if (scene) {
        scene->GetEyePosition(&eye);
        offset.x = eye.x - pos.x;
        offset.z = eye.z - pos.z;
        PSVECNormalize(&offset, &offset);
        offset.x *= 0.1f;
        offset.z *= 0.1f;
    }
    if (photoRes > 0) {
        FaceDrawVec *draw = vertices;
        int i, j, quad;
        TransformQuads(draw, sQuadNormal, world, i, j);
        if (!Resource_LoadTexUV(photoRes, rect)) {
            DebugPrintf("clSprManager::SetTexture Error!! - imamura/EnmyFaceEffect.cpp, %d", 1506);
            HSD_StateInvalidate(HSD_STATE_EVERY_GROUP & ~HSD_STATE_PRIMITIVE);
            return;
        }
        FillFaceUV(uv, rect);
        DrawPlainQuads(draw, uv, &offset, quad);
    }
    if (emblemRes > 0) {
        FaceDrawVec *draw = vertices;
        int i, j, quad;
        TransformQuads(draw, sQuadRight, world, i, j);
        Resource_LoadTexUV(emblemRes, rect);
        FillFaceUV(uv, rect);
        DrawQuads(draw, uv, &offset, quad);
    }
    FaceDrawVec *vertexBase = vertices;
    float *uvBase;
    const FaceDrawVec *alternateBase = sQuadWide;
    BuildFaceQuads(this, vertexBase, alternateBase, world);
    Resource_LoadTexUV(nameRes, rect);
    uvBase = uv;
    FillDisplacedFaceUV(uvBase, rect, &offset);
    {
        FaceDrawVec *draw = vertexBase;
        float *tex = uvBase;
        for (int i = 0; i < 2; ++i) {
            DrawFaceQuad(draw, tex, &offset, 0xffffffff);
            tex += 8;
            draw += 4;
        }
    }
    if (kart->rank == 0) {
        FaceDrawVec *q = vertexBase;
        const FaceDrawVec *p = sQuadTop;
        for (int i = 0; i < 4; ++i) {
            PSMTXMultVec(world[0], p, q);
            ++q;
            ++p;
        }
        Resource_LoadTexUV(sFaceSprites[9], rect);
        FillTopFaceUV(uvBase, rect);
        offset.x += offset.x;
        offset.z += offset.z;
        DrawFaceQuad(vertexBase, uvBase, &offset, 0xffffffff);
    }
    int kind = effect->anim;
    if (kind != -1) {
        BuildOverlayQuads(this, vertexBase, alternateBase, scale, translation, temporary, copy);
        Resource_LoadTexUV(sFaceSprites[kind], rect);
        offset.x += offset.x;
        offset.z += offset.z;
        FillFaceUVExpanded(uvBase, rect);
        unsigned int color = 0xffffff00;
        color = (color & ~0xff) | ((int)(255.0f * effect->alpha) & 0xff);
        DrawCachedQuads(vertexBase, uvBase, &offset, color);
    }
    HSD_StateInvalidate(HSD_STATE_EVERY_GROUP & ~HSD_STATE_PRIMITIVE);
    GXSetCullMode(GX_CULL_BACK);
    DrawPen(effect->mode, projection, translation, temporary);
}

/*
 * fakematch (assumed function): an invented print function that only places
 * a string (matching_rules §0, 2026-12-02 12:55Z). Never called, so the
 * linker strips the code, but its format string
 * stays in .rodata between the clEFacePoly RTTI name and the model names.
 * The real body is unknown; it follows the draw function in the source
 * (its string precedes the draw function's). Tried 12-27: the text as a
 * const char array of its own lands in another section. Tried 12-28: the
 * call behind a condition that is always false, in Trigger or Draw: the
 * string goes with the call when the compiler sees that, and when it does
 * not, the test stays in the code.
 */
static void ReportLoadErrors(int line) { OSReport("Can't Load File!! - EnmyFaceEffect.cpp,&d\n", line); }

/* Start the item reaction on the face polygon and reset both models. Last in
 * the source, first in the text. */

void clEFacePoly::Trigger(int item) {
    effect->Start(item);
    for (int i = 0; i < 2; i++) {
        models[i]->SetAnimLoop();
    }
    timer = 0;
}
