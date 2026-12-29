#ifndef GAME_TYPES_VFXSLOT_H
#define GAME_TYPES_VFXSLOT_H

/* VfxSlot::kind. */
enum VfxSlotKind {
    VFXSLOT_BILLBOARD = 0x10, /* BindResourceEx */
    VFXSLOT_MODEL = 0x11
};

#include "game/types/Vec.h"
#include "game/MathLib.h"

/* An effect model slot of VfxSlot.cpp: the layout of SpriteSlot up to
 * 0x64, then its draw callback and a fixed position. */
typedef struct VfxSlot VfxSlot;
struct VfxSlot {
    /* 0x000 */ signed char flags;  /* SpriteSlotFlag; a slot with its own draw callback
                                       * may use it otherwise (TireSprite_Queue: the terrain variant) */
    /* 0x001 */ unsigned char kind;  /* enum VfxSlotKind, never read */
    /* 0x002 */ unsigned char pad_002[0x2];
    /* 0x004 */ struct cLNormal3DWrap_Slot *slot;  /* the model slot VfxSlot::BindResource acquires */
    /* 0x008 */ signed char resource;
    /* 0x009 */ unsigned char pad_009[0x1];
    /* 0x00A */ unsigned char state;  /* enum SpriteAnimState, for g_effectModelTable rows of mode 1 */
    /* 0x00B */ unsigned char pad_00B[0x1];
    /* 0x00C */ float animFrame;
    /* 0x010 */ float speed;  /* frames per tick (SetAnimSpeed) */
    /* 0x014 */ signed char visible;
    /* 0x015 */ unsigned char pad_015[0x3];
    /* 0x018 */ float alpha;
    /* 0x01C */ Vec color;
    /* 0x028 */ unsigned char pad_028[0x4];
    /* 0x02C */ float uvScroll[2];
    /* 0x034 */ float mtx[3][4];
    /* 0x064 */ void (*draw) (struct VfxSlot *self);
    /* 0x068 */ void *drawArg;  /* passed to draw instead of the slot */
    /* 0x06C */ Vec fixedPos;

    /* Draws the model with the matrix `m` (4x4, rows and columns swapped). */
    void SetMatrix(float m[4][4]) { Mtx_TransposeFromMtx44(mtx, m); }
    void SetVisible(unsigned char on) { visible = on; }
    void ResolveJoint(const char *joint);
    void SetUVScroll(float dx, float dy);
    void SetMatrixSourceEnabled(signed char enable);
    void SetScaleVec3(float x, float y, float z);
    void SetScaleUniform(float scale);
    void SetRotationZ(float rotation);
    void SetRotationXYZFromVec(Vec rot);
    void SetRotationXYZ(float x, float y, float z);
    void SetAnimSpeed(float speed);
    void SetAnimFrame(float frame);
    void Release();
    void TickAnim(int update);
    void BindResource(int resource);
    void BindResourceEx(unsigned int resource, int noBillboard = 0);
    void StartVisible();

    void SetPositionFromVec(Vec pos);
    void SetPosV(Vec v);
    void RenderIfUnmasked();
};

#endif /* GAME_TYPES_VFXSLOT_H */
