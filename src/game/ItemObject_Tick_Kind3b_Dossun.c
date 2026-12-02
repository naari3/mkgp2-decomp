/* ItemObject_Tick_Kind3b_Dossun (0x800EDE8C): per-frame tick of the Dossun
 * (Thwomp) item. State 1 is held/flying, state 2 dispatches on the drop
 * sub-state, sub-state 3 reels the item back to the kart's joint 13 before
 * it is retired. */
#include "game/types/ItemObject.h"
#include "game/types/DossunWork.h"
#include "game/DrawEffectAccess.h"

#include "game/types/DossunWork.h"

extern const float lbl_806D5ED0; /* 0.0 */
extern const float lbl_806D5ED4; /* 5 deg */
extern void SpriteSlot_InitNonLoop(void *slot, int id);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int on);
extern void Dossun_State1And2_HeldOrFly(ItemObject *self, DossunWork *w);
extern void Dossun_State2_Drop(ItemObject *self, DossunWork *w);
extern int Item_AdvanceTetherToJoint13(ItemObject *self, float *tether, float scale, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void Mtx44_Scale_Uniform(float dst[4][4], float src[4][4], float s);
extern void Matrix4_PreMultiplyRotX(float dst[4][4], float src[4][4], float a);
extern void Matrix4_PreMultiplyRotY(float dst[4][4], float src[4][4], float a);
extern void Matrix4_PreMultiplyRotZ(float dst[4][4], float src[4][4], float a);
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *t);

void ItemObject_Tick_Kind3b_Dossun(ItemObject *self)
{
    DossunWork *w = (DossunWork *)(self->work);

    switch (self->state) {
    case 0:
        w->active = 1;
        SpriteSlot_InitNonLoop(&self->sprite, 0x3F);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        w->buildMtx = 1;
        self->hitPriority = 4;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Dossun_State1And2_HeldOrFly(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 4:
            Dossun_State2_Drop(self, w);
            break;
        case 9:
            Dossun_State2_Drop(self, w);
            break;
        case 0:
            Dossun_State2_Drop(self, w);
            break;
        case 5:
            Dossun_State2_Drop(self, w);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, lbl_806D5ED0, lbl_806D5ED0, lbl_806D5ED0);
                self->sprite.castShadow = 0;
                w->groundY = lbl_806D5ED0;
                w->tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(self, &w->groundY, w->tetherScale, lbl_806D5ED4, lbl_806D5ED4) != 0) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }

    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    if (w->buildMtx) {
        float m[4][4];
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(m, m, self->scale);
        Matrix4_PreMultiplyRotZ(m, m, self->rotation.z);
        Matrix4_PreMultiplyRotX(m, m, self->rotation.x);
        Matrix4_PreMultiplyRotY(m, m, self->rotation.y);
        {
            Vec pos = *&self->position;
            Mtx44_Translate(m, m, &pos);
        }
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
    }
    if (w->timers[0] != 0) w->timers[0]--;
    if (w->timers[1] != 0) w->timers[1]--;
    if (w->timers[2] != 0) w->timers[2]--;
    if (w->timers[3] != 0) w->timers[3]--;
}
