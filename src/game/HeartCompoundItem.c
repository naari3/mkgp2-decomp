/*
 * HeartCompoundItem @ 0x800F2620..0x800F2D60.
 *
 * Held "heart" compound item. Update drives a three-state machine
 * (spawn / active / release); while active it alternates between the carry
 * phase (item orbits above the holder's kart) and the release phase (glow
 * effects on every other kart holding an item, then the item drifts away).
 * `sub` is the item's common work area.
 */

#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

typedef float Mtx44[4][4];
typedef float Mtx34[3][4];

extern float BuildOrientationFromYaw(float yaw);
extern DrawEffect *DrawEffect_SpawnDirect(void *callback);
extern void Effect_CompoundRing_PlaceChildren(unsigned char *ring, Mtx34 *m, float yaw, float scale, float alpha);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern double sin(double x);
extern RaceContextSlot *GetRaceContextPtr(void);
extern void Item_DecayVelocityScalar(ItemObject *item, float k);
#ifdef __MWERKS__
extern void Item_RenderHandheldByCharacter(ItemObject *item, Vec ofs, Vec rot, int flag, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_RenderHandheldByCharacter(ItemObject *, Vec *, Vec *, int, float);
static inline void Item_RenderHandheldByCharacter_ByValue(ItemObject *item, Vec ofs, Vec rot, int flag, float scale) { Item_RenderHandheldByCharacter(item, &ofs, &rot, flag, scale); }
#define Item_RenderHandheldByCharacter Item_RenderHandheldByCharacter_ByValue
#endif
extern void ItemObject_DispatchVtable18_GetState(void *kart);
extern void JointByName_GetLocalMatrix4x3(Mtx34 *out, void *slot, const char *name);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern int KartMovement_GetCurrentItemId(void *kart);
extern void Mtx_TransposeToMtx44(Mtx44 *dst, void *src);
extern float Mtx44_GetYawOfPosZ(Mtx44 *m);
extern float Mtx44_GetYawOfPosZ_Padded(void *m);
extern void Mtx44_Inverse_GaussJordan(Mtx44 *dst, Mtx44 *src);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(void *out, Mtx44 m, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(void *, Mtx44, Vec *);
static inline void Mtx44_TransformVec3_ByValue(void *out, Mtx44 m, Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern RaceContextSlot *RaceContextSlot_GetIfAlive(RaceContextSlot *sub, int idx);
extern void SpriteSlot_Container_Free(ItemObject *item);
extern void SpriteSlot_InitNonLoop(void *slot, unsigned char id);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enable);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void SpriteSlot_TickAnim(void *slot);
extern void Effect_KartAuraCompound_Update(char *self);
extern void Effect_KartGlow_Update(DrawEffect *self);

extern const char lbl_8032F580[];
extern Vec HeartCompoundItem_TickCarryPhase_data_804216F8;
extern Vec HeartCompoundItem_TickCarryPhase_data_80421704;
extern int HeartCompoundItem_Update_data_806CF3C8;
extern float HeartCompoundItem_TickCarryPhase_data_806CF3CC;
extern float HeartCompoundItem_TickCarryPhase_data_806CF3D0;
extern float HeartCompoundItem_TickCarryPhase_data_806CF3D4;
extern float HeartCompoundItem_TickCarryPhase_data_806CF3D8;
extern const float lbl_806D6060;
extern const float lbl_806D6064;
extern const float lbl_806D6068;
extern const float lbl_806D606C;
extern const float lbl_806D6070;
extern const float lbl_806D6074;
extern const float lbl_806D6080;
extern const float lbl_806D6084;

extern const double lbl_806D6078;

#pragma exceptions on
#pragma use_lmw_stmw on

void HeartCompoundItem_TickReleasePhase(ItemObject *self, ItemWorkCommon *sub) {
    Mtx44 m;
    int i;
    RaceContextSlot *slot;
    KartDriver *kart;
    DrawEffect *eff;

    switch (self->subStep) {
    case 0:
        self->velocity.y = lbl_806D6060;
        sub->u14.f = lbl_806D6060;
        sub->u18.f = lbl_806D6060;
        sub->timers[0] = 10;
        sub->timers[1] = 20;
        if (sub->fx != 0) {
            ((DrawEffect *)sub->fx)->flags[0] = 1;
        }
        for (i = 0; i < 0x80; i++) {
            slot = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), i);
            if (slot != 0 && ((unsigned int)slot->type <= 3 || slot->type == 6)) {
                kart = slot->ownerKart;
                if (sub->driver != kart && KartMovement_GetCurrentItemId(kart) != -1) {
                    int j;

                    for (j = 0; j < 6; j++) {
                        eff = DrawEffect_SpawnDirect(Effect_KartGlow_Update);
                        eff->param[0] = lbl_806D6064 * j;
                        eff->timers[0] = 0x28;
                        eff->driver = kart;
                    }
                }
            }
        }
        self->subStep++;
    case 1:
        if (sub->timers[1] == 0) {
            for (i = 0; i < 0x80; i++) {
                slot = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), i);
                if (slot != 0 && ((unsigned int)slot->type <= 3 || slot->type == 6)) {
                    KartDriver *other = slot->ownerKart;

                    if (sub->driver != other && KartMovement_GetCurrentItemId(other) != -1) {
                        ItemObject_DispatchVtable18_GetState(other);
                    }
                }
            }
            self->subStep++;
        }
        break;
    case 2:
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    if (sub->timers[0] == 0) {
        self->velocity.y += lbl_806D6068;
    }
    sub->u14.f += self->velocity.y;
    sub->u18.f += lbl_806D606C;
    if (sub->timers[1] == 0) {
        self->sprite.alpha -= lbl_806D6070;
        if (self->sprite.alpha < lbl_806D6060) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    Item_DecayVelocityScalar(self, lbl_806D6074);
    if (sub->driver != 0) {
        Mtx_TransposeToMtx44(&m, KartDriver_GetKartRootMtx(sub->driver));
        Mtx44_TransformVec3(&self->position, m, sub->anchor);
        self->position.y += sub->u14.f;
        self->rotation.y = BuildOrientationFromYaw(sub->u18.f + Mtx44_GetYawOfPosZ(&m));
    }
}

#pragma use_lmw_stmw reset


void HeartCompoundItem_TickCarryPhase(ItemObject *self, ItemWorkCommon *sub) {
    Mtx44 m;
    Vec rot;
    Vec ofs;
    double s;

    switch (self->subStep) {
    case 0:
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.animated = 1;
        self->sprite.alpha = lbl_806D6060;
        sub->u14.f = lbl_806D6060;
        self->subStep++;
    case 1:
        sub->u14.f = BuildOrientationFromYaw(sub->u14.f + HeartCompoundItem_TickCarryPhase_data_806CF3D0);
        rot.x = HeartCompoundItem_TickCarryPhase_data_80421704.x;
        rot.y = HeartCompoundItem_TickCarryPhase_data_80421704.y;
        rot.z = HeartCompoundItem_TickCarryPhase_data_806CF3D4 * (float)sin(sub->u14.f) + HeartCompoundItem_TickCarryPhase_data_80421704.z;
        ofs.x = HeartCompoundItem_TickCarryPhase_data_804216F8.x;
        s = sin(lbl_806D6080 * sub->u14.f);
        ofs.y = HeartCompoundItem_TickCarryPhase_data_804216F8.y + (HeartCompoundItem_TickCarryPhase_data_806CF3D8 * (float)s + HeartCompoundItem_TickCarryPhase_data_806CF3D8);
        ofs.z = HeartCompoundItem_TickCarryPhase_data_804216F8.z;
        Item_RenderHandheldByCharacter(self, ofs, rot, 1, HeartCompoundItem_TickCarryPhase_data_806CF3CC);
        self->rotation.y = Mtx44_GetYawOfPosZ_Padded(self->sprite.matrix);
        if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }

        switch (sub->launch) {
        case 1:
            sub->launch = 0;
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
            self->sprite.alpha = lbl_806D6084;
            if (sub->driver != 0) {
                Mtx_TransposeToMtx44(&m, KartDriver_GetKartRootMtx(sub->driver));
                Mtx44_Inverse_GaussJordan(&m, &m);
                Mtx44_TransformVec3(&sub->anchor, m, self->position);
            }
            self->step++;
            self->subStep = 0;
            break;
        case 2:
            sub->launch = 0;
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        }
        break;
    }
}

void HeartCompoundItem_Update(ItemObject *self) {
    Mtx34 jm;
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, HeartCompoundItem_Update_data_806CF3C8);
        self->sprite.flags = 4;
        sub->fx = (unsigned char *)DrawEffect_SpawnDirect(Effect_KartAuraCompound_Update);
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            HeartCompoundItem_TickCarryPhase(self, sub);
            break;
        case 1:
            HeartCompoundItem_TickReleasePhase(self, sub);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        if (sub->fx != 0) {
            ((DrawEffect *)sub->fx)->finished = 2;
        }
        sub->fx = 0;
        sub->driver->noItems = 0;
        SpriteSlot_Container_Free(self);
        return;
    }

    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation,
                            self->scale);
    SpriteSlot_TickAnim(&self->sprite);
    if (sub->fx != 0) {
        JointByName_GetLocalMatrix4x3(&jm, &self->sprite, lbl_8032F580);
        if (self->sprite.animated) {
            Effect_CompoundRing_PlaceChildren(sub->fx, &jm, self->rotation.y,
                                              self->scale, self->sprite.alpha);
        } else {
            Effect_CompoundRing_PlaceChildren(sub->fx, &jm, self->rotation.y,
                                              self->scale, lbl_806D6060);
        }
    }
    if (sub->timers[0] != 0) {
        (sub->timers[0])--;
    }
    if (sub->timers[1] != 0) {
        (sub->timers[1])--;
    }
    if (sub->timers[2] != 0) {
        (sub->timers[2])--;
    }
    if (sub->timers[3] != 0) {
        (sub->timers[3])--;
    }
}

#pragma exceptions reset
