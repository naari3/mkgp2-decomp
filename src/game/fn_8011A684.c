#include "game/types/ItemObject.h"
#include "game/types/Vec.h"
#include "game/types/Mtx44.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void KartShellRibbon_Update(void *e);
extern unsigned char *DrawEffect_SpawnDirect(void (*cb)(void *));
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void GabyouItem_BuildLocalTransformFromHandJoint(ItemObject *self, int flag, float a, float b, float c);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Item_InitLaunchFromKart(ItemObject *self, void *pos, float x, float y);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void fn_8011A184(ItemObject *self, unsigned char *sub);
extern void fn_80119F80(ItemObject *self, unsigned char *sub);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern char ItemObject_GetGroundTypeAt(Vec *pos, float *y, void *n);
extern int Item_AdvanceProjectileSimple(ItemObject *self, void *y, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern float Vec3_PitchTo(void *a, void *b);
extern float Vec3_HorizontalYawTo(void *from, void *to);
extern void Matrix4_Identity(Mtx44 *m);
extern void Mtx44_Scale_Uniform(Mtx44 *dst, Mtx44 *src, float s);
extern void Matrix4_PreMultiplyRotZ(Mtx44 *dst, Mtx44 *src, float a);
extern void Matrix4_PreMultiplyRotX(Mtx44 *dst, Mtx44 *src, float a);
extern void Matrix4_PreMultiplyRotY(Mtx44 *dst, Mtx44 *src, float a);
extern void Mtx44_Translate(Mtx44 *dst, Mtx44 *src, Vec *v);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, Mtx44 *src);
extern void Vec3_Copy(void *dst, void *src);
extern void Mtx_Copy(void *dst, void *src);

extern unsigned char lbl_805DF3D0[];

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void Item_TickSpinFall(ItemObject *self, unsigned char *sub)
{
    switch (self->step) {
    case 0:
        self->rotation.z = 0.785398f;
        *(unsigned int *)(sub + 0x4) = 10;
        self->step++;
    case 1:
        self->velocity.y += -0.1f;
        Item_DecayVelocityScalar(self, 2.0f);
        if (*(unsigned int *)(sub + 0x4) == 0) {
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

void fn_8011A684(ItemObject *self)
{
    unsigned char *sub = self->work;
    Mtx44 m;
    Vec tp;
    Vec g;
    unsigned char *cam;
    float pitch;
    float yaw;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x8D);
        *(unsigned char **)(sub + 0x4C) = DrawEffect_SpawnDirect(KartShellRibbon_Update);
        if (*(unsigned char **)(sub + 0x4C) != 0) {
            *(void **)(*(unsigned char **)(sub + 0x4C) + 0x11C) = *(void **)(sub + 0x98);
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
                GabyouItem_BuildLocalTransformFromHandJoint(self, 1, 0.0f, 0.0f, 1.5f);
                if (FinalLapCoinJump_CheckActiveForObject(*(void **)(sub + 0x98))) {
                    self->sprite.animated = 0;
                } else {
                    self->sprite.animated = 1;
                }
                switch (*(signed char *)(sub + 0xA0)) {
                case 1:
                    self->sprite.animated = 1;
                    self->sprite.alpha = 0.0f;
                    sub[0xA0] = 0;
                    Item_InitLaunchFromKart(self, sub + 0x34, 5.0f, 0.0f);
                    self->step++;
                    self->subStep = 0;
                    break;
                case 2:
                    sub[0xA0] = 0;
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                    break;
                default:
                    Mtx44_GetTranslation_RowMajor(sub + 0x34, KartDriver_GetJointByIdx(*(void **)(sub + 0x98), 0xC));
                    break;
                }
                break;
            }
            break;
        case 1:
            fn_8011A184(self, sub);
            break;
        }
        break;
    case 2:
        switch (self->mode) {
        case 0:
            fn_80119F80(self, sub);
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
                Vec3_Subtract_DestFirst(sub + 0x34, &self->position, &self->hitBy->position);
                *(unsigned int *)(sub + 0x4) = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 2.0f);
            if (Item_OrbitAnchorKart(self, sub + 0x34, *(unsigned int *)(sub + 0x4), 0.26179934f, 0.26179934f)) {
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
                ItemObject_GetGroundTypeAt(&g, (float *)(sub + 0x14), 0);
                *(float *)(sub + 0x14) = self->position.y - *(float *)(sub + 0x14);
                self->step++;
            case 1:
                Item_DecayVelocityScalar(self, 2.0f);
                Item_AdvanceProjectileSimple(self, sub + 0x14, 7.0f, 1.0f);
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
        if (*(unsigned char **)(sub + 0x4C) != 0) {
            (*(unsigned char **)(sub + 0x4C))[0xC9] = 1;
        }
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    cam = lbl_805DF3D0 + 0x80;
    pitch = Vec3_PitchTo(&self->position, cam);
    yaw = Vec3_HorizontalYawTo(&self->position, cam);
    Matrix4_Identity(&m);
    Mtx44_Scale_Uniform(&m, &m, self->scale);
    Matrix4_PreMultiplyRotZ(&m, &m, self->rotation.z);
    Matrix4_PreMultiplyRotX(&m, &m, pitch);
    Matrix4_PreMultiplyRotY(&m, &m, yaw);
    tp = self->position;
    Mtx44_Translate(&m, &m, &tp);
    DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, &m);
    if (*(unsigned char **)(sub + 0x4C) != 0) {
        Vec3_Copy(*(unsigned char **)(sub + 0x4C) + 0x8C, &self->position);
        Mtx_Copy(*(unsigned char **)(sub + 0x4C) + 0x48, self->sprite.matrix);
        if (self->sprite.animated != 0) {
            *(float *)(*(unsigned char **)(sub + 0x4C) + 0x2C) = self->sprite.alpha;
        } else {
            *(float *)(*(unsigned char **)(sub + 0x4C) + 0x2C) = 0.0f;
        }
    }
    ItemObject_TickTimer((unsigned int *)(sub + 0x4));
    ItemObject_TickTimer((unsigned int *)(sub + 0x8));
    ItemObject_TickTimer((unsigned int *)(sub + 0xC));
    ItemObject_TickTimer((unsigned int *)(sub + 0x10));
}
