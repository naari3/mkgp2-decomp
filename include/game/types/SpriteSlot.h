#ifndef GAME_TYPES_SPRITESLOT_H
#define GAME_TYPES_SPRITESLOT_H

#include "game/types/HSD_JObj.h"
#include "game/types/Vec.h"
#include "game/MathLib.h"

/* An item or effect model with its animation state, colour, UV offset
 * and bound matrix (SpriteSlot.cpp). VfxSlot has the same first 0x64
 * bytes. */
struct clNormal3D;
typedef struct SpriteSlot SpriteSlot;

/* SpriteSlot::state, set by SpriteSlot::TickAnim when the frame reaches the
 * end of the animation row: a row whose `once` is 0 goes to WRAP and starts
 * over on the next tick, a `once` row stops at its end (DONE). */
enum SpriteAnimState {
    SPRITE_ANIM_PLAYING = 0,
    SPRITE_ANIM_DONE = 1,
    SPRITE_ANIM_WRAP = 2
};

/* SpriteSlot::flags and VfxSlot::flags. */
enum SpriteSlotFlag {
    SPRITE_ALWAYS_VISIBLE = 1, /* no frustum test, and sorted without depth bias */
    SPRITE_HIDDEN = 2,
    SPRITE_OWN_ANIM = 4,       /* the item's tick runs TickAnim itself, not the item manager */
    SPRITE_FIXED_POS = 8       /* VfxSlot only: placed at fixedPos */
};
struct SpriteAnimEntry;
struct SpriteSlot {
    /* 0x000 */ unsigned char flags;  /* SpriteSlotFlag */
    /* 0x001 */ unsigned char mode;  /* 0 = SpriteSlot::InitBillboard, 1 = SpriteSlot::Init; never read */
    /* 0x004 */ struct clNormal3D *object;  /* the model */
    /* 0x008 */ unsigned char modelIndex;  /* row of g_itemDescriptorTable */
    /* 0x009 */ signed char anim;
    /* 0x00A */ signed char state;  /* SpriteAnimState */
    /* 0x00C */ float frame;
    /* 0x010 */ float speed;
    /* 0x014 */ signed char shown;  /* 0: the model is neither animated nor drawn (VfxSlot::visible) */
    /* 0x018 */ float alpha;
    /* 0x01C */ Vec color;  /* red, green, blue; 1 is the model's own */
    /* 0x028 */ signed char castShadow;  /* item objects: draw the ground shadow */
    /* 0x02C */ float translate_dx;
    /* 0x030 */ float translate_dy;
    /* 0x034 */ float matrix[3][4];  /* SpriteSlot::SetMatrixSourceEnabled */

    /* Draws the model with the matrix `m` (4x4, rows and columns swapped). */
    void SetMatrix(float m[4][4]) { Mtx_TransposeFromMtx44(matrix, m); }
    void SetSpeed(float speed);
    void SetAnim(signed char anim, float frame = 0.0f);
    void ClearAnimSpeed();
    void SetMatrixSourceEnabled(signed char enabled);
    void SetTranslateDxDy(float dx, float dy);
    void SetJointScaleByName(const char *name, float x, float y, float z);
    void SetJointVisibilityByName(const char *name, int flag, signed char hide);
    void HideJoint(const char *name) { SetJointVisibilityByName(name, JOBJ_HIDDEN, 1); }
    void ShowJoint(const char *name) { SetJointVisibilityByName(name, JOBJ_HIDDEN, 0); }
    void SetTransform(Vec position, Vec rotation, float scale);
    void SetScaleUniform(float scale);
    void SetScaleXYZ(float x, float y, float z);
    void SetRotationQuatFromVec(Vec v);
    void SetRotationQuat(float x, float y, float z);
    void SetPositionFromVec(Vec v);
    void SetPosition(float x, float y, float z);
    void Destroy();
    void RegisterDraw();
    void TickAnim();
    void AdvanceFrame();
    void InitBillboard(unsigned char modelIndex);
    void StartFirstAnim();
    void Init(unsigned char modelIndex);

    void BuildJoint12EulerTransform(struct KartDriver *driver, Vec offset, Vec euler, float scale);
    SpriteAnimEntry *GetAnim();
    float GetFrame();
};

#endif /* GAME_TYPES_SPRITESLOT_H */
