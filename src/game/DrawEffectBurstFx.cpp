/* DrawEffect callbacks, 0x800C9BE8..0x800CABEC: course smoke and fog, water
 * rings, drops and splashes, the yellow aura, the ruins fire (isekifire.dat)
 * and falling feathers. */
#include "game/DrawEffectAccess.h"
#include "game/DrawEffectSlotInline.h"
#include "game/MathLib.h"
#include "game/types/CameraView.h"
#include "game/types/VfxSlot.h"

#include "game/DrawEffectPool.h"


#include "game/types/math_fns.h"
#include "game/DrawEffectBurstFx.h"

/* Defined below. */
void DrawEffect_Cb_Smoke_Tick(DrawEffect *self);
void DrawEffect_Cb_Fog_Tick(DrawEffect *self);
void DrawEffect_WaterRing_Update(DrawEffect *self);
void DrawEffect_WaterTip_Update(DrawEffect *self);

/* One-shot: a ring of eight water drops flung up and out (WaterTip), one
 * every 45 degrees with a little jitter, plus a water ring; then gone. */
void DrawEffect_WaterSplash_Update(DrawEffect *self) {
    DrawEffect *e;
    float base = 0.0f;
    float yaw;
    int i;

    for (i = 0; i < 8; i++) {
        e = DrawEffect_SpawnDirect(DrawEffect_WaterTip_Update);
        if (e != 0) {
            yaw = 0.017453289f * Rand_RangeFloat(-20.0f, 20.0f) + base;
            Vec3_Set(&e->pos, 0.0f, 0.0f, Rand_RangeFloat(2.0f, 5.0f));
            Vec2_RotateY(&e->pos, &e->pos, yaw);
            Vec3_Add_DestFirst(&e->pos, &self->pos, &e->pos);
            Vec3_Set(&e->vel, 0.0f, 0.0f, Rand_RangeFloat(0.5f, 1.5f));
            Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-60.0f, -30.0f));
            Vec2_RotateY(&e->vel, &e->vel, yaw);
        }
        base += 0.785398f;
    }
    e = DrawEffect_SpawnDirect(DrawEffect_WaterRing_Update);
    if (e != 0) {
        Vec3_Copy(&e->pos, &self->pos);
    }
    self->Free();
}

/* A water drop (tip_water1 or 2 at random): falls, and fades after 10
 * frames. */
void DrawEffect_WaterTip_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (Rand_RangeIntMax(0x10) % 2) {
            self->slot.BindResourceEx(FXMODEL_TIP_WATER1, 0);
        } else {
            self->slot.BindResourceEx(FXMODEL_TIP_WATER2, 0);
        }
        self->slot.alpha = 1.0f;
        self->work.scaled.base = Rand_RangeFloat(0.5f, 1.5f);
        self->work.scaled.grow = 1.0f;
        self->work.timers[0] = 0xA;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        self->vel.y -= 0.09f;
        if (self->work.timers[0] == 0) {
            self->slot.alpha -= 0.2f;
            if (self->slot.alpha < 0.0f) {
                self->Free();
                return;
            }
        }
        break;
    }
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    self->scale = self->work.scaled.base * self->work.scaled.grow;
    self->slot.SetPositionFromVec(self->pos);
    self->slot.SetScaleUniform(self->scale);
    DrawEffect_TickTimers(self->work.timers);
}

/* A ring on the water that grows, and fades after 10 frames. */
void DrawEffect_WaterRing_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_PLATE_WATERRING);
        self->slot.alpha = 1.0f;
        self->scale = 0.2f;
        self->work.timers[0] = 0xA;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        self->scale += 0.1f;
        if (self->work.timers[0] == 0) {
            self->slot.alpha -= 0.1f;
            if (self->slot.alpha < 0.0f) {
                self->Free();
                return;
            }
        }
        break;
    }
    self->slot.SetPositionFromVec(self->pos);
    self->slot.SetScaleUniform(self->scale);
    DrawEffect_TickTimers(self->work.timers);
}

/* DrawEffect_Cb_YellowAura_Tick (0x800CA5EC): owns two yellow aura planes
 * (eff_tip_aura_yellow.dat)
 * (spawned on the first tick) and keeps each one pushed a fixed distance
 * from the parent along the camera->parent direction. */

void DrawEffect_Cb_YellowAura_Tick(DrawEffect *self) {
    DrawEffectWork *links = &self->work;
    float dist[2] = { 6.0f, -6.0f };
    float alpha[2] = { 0.5f, 0.1f };
    float scale[2] = { 6.0f, 5.0f };
    int i;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 2; i++) {
            links->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (links->children[i] != 0) {
                links->children[i]->slot.BindResourceEx(FXMODEL_TIP_AURA_YELLOW, 0);
                links->children[i]->slot.alpha = alpha[i];
                links->children[i]->scale = scale[i];
                links->children[i]->slot.SetScaleUniform(links->children[i]->scale);
            }
        }
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    for (i = 0; i < 2; i++) {
        if (links->children[i] != 0) {
            Vec d;
            Vec3_Subtract_DestFirst(&d, &self->pos, &g_drawEffectCamera.eye);
            Vec3_Scale(dist[i] * (1.0f / Vec3_Magnitude(&d)), &d, &d);
            Vec3_Add_DestFirst(&links->children[i]->pos, &self->pos, &d);
            links->children[i]->slot.SetPositionFromVec(links->children[i]->pos);
        }
    }
}

/* Course fog: every 5 frames puts a fog puff (DrawEffect_Cb_Fog_Tick) at
 * random in a box around it, turned by its yaw. */
void DrawEffect_Cb_Fog_Spawner(DrawEffect *self) {
    DrawEffect *e;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->work.timers[0] = 0;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        if (self->work.timers[0] == 0) {
            e = DrawEffect_SpawnDirect(DrawEffect_Cb_Fog_Tick);
            if (e != 0) {
                e->pos.x = Rand_RangeFloat(-20.0f, 20.0f);
                e->pos.y = Rand_RangeFloat(2.0f, 5.0f);
                e->pos.z = Rand_RangeFloat(-2.0f, 2.0f);
                Vec3_Scale(8.0f, &e->pos, &e->pos);
                Vec2_RotateY(&e->pos, &e->pos, self->rot.y);
                Vec3_Add_DestFirst(&e->pos, &self->pos, &e->pos);
            }
            self->work.timers[0] = 5;
        }
        break;
    }
    DrawEffect_TickTimers(self->work.timers);
}

/* DrawEffect_Cb_Fog_Tick (0x800CA2C4): a fog plane
 * (FXMODEL_KIRI) with a random roll. It fades in over 15 frames, then
 * keeps growing and fades out once its timer runs down. */

void DrawEffect_Cb_Fog_Tick(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_KIRI, 0);
        Vec3_Set(&self->slot.color, 1.0f, 1.0f, 1.0f);
        self->work.scaled.base = Rand_RangeFloat(0.5f, 1.5f);
        self->work.scaled.grow = 1.0f;
        self->slot.alpha = 0.0f;
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        self->slot.alpha += 0.06666667f;
        if (1.0f <= self->slot.alpha) {
            self->work.timers[0] = 0;
            self->state++;
        }
        break;
    case 2:
        self->work.scaled.grow += 0.01f;
        if (self->work.timers[0] == 0) {
            self->slot.alpha -= 0.06666667f;
            if (self->slot.alpha <= 0.0f) {
                self->Free();
                return;
            }
        }
        break;
    }

    self->scale = 8.0f * (2.0f * (self->work.scaled.base * self->work.scaled.grow));
    { self->slot.SetPositionFromVec(self->pos); }
    {
        float w = 3.0f * self->scale;
        self->slot.SetScaleVec3(w, self->scale, w);
    }
    DrawEffect_TickTimers(self->work.timers);
}

/* A ruins fire placed on the course: binds isekifire.dat once, at scale 0.6
 * (variant 0) or 0.3, and then stays as it is. */
void DrawEffect_Cb_IsekiFire_Init(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_ISEKIFIRE, 0);
        switch (self->variant) {
        case 0:
            self->scale = 0.6f;
            break;
        case 1:
            self->scale = 0.3f;
            break;
        case 2:
            self->scale = 0.3f;
            break;
        }
        self->slot.SetPositionFromVec(self->pos);
        self->slot.SetScaleUniform(self->scale);
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
}

/* DrawEffect_Cb_Feather_Tick (0x800CA000): tumbling feather
 * (FXMODEL_FEATHER_YELLOW or FXMODEL_PEACH_FEATHER) with random spin rates. It bobs by |f(yaw)|,
 * lives 120 frames and then fades out. */

void DrawEffect_Cb_Feather_Tick(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (self->variant == 0) {
            self->slot.BindResource(FXMODEL_FEATHER_YELLOW);
        } else {
            self->slot.BindResource(FXMODEL_PEACH_FEATHER);
        }
        self->scale = 0.2f;
        self->work.timers[0] = 0x78;
        self->rot.x = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->rot.y = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->work.spin.x = 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f);
        self->work.spin.y = 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f);
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        if (self->work.timers[0] == 0) {
            self->slot.alpha -= 0.05f;
            if (self->slot.alpha <= 0.0f) {
                self->Free();
                return;
            }
        }
        break;
    }

    self->rot.x = Angle_Wrap(self->rot.x + self->work.spin.x);
    self->rot.y = Angle_Wrap(self->rot.y + self->work.spin.y);
    self->vel.y = -0.2f * FAbs_FloatAsDouble(cosf(self->rot.x)) + (-0.05f);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    { self->slot.SetPositionFromVec(self->pos); }
    { self->slot.SetRotationXYZFromVec(self->rot); }
    self->slot.SetScaleUniform(self->scale);
    DrawEffect_TickTimer(&self->work.timers[0]);
}

/* Course smoke: lets out a puff (DrawEffect_Cb_Smoke_Tick) every 30 to 50
 * frames when small (DRAWFX_SMOKE_SMALL), every 90 to 150 when large. */
void DrawEffect_Cb_Smoke_Spawner(DrawEffect *self) {
    DrawEffect *e;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        switch (self->type) {
        case DRAWFX_SMOKE_SMALL:
            self->variant = 0;
            break;
        case DRAWFX_SMOKE_LARGE:
            self->variant = 1;
            break;
        }
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (self->work.timers[0] == 0) {
        e = DrawEffect_SpawnDirect(DrawEffect_Cb_Smoke_Tick);
        if (e != 0) {
            Vec3_Copy(&e->pos, &self->pos);
            e->variant = self->variant;
        }
        if (self->variant == 0) {
            self->work.timers[0] = (unsigned char)Rand_RangeInt(0x1E, 0x32);
        } else {
            self->work.timers[0] = (unsigned char)Rand_RangeInt(0x5A, 0x96);
        }
    }
    DrawEffect_TickTimers(self->work.timers);
}

/* DrawEffect_Cb_Smoke_Tick (0x800C9BE8): sparkle spray puff
 * (FXMODEL_SMOKE_NORMAL_W) with a random roll that drifts backward. Variant 0 is a
 * small long-lived puff; other variants are large, grow slowly and fade
 * in to half opacity. */

void DrawEffect_Cb_Smoke_Tick(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_SMOKE_NORMAL_W, 0);
        self->work.sparkle.grow = 1.0f;
        self->slot.alpha = 0.0f;
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        if (self->variant == 0) {
            Vec3_Set(&self->slot.color, 0.6f, 0.6f, 0.7f);
            self->work.sparkle.base = Rand_RangeFloat(1.5f, 2.5f);
            Vec3_Set(&self->vel, 0.0f, Rand_RangeFloat(0.15f, 0.25f), Rand_RangeFloat(0.05f, 0.15f));
            Vec2_RotateY(&self->vel, &self->vel, 3.141592f);
            self->work.timers[0] = 600;
            self->work.sparkle.fadeStep = 0.02f;
            self->work.sparkle.peakAlpha = 0.3f;
        } else {
            Vec3_Set(&self->slot.color, 0.9f, 0.9f, 1.0f);
            self->work.sparkle.base = Rand_RangeFloat(30.0f, 45.0f);
            Vec3_Set(&self->vel, 0.0f, 1.0f, Rand_RangeFloat(0.9f, 1.0f));
            Vec2_RotateY(&self->vel, &self->vel, 3.141592f);
            self->work.timers[0] = 500;
            self->work.sparkle.fadeStep = 0.01f;
            self->work.sparkle.peakAlpha = 0.5f;
            self->slot.flags = 1;
        }
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        if (self->variant != 0) {
            self->work.sparkle.grow += 0.002f;
        }
        if (self->work.timers[0] != 0) {
            self->slot.alpha += self->work.sparkle.peakAlpha / 20.0f;
            if (self->work.sparkle.peakAlpha < self->slot.alpha) {
                self->slot.alpha = self->work.sparkle.peakAlpha;
            }
        } else {
            self->slot.alpha -= self->work.sparkle.fadeStep;
            if (self->slot.alpha <= 0.0f) {
                self->Free();
                return;
            }
        }
        break;
    }

    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    self->scale = self->work.sparkle.base * self->work.sparkle.grow;
    { self->slot.SetPositionFromVec(self->pos); }
    DrawEffect_UpdateSlotRotScale(self);
    DrawEffect_TickTimers(self->work.timers);
}
