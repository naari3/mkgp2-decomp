#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/types/Mtx44.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void KartShellRibbon_Update(void *e);
extern unsigned char *DrawEffect_SpawnDirect(void (*cb)(void *));
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void Item_OjamaFrame_Homing(ItemObject *self, ItemWorkCommon *sub);
extern void Item_OjamaFrame_OrbitKart(ItemObject *self, ItemWorkCommon *sub);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern char ItemObject_GetGroundTypeAt(Vec *pos, float *y, void *n);
extern int Item_AdvanceProjectileSimple(float a, float b, ItemObject *self, void *y);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern float Vec3_PitchTo(void *a, void *b);
extern float Vec3_HorizontalYawTo(void *from, void *to);
extern void Matrix4_Identity(Mtx44 *m);
extern void Mtx44_Scale_Uniform(float s, Mtx44 *dst, Mtx44 *src);
extern void Matrix4_PreMultiplyRotZ(float a, Mtx44 *dst, Mtx44 *src);
extern void Matrix4_PreMultiplyRotX(float a, Mtx44 *dst, Mtx44 *src);
extern void Matrix4_PreMultiplyRotY(float a, Mtx44 *dst, Mtx44 *src);
extern void Mtx44_Translate(Mtx44 *dst, Mtx44 *src, Vec *v);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, Mtx44 *src);
extern void Vec3_Copy(void *dst, void *src);
extern void Mtx_Copy(void *dst, void *src);

#include "game/types/CameraView.h"
extern CameraView lbl_805DF3D0;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void Item_TickSpinFall(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case 0:
        self->rotation.z = 0.785398f;
        sub->timers[0] = 10;
        self->step++;
    case 1:
        self->velocity.y += -0.1f;
        Item_DecayVelocityScalar(self, 2.0f);
        if (sub->timers[0] == 0) {
            self->sprite.alpha = self->sprite.alpha - 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
        }
        break;
    }
}

void Item_Tick_OjamaFrame(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Mtx44 m;
    Vec tp;
    Vec g;
    Vec *cam;
    float pitch;
    float yaw;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x8D);
        sub->fx = DrawEffect_SpawnDirect(KartShellRibbon_Update);
        if (sub->fx != 0) {
            *(void **)(sub->fx + 0x11C) = sub->driver;
        }
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            switch (self->subStep) {
            case 0:
                self->sprite.animated = 1;
                self->sprite.alpha = 0.0f;
                self->subStep++;
            case 1:
                GabyouItem_BuildLocalTransformFromHandJoint(0.0f, 0.0f, 1.5f, self, 1);
                if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                    self->sprite.animated = 0;
                } else {
                    self->sprite.animated = 1;
                }
                switch (sub->launch) {
                case 1:
                    self->sprite.animated = 1;
                    self->sprite.alpha = 0.0f;
                    sub->launch = 0;
                    Item_InitLaunchFromKart(5.0f, 0.0f, self, &sub->anchor);
                    self->step++;
                    self->subStep = 0;
                    break;
                case 2:
                    sub->launch = 0;
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                    break;
                default:
                    Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 0xC));
                    break;
                }
                break;
            }
            break;
        case 1:
            Item_OjamaFrame_Homing(self, sub);
            break;
        }
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item_OjamaFrame_OrbitKart(self, sub);
            break;
        case 1:
            Item_TickSpinFall(self, sub);
            break;
        case 4:
            Item_TickSpinFall(self, sub);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
                sub->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 2.0f);
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Item_TickSpinFall(self, sub);
            break;
        case 5:
            switch (self->step) {
            case 0:
                g = self->position;
                ItemObject_GetGroundTypeAt(&g, &sub->u14.groundY, 0);
                sub->u14.groundY = self->position.y - sub->u14.groundY;
                self->step++;
            case 1:
                Item_DecayVelocityScalar(self, 2.0f);
                Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY);
                self->sprite.alpha = self->sprite.alpha - 0.1f;
                if (self->sprite.alpha < 0.0f) {
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                }
                break;
            }
            break;
        }
        break;
    case 3:
        if (sub->fx != 0) {
            (sub->fx)[0xC9] = 1;
        }
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    cam = &lbl_805DF3D0.eye;
    pitch = Vec3_PitchTo(&self->position, cam);
    yaw = Vec3_HorizontalYawTo(&self->position, cam);
    Matrix4_Identity(&m);
    Mtx44_Scale_Uniform(self->scale, &m, &m);
    Matrix4_PreMultiplyRotZ(self->rotation.z, &m, &m);
    Matrix4_PreMultiplyRotX(pitch, &m, &m);
    Matrix4_PreMultiplyRotY(yaw, &m, &m);
    tp = self->position;
    Mtx44_Translate(&m, &m, &tp);
    DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, &m);
    if (sub->fx != 0) {
        Vec3_Copy(sub->fx + 0x8C, &self->position);
        Mtx_Copy(sub->fx + 0x48, self->sprite.matrix);
        if (self->sprite.animated != 0) {
            *(float *)(sub->fx + 0x2C) = self->sprite.alpha;
        } else {
            *(float *)(sub->fx + 0x2C) = 0.0f;
        }
    }
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}
