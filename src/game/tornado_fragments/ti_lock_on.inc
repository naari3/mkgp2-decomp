extern void DrawEffect_ItemHitFx_Spawn();
extern void DrawEffect_ItemHitOriented_Spawn();
extern short ItemAlias_HitRemapLookup();
extern int ItemCollision_Check();
extern void ItemHit_Dispatch();
extern void ItemTracker_AcquireLock();
extern char *ItemTracker_GetTargetKart();
extern void ItemTracker_ReleaseLock();
extern void ItemTracker_SetTrackPhase();
extern void Item_AccelClampVelocity(void *, float, float);
extern int Item_AdvanceFallingDrop(void *, void *, void *, float);
extern int Item_CheckWallCollision();
extern void Item_ComputeYawRelativeApproach();
extern void Item_DecayVelocityScalar(void *, float);
extern void fn_801B129C();
extern void fn_801B14B8();
extern void fn_801B158C();
extern void fn_801B1660();
extern void fn_801B1D5C();

extern unsigned int g_ccClass;
extern const float lbl_806D6260;
extern const float lbl_806D6264;
extern const float lbl_806D6274;
extern const float lbl_806D627C;
extern const float lbl_806D6280;
extern const float lbl_806D6284;
extern const float lbl_806D6288;

#pragma exceptions on
void Tornado_LockOnHomingTick(ItemObject *self, TornadoFlightWork *sub)
{
    Vec pos;
    Vec vel;
    Vec fxPos;
    Vec fxVel;
    Vec hitPos;
    int landed;
    float groundY;
    ItemObject *child;

    switch (self->step) {
    case 0:
        self->step = (unsigned char)self->step + 1;
        self->subStep = 0;
        /* fall through */
    case 1:
        switch (self->subStep) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            sub->timers[2] = 0;
            self->sprite.alpha = lbl_806D6264;
            self->scale = lbl_806D627C;
            self->subStep = self->subStep + 1;
            /* fall through */
        case 1:
            self->velocity.y = self->velocity.y + lbl_806D6274;
            break;
        case 2:
            Item_DecayVelocityScalar(self, lbl_806D6260);
            Item_AccelClampVelocity(self, (int)g_ccClass == 0 ? lbl_806D6284 : lbl_806D6288,
                                    (int)g_ccClass == 0 ? lbl_806D6260 : lbl_806D6280);
            fn_801B129C(&self->position);
            break;
        }
        self->sprite.alpha += lbl_806D627C;
        if (1.0f < self->sprite.alpha) {
            self->sprite.alpha = 1.0f;
        }
        switch (ItemCollision_Check(self)) {
        case 1:
            fn_801B1D5C(TI_PTR(sub, 0x98), ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 0);
            ItemHit_Dispatch(self, 0, 0, 0);
            child = ItemObject_AllocFromPool(Tornado_HomingChildTick);
            if (child != 0) {
                TORNADO_WORK(child)->children[0] = self;
                TI_PTR(child->work, 0x98) = ItemTracker_GetTargetKart(self);
            }
            ItemTracker_SetTrackPhase(self, 1);
            break;
        case 3:
            fn_801B158C(TI_PTR(sub, 0x98), ItemTracker_GetTargetKart(self));
            vel = self->velocity;
            pos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &pos, &vel);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[2] = 5;
            break;
        case 4:
            fn_801B14B8(TI_PTR(sub, 0x98), ItemTracker_GetTargetKart(self));
            TI_PTR(sub, 0x9c) = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 3;
            return;
        case 2:
            fn_801B1660(TI_PTR(sub, 0x98), ItemTracker_GetTargetKart(self));
            /* fall through */
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[2] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 4;
            return;
        }
        if (Item_CheckWallCollision(self, 0, 0) != 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GetSpawnPosition(&self->velocity, lbl_806D6264, lbl_806D6264, lbl_806D6264);
            self->state = 2;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (Item_AdvanceFallingDrop(self, &landed, &groundY, lbl_806D6264) != 0) {
            if (landed != 0 || self->subStep == 2) {
                self->position.y = groundY;
                self->velocity.y = lbl_806D6264;
                if (sub->timers[1] == 0) {
                    fxVel = self->velocity;
                    fxPos = self->position;
                    DrawEffect_ItemHitOriented_Spawn(&fxPos, &fxVel, 3);
                    hitPos = self->position;
                    DrawEffect_ItemHitFx_Spawn(&hitPos, self);
                    sub->timers[1] = 3;
                }
                if (self->subStep == 1) {
                    self->subStep = 2;
                }
            }
        } else {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GetSpawnPosition(&self->velocity, lbl_806D6264, lbl_806D6264, lbl_806D6264);
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (sub->timers[0] == 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 5;
        }
        break;
    }
}
#pragma exceptions reset
