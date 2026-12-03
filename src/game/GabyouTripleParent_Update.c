/* GabyouTripleParent_Update (0x800F4914): triple-gabyou (thumbtack) item
 * held over the kart. It shows three sprite children around a carried
 * gabyou. When released (launch == 1) it launches three
 * GabyouTripleChild objects in a spread and frees itself. */
#include "game/types/FloatTriple.h"
#include "game/types/GabyouTripleWork.h"
#include "game/types/ItemWorkCommon.h"

extern FloatTriple GabyouTripleParent_Update_rodata_8032FA1C;
extern FloatTriple GabyouTripleParent_Update_rodata_8032FA10;
extern const float lbl_806D611C;
extern const float lbl_806D60D0;
extern const float lbl_806D6120;
extern const float lbl_806D60E8;
extern ItemObject *ItemObject_AllocFromPool(void (*fn)(void));
extern ItemObject *ItemObject_AllocGabyou(void);
extern void ItemObject_NullTick(void);
extern void GabyouTripleChild_Update(void);
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_SetScale(void *slot, float s);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void SpriteSlot_TickAnim(void *slot);
extern void SpriteSlot_Container_Free(void *self);
extern void Item_RenderFlyingFromKart(ItemObject *self, ItemObject *obj, int a, float x, float y, float z);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void Mtx_Copy(void *dst, void *src);
#define WORK(o) ((ItemWorkCommon *)(o)->work)
extern void Vec3_Copy(void *dst, void *src);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void Vec2_RotateY(void *dst, void *src, float a);


void GabyouTripleParent_Update(ItemObject *self)
{
    GabyouTripleWork *sub = (GabyouTripleWork *)self->work;
    ItemObject *c;
    int i;

    switch (self->state) {
    case 0:
        self->scale = lbl_806D611C;
        self->sprite.alpha = lbl_806D60D0;
        for (i = 0; i < 3; i++) {
            sub->items[i] = ItemObject_AllocFromPool(ItemObject_NullTick);
            if (sub->items[i] != 0) {
                SpriteSlot_InitNonLoop(&sub->items[i]->sprite, 0x49);
                sub->items[i]->sprite.flags = 4;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&sub->items[i]->sprite, 1);
                SpriteSlot_SetScale(&sub->items[i]->sprite, lbl_806D60D0);
                sub->items[i]->scale = self->scale;
            }
        }
        sub->held = ItemObject_AllocGabyou();
        if (sub->held != 0) {
            sub->held->variant = 1;
        }
        self->state++;
    case 1:
        Item_RenderFlyingFromKart(self, sub->held, 1, lbl_806D6120, lbl_806D60D0, lbl_806D611C);
        if (sub->held != 0) {
            self->sprite.frame = sub->held->sprite.frame;
        }
        if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        for (i = 0; i < 3; i++) {
            if (sub->items[i] != 0) {
                sub->items[i]->sprite.animated = self->sprite.animated;
                sub->items[i]->sprite.alpha = self->sprite.alpha;
                Mtx_Copy(sub->items[i]->sprite.matrix, self->sprite.matrix);
                Vec3_Copy(&sub->items[i]->position, &self->position);
                SpriteSlot_SetAnimFrameAndApplyScale(&sub->items[i]->sprite, (signed char)(i + 1), self->sprite.frame);
                SpriteSlot_TickAnim(&sub->items[i]->sprite);
            }
        }
        if (sub->launch) {
            if (sub->launch == 1) {
                for (i = 0; i < 3; i++) {
                    c = ItemObject_AllocFromPool(GabyouTripleChild_Update);
                    if (c != 0) {
                        FloatTriple angles;
                        FloatTriple speeds;
                        c->variant = i;
                        WORK(c)->aliased = sub->aliased;
                        WORK(c)->aliasKind = sub->aliasKind;
                        Mtx44_GetTranslation_RowMajor(&c->position, KartDriver_GetJointByIdx(sub->driver, 0xC));
                        Vec3_Copy(&WORK(c)->dir, &sub->launchDir);
                        WORK(c)->owner = sub->owner;
                        WORK(c)->driver = sub->driver;
                        angles = GabyouTripleParent_Update_rodata_8032FA10;
                        speeds = GabyouTripleParent_Update_rodata_8032FA1C;
                        Item_InitLaunchFromKart(lbl_806D60E8, speeds.v[self->variant], c, 0);
                        Vec2_RotateY(&c->velocity, &c->velocity, angles.v[c->variant]);
                    }
                }
            }
            for (i = 0; i < 3; i++) {
                SpriteSlot_Container_Free(sub->items[i]);
                sub->items[i] = 0;
            }
            SpriteSlot_Container_Free(sub->held);
            sub->held = 0;
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}
