#include "game/types/ItemObject.h"
#include "game/types/ChainShellWork.h"
#include "game/types/ChainShellWork.h"

/* ItemObject_Tick_Kind2d_ChainShellPair (0x800E5FC0): chain shell (Wanwan)
 * with its two chain children. State 1 runs the hold/throw logic
 * (ItemObject_ChainShell_GrabAndArc_Sub); state 2 plays the ending picked
 * by the end code in 0xCB (orbit the bound kart, tether back, fall and fade
 * out). Every frame the children follow the parent's null joint, scaled by
 * a keyframe curve of the parent's animation. */
#include "game/types/Vec.h"

#include "game/types/ChainScaleKey.h"

extern const char lbl_8032EA98[];
extern ChainScaleKey ItemObject_Tick_Kind2d_ChainShellPair_data_80421120[2];
extern void ItemObject_NullTick(ItemObject *self);
extern ItemObject *ItemObject_AllocFromPool(void (*fn)(ItemObject *));
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void SpriteSlot_TickAnim(void *slot);
extern void SpriteSlot_Container_Free(void *self);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void ItemObject_ChainShell_GrabAndArc_Sub(ItemObject *self, ChainShellWork *sub);
extern void ItemObject_ChainShell_BoundOrbit_Sub(ItemObject *self, ChainShellWork *sub);
extern void GetSpawnPosition(Vec *out, float x, float y, float z);
extern signed char ItemObject_GetGroundTypeAt(Vec *pos, float *outGroundY, int mode);
extern float BuildOrientationFromYaw(float yaw);
extern void Vec3_Copy(Vec *dst, const Vec *src);
extern void Vec3_Subtract_DestFirst(Vec *out, const Vec *a, const Vec *b);
extern void Vec3_Add_DestFirst(Vec *out, const Vec *a, const Vec *b);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void JointByName_GetMatrix4x4Transposed(float dst[4][4], void *slot, const char *name);
extern void Matrix4_Identity(float m[4][4]);
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
extern void Matrix4_Multiply(float a[4][4], float b[4][4], float out[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);


static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void ChainShell_FallAndFade(ItemObject *self, ChainShellWork *sub)
{
    Vec ground;
    Vec probe;
    float groundY;

    switch (self->step) {
    case 0:
        ground = self->position;
        ItemObject_GetGroundTypeAt(&ground, &sub->groundY, 0);
        if (self->mode != 5) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        self->step++;
    case 1:
        break;
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    Item_DecayVelocityScalar(self, 1.0f);
    if (self->mode == 5) {
        return;
    }
    probe = self->position;
    if (ItemObject_GetGroundTypeAt(&probe, &groundY, 0)) {
        self->position.y = self->position.y + (groundY - sub->groundY);
        sub->groundY = groundY;
    }
    self->velocity.y += -0.1f;
    switch (self->mode) {
    case 4:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - 0.052359864f);
        break;
    case 9:
        self->rotation.x = BuildOrientationFromYaw(0.052359864f + self->rotation.x);
        break;
    }
}

void ItemObject_Tick_Kind2d_ChainShellPair(ItemObject *self)
{
    float m[4][4];
    float s44[4][4];
    ChainShellWork *sub = (ChainShellWork *)(self->work);
    ChainScaleKey *k;
    float s;
    int i;
    int j;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x2D);
        self->sprite.flags = 4;
        for (i = 0; i < 2; i++) {
            sub->children[i] = ItemObject_AllocFromPool(ItemObject_NullTick);
            if (sub->children[i] != 0) {
                if (i == 0) {
                    SpriteSlot_InitNonLoop(&sub->children[i]->sprite, 0x2E);
                } else {
                    SpriteSlot_InitNonLoop(&sub->children[i]->sprite, 0x2F);
                }
                sub->children[i]->sprite.flags = 4;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&sub->children[i]->sprite, 1);
                sub->children[i]->sprite.animated = 0;
            }
        }
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        ItemObject_ChainShell_GrabAndArc_Sub(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            ItemObject_ChainShell_BoundOrbit_Sub(self, sub);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                sub->groundY = 0.0f;
                sub->u18.tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.087266445f, 0.087266445f, self, &sub->groundY) != 0) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            ChainShell_FallAndFade(self, sub);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                Vec3_Subtract_DestFirst(&sub->u34.anchor, &self->position, &self->hitBy->position);
                sub->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 1.0f);
            if (Item_OrbitAnchorKart(self, &sub->u34.anchor, sub->timers[0], 0.52359867f, 0.26179934f) != 0) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 9:
            ChainShell_FallAndFade(self, sub);
            break;
        case 5:
            ChainShell_FallAndFade(self, sub);
            break;
        }
        break;
    case 3:
        for (i = 0; i < 2; i++) {
            SpriteSlot_Container_Free(sub->children[i]);
            sub->children[i] = 0;
        }
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }

    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    SpriteSlot_TickAnim(&self->sprite);
    JointByName_GetMatrix4x4Transposed(m, &self->sprite, lbl_8032EA98);
    for (i = 0; i < 2; i++) {
        if (sub->children[i] != 0) {
            sub->children[i]->sprite.animated = self->sprite.animated;
            if (sub->children[i]->sprite.animated) {
                k = &ItemObject_Tick_Kind2d_ChainShellPair_data_80421120[i];
                s = 1.0f;
                switch (self->sprite.anim) {
                case 0:
                case 1:
                    s = k->v[0];
                    break;
                case 2:
                    if (self->sprite.frame <= k->t[0]) {
                        s = k->v[0];
                    } else if (k->t[3] <= self->sprite.frame) {
                        s = k->v[3];
                    } else {
                        for (j = 0; j < 3; j++) {
                            if (k->t[j] <= self->sprite.frame && self->sprite.frame <= k->t[j + 1]) {
                                s = (self->sprite.frame - k->t[j]) * ((k->v[j + 1] - k->v[j]) / (k->t[j + 1] - k->t[j])) + k->v[j];
                            }
                        }
                    }
                    break;
                default:
                    s = k->v[3];
                    break;
                }
                s *= 1.2f;
                Matrix4_Identity(s44);
                Mtx44_Scale_Uniform(s, s44, s44);
                Matrix4_Multiply(s44, s44, m);
                DbgScene_CopyMatrix3x4Transpose(sub->children[i]->sprite.matrix, s44);
                Vec3_Copy(&sub->children[i]->position, &self->position);
                sub->children[i]->scale = self->scale;
                sub->children[i]->sprite.alpha = self->sprite.alpha;
                SpriteSlot_TickAnim(&sub->children[i]->sprite);
            }
        }
    }
    Timer_Tick(&sub->timers[0]);
    Timer_Tick(&sub->timers[1]);
    Timer_Tick(&sub->timers[2]);
    Timer_Tick(&sub->timers[3]);
}
