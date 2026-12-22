extern float AngleStepTowards_Shortest(float, float, float);
extern void DrawEffect_ItemHitBurst_Spawn();
extern void GabyouItem_BuildLocalTransformFromHandJoint(float, float, float, void *, int);
extern short ItemAlias_HitRemapLookup();
extern int ItemCollision_Check();
extern void ItemHit_Dispatch();
extern unsigned char ItemObject_RaycastWallStub();
extern void ItemTracker_AcquireLock();
extern KartDriver *ItemTracker_GetTargetKart(ItemObject *self);
extern void ItemTracker_ReleaseLock();
extern void ItemTracker_SetTrackPhase();
extern void Item_AccelClampVelocity(void *, float, float);
extern int Item_AdvanceFallingDrop(void *, float, void *, void *);
extern void Item_BendVelocityByGroundProbe(void *, void *, float, float, float);
extern void Item_BounceOffWall(float, float, void *, void *, int, int);
extern int Item_CheckWallCollision();
extern void Item_ComputeYawRelativeApproach();
extern void Item_DecayVelocityScalar(void *, float);
extern void Item_HomingScanAndSteer();
extern void Item_InitLaunchFromKart(float, float, void *, void *);
extern void SoundMgr_PlaySE_Positional();
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *, int, float);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed();
extern void SpriteSlot_SetScale(void *, float);
extern void Vec2_RotateY(void *, void *, float);
extern float Vec3_HorizontalYawTo();
extern void Vec3_Lerp(void *, void *, void *, float);
extern float Vec3_Magnitude_Wrapper();
extern float Vec3_ToPitch();
extern float Vec3_ToYaw();
extern void RaceVoice_OnItemMove();
extern void RaceVoice_OnItemResult4();
extern void RaceVoice_OnItemResult3();
extern void RaceVoice_OnItemBlocked();
extern void RaceVoice_OnItemHitKart();

extern unsigned int g_ccClass;

#pragma exceptions on
void TornadoItem_TickActive(ItemObject *self, ItemWorkCommon *work)
{
    Vec probes[2];
    Vec hitPos;
    Vec hitNormal;
    Vec mid;
    Vec ahead;
    Vec hit2;
    Vec side;
    Vec wallNormal;
    Vec sePos;
    Vec rayFrom;
    Vec rayTo;
    Vec lerpA;
    Vec lerpB;
    Vec rayFrom2;
    Vec rayTo2;
    Vec rayFrom3;
    Vec rayTo3;
    Vec pos;
    Vec vel;
    Vec sePos2;
    Vec bounce;
    Vec sePos3;
    Vec sePos4;
    Vec burstPos;
    Vec burstVel;
    Vec bendPos;
    Vec bendPos2;
    int landed;
    int hit;
    Vec *p;
    int i;
    float ang;
    float mag;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
        /* fall through */
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
            /* fall through */
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint((-2.0f), 0.5235987f, 0.2f, self, 1);
            if (FinalLapCoinJump_CheckActiveForObject(work->driver) != 0) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (work->launch) {
            case 1:
                self->sprite.animated = 1;
                work->launch = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &work->anchor);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                work->launch = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&work->anchor.x, KartDriver_GetJointByIdx(work->driver, 12));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 0.5f);
            work->timers[0] = 600;
            work->timers[1] = 30;
            work->timers[2] = 0;
            work->timers[3] = 0;
            work->u14.angle = Vec3_ToYaw(&self->velocity);
            work->u18.f = 0.0f;  /* blend toward the probed heading */
            self->subStep++;
            /* fall through */
        case 1:
            if (work->timers[0] == 0) {
                work->timers[0] = 180;
                self->subStep++;
            }
            break;
        case 2:
            if (work->timers[0] == 0) {
                self->subStep++;
            }
            break;
        case 3:
            break;
        }
        Fall(self);
        Item_AccelClampVelocity(self, (int)g_ccClass == 0 ? 12.0f : 17.0f,
                                (int)g_ccClass == 0 ? 1.0f : 2.0f);
        RaceVoice_OnItemMove(&self->position);
        self->rotation.y = AngleStepTowards_Shortest(self->rotation.y, work->u14.angle, 0.087266445f);
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, Vec3_ToPitch(&self->velocity), 0.087266445f);
        Item_DecayVelocityScalar(self, 1.5f);
        if (self->sprite.anim == 1 && self->sprite.state == 1) {
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
        }
        if (work->timers[3] == 0) {
            sePos = self->position;
            SoundMgr_PlaySE_Positional(0xac, &sePos, 0);
            work->timers[3] = 30;
        }
        if (work->homing != 0) {
            Item_HomingScanAndSteer(self, &self->rotation.y, 0);
            work->u14.angle = self->rotation.y;
        } else if (self->subStep == 1) {
            if (work->timers[1] == 0) {
                for (i = 0, p = probes; i < 2; i++, p++) {
                    if (i != 0) {
                        ang = BuildOrientationFromYaw((-0.785398f) + work->u14.angle);
                    } else {
                        ang = BuildOrientationFromYaw(0.785398f + work->u14.angle);
                    }
                    GetSpawnPosition(p, 0.0f, 0.0f, 100.0f);
                    Vec2_RotateY(p, p, ang);
                    Vec3_Add_DestFirst(&p->x, &p->x, &self->position.x);
                    rayTo = *p;
                    rayFrom = self->position;
                    if (ItemObject_RaycastWallStub(&rayFrom, &rayTo, &hitPos, &hitNormal) != 0) {
                        p->x = hitPos.x;
                        p->z = hitPos.z;
                    }
                }
                lerpB = probes[1];
                lerpA = probes[0];
                Vec3_Lerp(&mid, &lerpA, &lerpB, 0.5f);
                work->u14.angle = Vec3_HorizontalYawTo(&self->position, &mid);
                GetSpawnPosition(&ahead, 0.0f, 0.0f, 100.0f);
                Vec2_RotateY(&ahead, &ahead, work->u14.angle);
                Vec3_Add_DestFirst(&ahead.x, &ahead.x, &self->position.x);
                rayTo2 = ahead;
                rayFrom2 = self->position;
                if (ItemObject_RaycastWallStub(&rayFrom2, &rayTo2, &hit2, &hit2) != 0) {
                    for (i = 0; i < 2; i++) {
                        if (i != 0) {
                            ang = BuildOrientationFromYaw((-1.570796f) + work->u14.angle);
                        } else {
                            ang = BuildOrientationFromYaw(1.570796f + work->u14.angle);
                        }
                        GetSpawnPosition(&side, 0.0f, 0.0f, 100.0f);
                        Vec2_RotateY(&side, &side, ang);
                        Vec3_Add_DestFirst(&side.x, &side.x, &self->position.x);
                        rayTo3 = side;
                        rayFrom3 = self->position;
                        if (ItemObject_RaycastWallStub(&rayFrom3, &rayTo3, &hit2, &hit2) != 0) {
                            if (i == 0) {
                                Vec2_RotateY(&self->velocity, &self->velocity, (-0.17453289f));
                            } else {
                                Vec2_RotateY(&self->velocity, &self->velocity, 0.17453289f);
                            }
                        }
                    }
                }
                work->u18.f += 0.033333335f;
                if (1.0f < work->u18.f) {
                    work->u18.f = 1.0f;
                }
                Vec2_RotateY(&self->velocity, &self->velocity,
                             work->u18.f * BuildOrientationFromYaw(work->u14.angle - Vec3_ToYaw(&self->velocity)));
            } else {
                work->u18.f = 0.0f;
            }
        }
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            RaceVoice_OnItemHitKart(work->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 0);
            /* fall through */
        case 2:
            if (hit == 2) {
                RaceVoice_OnItemBlocked(work->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == 1) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            ItemTracker_SetTrackPhase(self, 1);
            if (work->homing == ItemTracker_GetTargetKart(self)) {
                work->homing = 0;
                work->timers[1] = 30;
            }
            break;
        case 3:
            RaceVoice_OnItemResult3(work->driver, ItemTracker_GetTargetKart(self));
            work->homing = 0;
            vel = self->velocity;
            pos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &pos, &vel);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            work->u14.angle = self->rotation.y;
            work->timers[1] = 30;
            ItemTracker_SetTrackPhase(self, 0);
            work->timers[2] = 5;
            break;
        case 4:
            RaceVoice_OnItemResult4(work->driver, ItemTracker_GetTargetKart(self));
            work->target = ItemTracker_GetTargetKart(self);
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
        if (work->timers[2] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            sePos2 = self->position;
            SoundMgr_PlaySE_Positional(0xcb, &sePos2, 0);
            Vec3_Add_DestFirst(&self->velocity.x, &self->velocity.x, &self->hitImpulse.x);
            self->velocity.y = 2.0f;
            {
                float damp = 0.2f;
                self->velocity.x = self->velocity.x * damp;
                self->velocity.z = self->velocity.z * damp;
            }
            self->rotation.y = BuildOrientationFromYaw(3.141592f + Vec3_ToYaw(&self->velocity));
            self->state = 2;
            self->step = 0;
            self->mode = 4;
            return;
        }
        if (Item_CheckWallCollision(self, &wallNormal, 0) != 0) {
            bounce = wallNormal;
            Item_BounceOffWall(0.5f, 0.0f, self, &bounce, 0, 3);
            if (self->subStep == 1) {
                self->rotation.y = Vec3_ToYaw(&self->velocity);
                work->u14.angle = self->rotation.y;
                work->timers[1] = 0;
                return;
            }
            self->velocity.y = 2.0f;
            self->rotation.y = BuildOrientationFromYaw(3.141592f + Vec3_ToYaw(&self->velocity));
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (Item_AdvanceFallingDrop(self, (-3.0f), &landed, 0) != 0) {
            if (landed != 0) {
                sePos3 = self->position;
                SoundMgr_PlaySE_Positional(0xad, &sePos3, 0);
                sePos4 = self->position;
                SoundMgr_PlaySE_Positional(0xb5, &sePos4, 0);
                burstVel = self->velocity;
                burstPos = self->position;
                DrawEffect_ItemHitBurst_Spawn(&burstPos, &burstVel, 3);
                if (self->subStep != 3) {
                    bendPos = self->position;
                    Item_BendVelocityByGroundProbe(&self->velocity, &bendPos, work->u14.angle, Vec3_Magnitude_Wrapper(&self->velocity), (-0.26179934f));
                    return;
                }
                bendPos2 = self->position;
                Item_BendVelocityByGroundProbe(&self->velocity, &bendPos2, Vec3_ToYaw(&self->velocity), Vec3_Magnitude_Wrapper(&self->velocity), (-0.5235987f));
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                self->state = 2;
                self->step = 0;
                self->mode = 5;
                return;
            }
        } else {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 9;
        }
        break;
    }
}
#pragma exceptions reset
