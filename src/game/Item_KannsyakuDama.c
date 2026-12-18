#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/types/ItemBendParam.h"

extern float KartFxParam_GetConst1p5(void *kart);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void KartDriver_TransformWorldToLocalY0(void *dst, Vec *src, void *kart);
extern float Vec3_ToYaw(void *v);
extern void Item_BendVelocityByGroundProbe(void *vel, Vec *pos, float yaw, float speed, float pitch);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemHitRegistry_AddEntry(ItemObject *self);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, int flag);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void RaceVoice_OnItemResult4(void *kart, void *target);
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec *pos, Vec *v);
extern void ItemHit_Dispatch(ItemObject *self, int a, int b, int c);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void Item_ComputeBiasedTargetPos(void *dst, Vec *pos, void *target);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
extern void Item_BounceOffWall(float k1, float k2, ItemObject *self, Vec *n, int a, int b);
extern char ItemObject_GetGroundTypeAt(Vec *pos, float *y, Vec *n);
extern float Item_ProbeForwardGroundPitch(Vec *pos, float yaw, float a, float b);
extern void Vec3_OrthoProjectThenScaleByLen(void *dst, Vec *v, Vec *n);
extern void Vec3_Scale(float k, void *dst, void *src);
extern float Vec3_Magnitude_Wrapper(void *v);
extern unsigned char ItemHitRegistry_RemoveEntry(ItemObject *self, int id, int flag);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *);

ItemBendParam g_kannsyakuDamaPieceBends[7] = {
    { -0.12217302f, 0.20943946f, 0.0f },
    { -0.14835295f, 0.13962631f, 0.0f },
    { -0.17453289f, 0.069813155f, 0.0f },
    { -0.069813155f, 0.0f, 0.0f },
    { -0.017453289f, -0.069813155f, 0.0f },
    { -0.09599309f, -0.13962631f, 0.0f },
    { -0.043633223f, -0.20943946f, 0.0f }
};

void Item_KannsyakuDama_PieceFlight(ItemObject *self, ItemWorkCommon *sub)
{
    Vec n;
    Vec local;
    Vec bend;
    Vec apPos;
    Vec apVel;
    Vec bias;
    Vec wall;
    Vec gpos;
    Vec ppos;
    Vec vel;
    Vec nrm2;
    float gy;
    int hit;
    float pitch;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:

    switch (self->subStep) {
    case 0:
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->scale = 0.8f * KartFxParam_GetConst1p5(sub->driver);
        Mtx44_GetTranslation_RowMajor(&self->position, KartDriver_GetJointByIdx(sub->driver, 0xC));
        local = self->position;
        KartDriver_TransformWorldToLocalY0(&self->position, &local, sub->driver);
        bend = self->position;
        Item_BendVelocityByGroundProbe(&self->velocity, &bend, Vec3_ToYaw(&sub->dir), 5.0f,
                                       g_kannsyakuDamaPieceBends[self->variant].a);
        Vec2_RotateY(&self->velocity, &self->velocity, g_kannsyakuDamaPieceBends[self->variant].b);
        self->rotation.y = Vec3_ToYaw(&self->velocity);
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 1;
        self->sprite.castShadow = 1;
        sub->timers[0] = 900;
        ItemHitRegistry_AddEntry(self);
        sub->timers[1] = 0;
        self->subStep++;
    case 1:
        self->velocity.y += -0.1f;
        Item_HomingScanAndSteer(self, &self->rotation.y, 1);
        break;
    case 2:
        break;
    }

    Item_DecayVelocityScalar(self, 2.0f);
    hit = ItemCollision_Check(self);
    switch (hit) {
    case 1:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 0);
    case 2:
        if (hit == 2) {
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        }
    case 3:
        if (hit == 3) {
            RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
        }
        if (self->subStep == 1 && hit == 3) {
            sub->homing = 0;
            apVel = self->velocity;
            apPos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &apPos, &apVel);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[1] = 5;
            break;
        }
        if (hit == 1) {
            ItemHit_Dispatch(self, 0, 0, 0);
        }
        sub->target = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        bias = self->position;
        Item_ComputeBiasedTargetPos(&self->position, &bias, sub->target);
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->state = 2;
        self->step = 0;
        self->mode = 0;
        return;
    case 4:
        RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
        sub->target = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->state = 2;
        self->step = 0;
        self->mode = 3;
        return;
    case 5:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }

    if (sub->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if ((signed char)self->hitState == 2) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        if ((signed char)self->hitSource == 1) {
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            self->state = 2;
            self->step = 0;
            self->mode = 4;
            return;
        }
        self->state = 2;
        self->step = 0;
        self->mode = 6;
        return;
    }
    if (self->subStep == 1) {
        if (Item_CheckWallCollision(self, &n, 0)) {
            wall = n;
            Item_BounceOffWall(0.2f, 0.0f, self, &wall, 0, 0);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
        }
        gpos = self->position;
        if (ItemObject_GetGroundTypeAt(&gpos, &gy, &n)) {
            if (self->position.y < 1.5f * self->scale + gy) {
                self->position.y = 1.5f * self->scale + gy;
                ppos = self->position;
                pitch = Item_ProbeForwardGroundPitch(&ppos, self->rotation.y, 1.0f,
                                                     1.5f * self->scale);
                GetSpawnPosition(&n, 0.0f, 1.0f, 0.0f);
                Vec2_RotateX(&n, &n, pitch);
                Vec2_RotateY(&n, &n, self->rotation.y);
                nrm2 = n;
                vel = self->velocity;
                Vec3_OrthoProjectThenScaleByLen(&self->velocity, &vel, &nrm2);
                Vec3_Scale(0.5f, &self->velocity, &self->velocity);
                if (Vec3_Magnitude_Wrapper(&self->velocity) < 1.0f) {
                    GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                    self->subStep = 2;
                }
            }
        } else {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
    }
    if (ItemHitRegistry_RemoveEntry(self, (int)sub->timers[0], 0)) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        if (self->variant == 0) {
            ItemObject_DecrementCategoryBudget(self);
        }
        SpriteSlot_Container_Free(self);
    }
    }
}

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Item_KannsyakuDama_PieceFlight(ItemObject *self, ItemWorkCommon *sub);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);
extern unsigned char *DrawEffect_SpawnDirect(void *fn);
extern void Effect_KartAttach_Res59_Update(void);
extern void Vec3_Copy(void *dst, void *src);
extern int Item_AdvanceTetherToJoint13(float b, float c, float d, ItemObject *self, void *a);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern unsigned char g_kannsyakuDamaSpriteAnims[4];

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_KannsyakuDama_PieceTick(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;
    Vec se0;
    Vec se4;
    unsigned char *e;
    int cb;

    switch (self->state) {
    case 0:
        self->kind = 0x69;
        SpriteSlot_InitNonLoop(&self->sprite, g_kannsyakuDamaSpriteAnims[self->variant]);
        sub->active = 1;
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_KannsyakuDama_PieceFlight(self, sub);
        break;
    case 2:
        switch (cb = (signed char)self->mode) {
        case 0:
            se0 = self->position;
            SoundMgr_PlaySE_Positional(0x94, &se0, 0);
            e = DrawEffect_SpawnDirect(Effect_KartAttach_Res59_Update);
            if (e) {
                Vec3_Copy(e + 0x8C, &self->position);
                *(int *)(e + 0x11C) = (int)sub->target;
                if (self->mode == 0) {
                    *(int *)(e + 0x10) = 1;
                }
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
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
            if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.0f, 0.0f, self, &sub->u14.tether)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            se4 = self->position;
            SoundMgr_PlaySE_Positional(0x94, &se4, 0);
            e = DrawEffect_SpawnDirect(Effect_KartAttach_Res59_Update);
            if (e) {
                Vec3_Copy(e + 0x8C, &self->position);
                *(int *)(e + 0x11C) = (int)sub->target;
                if (self->mode == 0) {
                    *(int *)(e + 0x10) = 1;
                }
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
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
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.0f, 0.0f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 9:
            switch (self->step) {
            case 0:
                if (cb != 5) {
                    sub->timers[0] = 10;
                } else {
                    sub->timers[0] = 0;
                }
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
                    break;
                }
            }
            if (self->mode != 5) {
                self->velocity.y += -0.1f;
            }
            Item_DecayVelocityScalar(self, 2.0f);
            break;
        case 5:
            switch (self->step) {
            case 0:
                if (cb != 5) {
                    sub->timers[0] = 10;
                } else {
                    sub->timers[0] = 0;
                }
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
                    break;
                }
            }
            if (self->mode != 5) {
                self->velocity.y += -0.1f;
            }
            Item_DecayVelocityScalar(self, 2.0f);
            break;
        }
        break;
    case 3:
        if (self->variant == 0) {
            ItemObject_DecrementCategoryBudget(self);
        }
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
extern ItemObject *ItemObject_AllocGabyou(void);
extern void Item_RenderFlyingFromKart(ItemObject *self, void *obj, int a, float x, float y, float z);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern unsigned char *ItemObject_AllocFromPool(void (*fn)(void));
extern char lbl_80331628[];
extern const float lbl_806D6718;
extern const float lbl_806D6740;
extern const float lbl_806D672C;

void Item_Tick_KannsyakuDama(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;
    int i;
    unsigned char *o;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x62);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80331628, 0x10, 1);
        self->sprite.animated = 1;
        self->sprite.alpha = lbl_806D6718;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, lbl_806D6718);
        SpriteSlot_SetScale(&self->sprite, lbl_806D6718);
        w->child = ItemObject_AllocGabyou();
        if (w->child) {
            w->child->variant = 1;
        }
        self->state = 1;
        self->step = 0;
    case 1:
        Item_RenderFlyingFromKart(self, w->child, 1, lbl_806D6740, lbl_806D6718, lbl_806D672C);
        if (w->child) {
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, w->child->sprite.frame);
        }
        if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        if (w->launch) {
            self->sprite.animated = 1;
            if (w->launch == 1) {
                for (i = 0; i < 5; i++) {
                    o = ItemObject_AllocFromPool((void (*)())Item_KannsyakuDama_PieceTick);
                    if (o) {
                        *(int *)(o + 0x10) = (signed char)i;
                        o[0x1DC] = w->aliased;
                        *(int *)(o + 0x1E0) = w->aliasKind;
                        *(int *)(o + 0x180) = (int)w->owner;
                        *(int *)(o + 0x184) = (int)w->driver;
                        Vec3_Copy(o + 0x190, &w->dir);
                    }
                }
            }
            SpriteSlot_Container_Free(w->child);
            w->child = 0;
            w->launch = 0;
            self->sprite.animated = 0;
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    }
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    ItemObject_TickTimer((unsigned int *)(&w->timers[0]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[1]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[2]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[3]));
}

