extern int Item_AdvanceFallingDrop(void *, void *, void *, float);
extern int Item_AdvanceTetherToJoint13(void *, void *, float, float, float);
extern int SoundMgr_CountActiveSEInstances(int se);
extern void SoundMgr_PlaySE_Positional();
extern void SoundMgr_PlaySE_WithChannel();
extern void SoundMgr_StopSE_OrSpecial();
extern void SpriteSlot_InitNonLoop();
extern void SpriteSlot_SetJointVisibilityByName();
extern void SpriteSlot_SetPositionFromVec();
extern void SpriteSlot_SetRotationQuatFromVec();
extern void SpriteSlot_SetScaleXYZ(void *slot, float x, float y, float z);
extern void SpriteSlot_SetTranslateDxDy(void *slot, float dx, float dy);
extern void Vec3_Scale(void *dst, void *src, float k);
extern double sin(double);

extern void fn_800D748C(void);
extern const char lbl_8032FE74[];
extern const unsigned int Tornado_FlightTick_rodata_8032FE8C[];

/* Thrown tornado. Three funnel sprites follow its flight, spin and fade. */
#pragma exceptions on
static inline void TornadoFlight_Shrink(ItemObject *self, TornadoFlightWork *sub)
{
    switch (self->step) {
    case 0:
        sub->scaleStep = 0.2f;
        self->step = self->step + 1;
        /* fall through */
    case 1:
        self->sprite.alpha = self->sprite.alpha - 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.alpha = 0.0f;
            sub->common.timers[0] = 0x78;
            self->step = self->step + 1;
            break;
        }
        Vec3_Scale(&self->velocity, &self->velocity, 0.9f);
        if (Item_AdvanceFallingDrop(self, 0, 0, 0.0f) != 0) {
            self->velocity.y += -0.6f;
        } else {
            self->velocity.y = 0.0f;
        }
        sub->scaleStep *= 0.8f;
        sub->widthScale = sub->widthScale + sub->scaleStep;
        break;
    case 2:
        if (sub->common.timers[0] == 0) {
            self->state = 3;
            self->step = 0;
        }
        break;
    }
}

#pragma use_lmw_stmw on
void Tornado_FlightTick(ItemObject *self)
{
    Vec sePos;
    Vec sePos2;
    Vec v;
    Vec v2;
    int j;
    TornadoFlightWork *sub;
    float phase;
    Vec scale;
    int i;

    sub = TORNADO_WORK(self);
    switch (self->state) {
    case 0:
        self->kind = 0x4f;
        SpriteSlot_InitNonLoop(&self->sprite, 0x50);
        self->sprite.animated = 0;
        self->hitPriority = 5;
        self->hitState = 0;
        sub->phase = 0.0f;
        sub->widthScale = 1.0f;
        sub->common.rollSeCh = -1;

        for (i = 0; i < 3; i++) {
            sub->children[i] = ItemObject_AllocFromPool(fn_800D748C);
            if (sub->children[i] != 0) {
                SpriteSlot_InitNonLoop(&sub->children[i]->sprite, 0x50);
                if (i == 0) {
                    SpriteSlot_SetTranslateDxDy(&sub->children[i]->sprite, 0.08888889f, 0.0f);
                }
                if (i == 0) {
                    SpriteSlot_SetJointVisibilityByName(&sub->children[i]->sprite, lbl_8032FE74, 0x10, 0);
                    SpriteSlot_SetJointVisibilityByName(&sub->children[i]->sprite, Tornado_FlightTick_rodata_8032FE8C, 0x10, 1);
                } else {
                    SpriteSlot_SetJointVisibilityByName(&sub->children[i]->sprite, lbl_8032FE74, 0x10, 1);
                    SpriteSlot_SetJointVisibilityByName(&sub->children[i]->sprite, Tornado_FlightTick_rodata_8032FE8C, 0x10, 0);
                }
            }
        }
        self->state = 1;
        self->step = 0;
        /* fall through */
    case 1:
        Tornado_LockOnHomingTick(self, &sub->common);
        break;
    case 2:
        switch (self->mode) {
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                sub->common.u14.tether = 0.0f;
                sub->scaleStep = self->scale;
                self->step = self->step + 1;
                /* fall through */
            case 1:
                if (Item_AdvanceTetherToJoint13(self, &sub->common.u14.tether, sub->scaleStep, 0.0f, 0.0f) != 0) {
                    self->sprite.alpha = 0.0f;
                    sub->common.timers[0] = 0x78;
                    self->step = self->step + 1;
                }
                break;
            case 2:
                if (sub->common.timers[0] == 0) {
                    self->state = 3;
                    self->step = 0;
                }
                break;
            }
            break;
        case 4:
            TornadoFlight_Shrink(self, sub);
            break;
        case 7:
            TornadoFlight_Shrink(self, sub);
            break;
        case 9:
            TornadoFlight_Shrink(self, sub);
            break;
        case 5:
            TornadoFlight_Shrink(self, sub);
            break;
        }
        break;
    case 3:

        for (i = 0; i < 3; i++) {
            SpriteSlot_Container_Free(sub->children[i]);
            sub->children[i] = 0;
        }
        if (sub->common.rollSeCh >= 0) {
            SoundMgr_StopSE_OrSpecial(0x82, sub->common.rollSeCh);
            sub->common.rollSeCh = -1;
        }
        SpriteSlot_Container_Free(self);
        return;
    }

    Vec3_Add_DestFirst(&self->position.x, &self->position.x, &self->velocity.x);
    if (sub->common.rollSeCh < 0) {
        sub->common.rollSeCh = SoundMgr_CountActiveSEInstances(0x82);
        if (sub->common.rollSeCh >= 0) {
            sePos = self->position;
            SoundMgr_PlaySE_Positional(0x82, &sePos, sub->common.rollSeCh);
        }
    } else {
        sePos2 = self->position;
        SoundMgr_PlaySE_WithChannel(0x82, &sePos2, sub->common.rollSeCh);
    }

    sub->phase += 0.0055555557f;
    if (1.0f < sub->phase) {
        sub->phase -= 1.0f;
    }

    j = 0;
    for (; j < 3; j++) {
        if (sub->children[j] == 0) {
            continue;
        }
        Vec3_Copy(&sub->children[j]->position.x, &self->position.x);
        v = sub->children[j]->position;
        SpriteSlot_SetPositionFromVec(&sub->children[j]->sprite, &v);
        phase = sub->phase;
        if (j == 2) {
            phase += 0.5f;
            if (1.0f < phase) {
                phase -= 1.0f;
            }
        }
        Vec3_Copy(&sub->children[j]->rotation.x, &self->rotation.x);
        switch (j) {
        case 0:
            sub->children[j]->rotation.y = BuildOrientationFromYaw(-12.566368f * phase + sub->children[j]->rotation.y);
            break;
        case 1:
            sub->children[j]->rotation.y = BuildOrientationFromYaw(25.132736f * phase + sub->children[j]->rotation.y);
            break;
        case 2:
            sub->children[j]->rotation.y = BuildOrientationFromYaw(25.132736f * phase + sub->children[j]->rotation.y);
            break;
        }
        v2 = sub->children[j]->rotation;
        SpriteSlot_SetRotationQuatFromVec(&sub->children[j]->sprite, &v2);
        sub->children[j]->scale = self->scale;
        scale.y = sub->children[j]->scale;
        scale.x = scale.z = scale.y * sub->widthScale;
        if (j != 0) {
            scale.y = scale.y * (0.8f * phase + 0.2f);
        }
        SpriteSlot_SetScaleXYZ(&sub->children[j]->sprite, scale.x, scale.y, scale.z);
        sub->children[j]->sprite.alpha = self->sprite.alpha;
        if (j != 0) {
            float k = (float)sin(0.017453289f * (360.0f * phase + 270.0f));
            sub->children[j]->sprite.alpha *= (1.0f + k) / 2.0f;
        }
    }

    if (sub->common.timers[0] != 0) {
        sub->common.timers[0] = sub->common.timers[0] - 1;
    }
    if (sub->common.timers[1] != 0) {
        sub->common.timers[1] = sub->common.timers[1] - 1;
    }
    if (sub->common.timers[2] != 0) {
        sub->common.timers[2] = sub->common.timers[2] - 1;
    }
    if (sub->common.timers[3] != 0) {
        sub->common.timers[3] = sub->common.timers[3] - 1;
    }
}
#pragma use_lmw_stmw reset
#pragma exceptions reset
