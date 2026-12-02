#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void fn_8010B664(ItemObject *self, ItemWorkCommon *sub);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Item_PrepareHitRebound(ItemObject *self, void *pos, void *vel, void *timer);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *target);
extern unsigned char *ItemObject_SpawnWithAlias(int id, int alias);
extern void Vec3_Copy(void *dst, void *src);
extern void Vec3_AddNormalizedXZ(void *self, void *a, void *b);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *out, void *mtx);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(ItemObject *self, void *a, float b, float c, float d);
extern void DrawEffect_Free(void *e);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern void SpriteSlot_TickAnim(void *slot);
extern void JointByName_GetLocalMatrix4x3(void *out, void *slot, const char *name);
extern void VfxEffect_UpdateChildSpinMatrix_Helper(void *e, void *m);
extern char lbl_80331680[];

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void fn_8010BA74(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    float m[3][4];
    Vec pos;
    Vec rot;
    Vec hitVel;
    Vec kartPos;
    unsigned char *o;

    switch (self->state) {
    case 0:
        self->kind = 0x70;
        SpriteSlot_InitNonLoop(&self->sprite, 0x6B);
        self->sprite.flags = 4;
        self->hitPriority = 4;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        fn_8010B664(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            switch (self->step) {
            case 0:
                Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
                Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
                self->step++;
            case 1:
                break;
            }
            if (sub->timers[0] == 0) {
                if (sub->u00.directHit != 0) {
                    ItemHit_Dispatch(self, 0, &self->position, sub->target);
                }
                o = ItemObject_SpawnWithAlias(0x64, 0xFF);
                if (o) {
                    Vec3_Copy(o + 0xA0, &self->position);
                    *(int *)(o + 0x180) = (int)sub->owner;
                    *(int *)(o + 0x184) = (int)sub->driver;
                }
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            } else {
                hitVel = sub->anchor;
                Vec3_AddNormalizedXZ(self, &sub->vel, &hitVel);
                Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(sub->target));
                Vec3_Add_DestFirst(&self->position, &kartPos, &sub->vel);
            }
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                sub->u14.tether = 0.0f;
                sub->u18.tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(self, &sub->u14.tether, sub->u18.tetherScale, 0.087266445f, 0.087266445f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            o = ItemObject_SpawnWithAlias(0x64, 0xFF);
            if (o) {
                Vec3_Copy(o + 0xA0, &self->position);
                *(int *)(o + 0x180) = (int)sub->owner;
                *(int *)(o + 0x184) = (int)sub->driver;
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 7:
            o = ItemObject_SpawnWithAlias(0x64, 0xFF);
            if (o) {
                Vec3_Copy(o + 0xA0, &self->position);
                *(int *)(o + 0x180) = (int)sub->owner;
                *(int *)(o + 0x184) = (int)sub->driver;
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 9:
            switch (self->step) {
            case 0:
                sub->timers[0] = 10;
                self->step++;
            case 1:
                break;
            }
            if (sub->timers[0] == 0) {
                self->sprite.alpha = self->sprite.alpha - 0.05f;
                if (self->sprite.alpha < 0.0f) {
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                }
            }
            break;
        }
        break;
    case 3:
        DrawEffect_Free(sub->fx);
        sub->fx = 0;
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    SpriteSlot_TickAnim(&self->sprite);
    JointByName_GetLocalMatrix4x3(m, &self->sprite, lbl_80331680);
    VfxEffect_UpdateChildSpinMatrix_Helper(sub->fx, m);
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}
