#include "game/DrawEffectAccess.h"
#include "game/types/CameraView.h"

extern CameraView lbl_805DF3D0;

extern float BuildOrientationFromYaw(float yaw);

extern void DrawEffect_NoopUpdate(DrawEffect *self);

extern void VfxSlot_SetScaleUniform(float scale, void *slot);

extern float BuildOrientationFromYaw(float angle);

extern int Rand_RangeIntMax(int max);

/* DrawEffect_Cb_KartSparkleSpray_Tick (0x800C9BE8): sparkle spray puff
 * (resource 0x6D) with a random roll that drifts backward. Variant 0 is a
 * small long-lived puff; other variants are large, grow slowly and fade
 * in to half opacity. */

extern const float lbl_806D5658; /* 1.0 */

extern const float lbl_806D565C; /* 0.0 */

extern const float lbl_806D5660; /* deg->rad */

extern const float lbl_806D5664; /* -180.0 */

extern const float lbl_806D5668; /* 180.0 */

extern const float lbl_806D566C; /* 0.6 */

extern const float lbl_806D5670; /* 0.7 */

extern const float lbl_806D5674; /* 1.5 */

extern const float lbl_806D5678; /* 2.5 */

extern const float lbl_806D567C; /* 0.15 */

extern const float lbl_806D5680; /* 0.25 */

extern const float lbl_806D5684; /* 0.05 */

extern const float lbl_806D5688; /* pi */

extern const float lbl_806D568C; /* 0.02 */

extern const float lbl_806D5690; /* 0.3 */

extern const float lbl_806D5694; /* 0.9 */

extern const float lbl_806D5698; /* 30.0 */

extern const float lbl_806D569C; /* 45.0 */

extern const float lbl_806D56A0; /* 0.01 */

extern const float lbl_806D56A4; /* 0.5 */

extern const float lbl_806D56A8; /* 0.002 */

extern const float lbl_806D56AC; /* 20.0 */

void DrawEffect_Cb_KartSparkleSpray_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x6D, 0);
        self->param[3] = lbl_806D5658;
        self->slot.alpha = lbl_806D565C;
        self->rot.z = lbl_806D5660 * Rand_RangeFloat(lbl_806D5664, lbl_806D5668);
        if (self->variant == 0) {
            GetSpawnPosition(&self->slot.color, lbl_806D566C, lbl_806D566C, lbl_806D5670);
            self->param[0] = Rand_RangeFloat(lbl_806D5674, lbl_806D5678);
            GetSpawnPosition(&self->vel, 0.0f, Rand_RangeFloat(lbl_806D567C, lbl_806D5680), Rand_RangeFloat(lbl_806D5684, lbl_806D567C));
            Vec2_RotateY(&self->vel, &self->vel, lbl_806D5688);
            self->timers[0] = 600;
            self->param[1] = lbl_806D568C;
            self->param[2] = lbl_806D5690;
        } else {
            GetSpawnPosition(&self->slot.color, lbl_806D5694, lbl_806D5694, lbl_806D5658);
            self->param[0] = Rand_RangeFloat(lbl_806D5698, lbl_806D569C);
            GetSpawnPosition(&self->vel, lbl_806D565C, lbl_806D5658, Rand_RangeFloat(lbl_806D5694, lbl_806D5658));
            Vec2_RotateY(&self->vel, &self->vel, lbl_806D5688);
            self->timers[0] = 500;
            self->param[1] = lbl_806D56A0;
            self->param[2] = lbl_806D56A4;
            self->slot.active = 1;
        }
        self->state++;
    case 1:
        if (self->variant != 0) {
            self->param[3] += lbl_806D56A8;
        }
        if (self->timers[0] != 0) {
            self->slot.alpha += self->param[2] / lbl_806D56AC;
            if (self->param[2] < self->slot.alpha) {
                self->slot.alpha = self->param[2];
            }
        } else {
            self->slot.alpha -= self->param[1];
            if (self->slot.alpha <= lbl_806D565C) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    self->scale = self->param[0] * self->param[3];
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetRotationZ(self->rot.z, &self->slot);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

extern int Rand_RangeInt(int lo, int hi);

void DrawEffect_Cb_KartSparkleSpray_Spawner(DrawEffect *self)
{
    DrawEffect *e;

    switch (self->state) {
    case 0:
        switch (self->type) {
        case 0xA:
            self->variant = 0;
            break;
        case 0xB:
            self->variant = 1;
            break;
        }
        self->state++;
        break;
    case 1:
        break;
    }
    if (self->timers[0] == 0) {
        e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_KartSparkleSpray_Tick);
        if (e != 0) {
            Vec3_Copy(&e->pos, &self->pos);
            e->variant = self->variant;
        }
        if (self->variant == 0) {
            self->timers[0] = (unsigned char)Rand_RangeInt(0x1E, 0x32);
        } else {
            self->timers[0] = (unsigned char)Rand_RangeInt(0x5A, 0x96);
        }
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* DrawEffect_Cb_KartRotatingSparkle_Tick (0x800CA000): tumbling sparkle
 * (resource 0x87 or 0x88) with random spin rates. It bobs by |f(yaw)|,
 * lives 120 frames and then fades out. */

extern const float lbl_806D56B0; /* 0.2 */

extern const float lbl_806D56B4; /* -10.0 */

extern const float lbl_806D56B8; /* 10.0 */

extern const float lbl_806D56BC; /* -0.05 */

extern const float lbl_806D56C0; /* -0.2 */

extern double cos(double x);

extern float FAbs_FloatAsDouble(float x);

void DrawEffect_Cb_KartRotatingSparkle_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        if (self->variant == 0) {
            VfxSlot_BindResource(&self->slot, 0x87);
        } else {
            VfxSlot_BindResource(&self->slot, 0x88);
        }
        self->scale = lbl_806D56B0;
        self->timers[0] = 0x78;
        self->rot.x = lbl_806D5660 * Rand_RangeFloat(lbl_806D5664, lbl_806D5668);
        self->rot.y = lbl_806D5660 * Rand_RangeFloat(lbl_806D5664, lbl_806D5668);
        self->param[0] = lbl_806D5660 * Rand_RangeFloat(lbl_806D56B4, lbl_806D56B8);
        self->param[1] = lbl_806D5660 * Rand_RangeFloat(lbl_806D56B4, lbl_806D56B8);
        self->state++;
    case 1:
        if (self->timers[0] == 0) {
            self->slot.alpha -= lbl_806D5684;
            if (self->slot.alpha <= lbl_806D565C) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    self->rot.x = BuildOrientationFromYaw(self->rot.x + self->param[0]);
    self->rot.y = BuildOrientationFromYaw(self->rot.y + self->param[1]);
    self->vel.y = lbl_806D56C0 * FAbs_FloatAsDouble((float)cos(self->rot.x)) + lbl_806D56BC;
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    {
        Vec rot = self->rot;
        VfxSlot_SetRotationXYZFromVec(&self->slot, &rot);
    }
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer((unsigned int *)(&self->timers[0]));
}

void DrawEffect_Cb_KartHaloPlate_Init(DrawEffect *self)
{
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x75, 0);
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
        pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
        VfxSlot_SetScaleUniform(self->scale, &self->slot);
        self->state++;
        break;
    case 1:
        break;
    }
}

/* DrawEffect_Cb_KartFlatBurst_Tick (0x800CA2C4): flat burst plane
 * (resource 0x12) with a random roll. It fades in over 15 frames, then
 * keeps growing and fades out once its timer runs down. */

extern const float lbl_806D56C4; /* 1/15 */

extern const float lbl_806D56C8; /* 8.0 */

extern const float lbl_806D56CC; /* 2.0 */

extern const float lbl_806D56D0; /* 3.0 */

extern void VfxSlot_SetScaleVec3(void *slot, float x, float y, float z);

void DrawEffect_Cb_KartFlatBurst_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x12, 0);
        GetSpawnPosition(&self->slot.color, lbl_806D5658, lbl_806D5658, lbl_806D5658);
        self->param[0] = Rand_RangeFloat(lbl_806D56A4, lbl_806D5674);
        self->param[1] = lbl_806D5658;
        self->slot.alpha = lbl_806D565C;
        self->rot.z = lbl_806D5660 * Rand_RangeFloat(lbl_806D5664, lbl_806D5668);
        self->state++;
    case 1:
        self->slot.alpha += lbl_806D56C4;
        if (lbl_806D5658 <= self->slot.alpha) {
            self->timers[0] = 0;
            self->state++;
        }
        break;
    case 2:
        self->param[1] += lbl_806D56A0;
        if (self->timers[0] == 0) {
            self->slot.alpha -= lbl_806D56C4;
            if (self->slot.alpha <= lbl_806D565C) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    self->scale = lbl_806D56C8 * (lbl_806D56CC * (self->param[0] * self->param[1]));
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    {
        float w = lbl_806D56D0 * self->scale;
        VfxSlot_SetScaleVec3(&self->slot, w, self->scale, w);
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

extern const float lbl_806D56D4; /* -20.0 */

extern const float lbl_806D56D8; /* 5.0 */

extern const float lbl_806D56DC; /* -2.0 */

void DrawEffect_Cb_KartFlatBurst_Spawner(DrawEffect *self)
{
    DrawEffect *e;

    switch (self->state) {
    case 0:
        self->timers[0] = 0;
        self->state++;
    case 1:
        if (self->timers[0] == 0) {
            e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_KartFlatBurst_Tick);
            if (e != 0) {
                e->pos.x = Rand_RangeFloat(lbl_806D56D4, lbl_806D56AC);
                e->pos.y = Rand_RangeFloat(lbl_806D56CC, lbl_806D56D8);
                e->pos.z = Rand_RangeFloat(lbl_806D56DC, lbl_806D56CC);
                Vec3_Scale(lbl_806D56C8, &e->pos, &e->pos);
                Vec2_RotateY(&e->pos, &e->pos, self->rot.y);
                Vec3_Add_DestFirst(&e->pos, &self->pos, &e->pos);
            }
            self->timers[0] = 5;
        }
        break;
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* DrawEffect_Cb_KartTwoPlaneRing_Tick (0x800CA5EC): owns two child planes
 * (spawned on the first tick) and keeps each one pushed a fixed distance
 * from the parent along the camera->parent direction. */

void DrawEffect_Cb_KartTwoPlaneRing_Tick(DrawEffect *self)
{
    DrawEffectLinks *work = (DrawEffectLinks *)(&self->target);
    float dist[2] = { 6.0f, -6.0f };
    float alpha[2] = { 0.5f, 0.1f };
    float scale[2] = { 6.0f, 5.0f };
    int i;

    switch (self->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            work->children[i] = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (work->children[i] != 0) {
                VfxSlot_BindResourceEx(&work->children[i]->slot, 0x8B, 0);
                work->children[i]->slot.alpha = alpha[i];
                work->children[i]->scale = scale[i];
                VfxSlot_SetScaleUniform(work->children[i]->scale, &work->children[i]->slot);
            }
        }
        self->state++;
    case 1:
        break;
    }

    for (i = 0; i < 2; i++) {
        if (work->children[i] != 0) {
            Vec d;
            Vec p;
            Vec3_Subtract_DestFirst(&d, &self->pos, &lbl_805DF3D0.eye);
            Vec3_Scale(dist[i] * (1.0f / Vec3_Magnitude_Wrapper(&d)), &d, &d);
            Vec3_Add_DestFirst(&work->children[i]->pos, &self->pos, &d);
            p = work->children[i]->pos;
            VfxSlot_SetPositionFromVec(&work->children[i]->slot, &p);
        }
    }
}

extern const float lbl_806D56E0; /* 0.1 */

void DrawEffect_SmokePuff_Update(DrawEffect *self)
{
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x86);
        self->slot.alpha = lbl_806D5658;
        self->scale = lbl_806D56B0;
        self->timers[0] = 0xA;
        self->state++;
    case 1:
        self->scale += lbl_806D56E0;
        if (self->timers[0] == 0) {
            self->slot.alpha -= lbl_806D56E0;
            if (self->slot.alpha < lbl_806D565C) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

extern const float lbl_806D56E4; /* 0.09 */

void DrawEffect_SparkDescend_Update(DrawEffect *self)
{
    Vec pos;

    switch (self->state) {
    case 0:
        if (Rand_RangeIntMax(0x10) % 2) {
            VfxSlot_BindResourceEx(&self->slot, 0x84, 0);
        } else {
            VfxSlot_BindResourceEx(&self->slot, 0x85, 0);
        }
        self->slot.alpha = lbl_806D5658;
        self->param[0] = Rand_RangeFloat(lbl_806D56A4, lbl_806D5674);
        self->param[1] = lbl_806D5658;
        self->timers[0] = 0xA;
        self->state++;
    case 1:
        self->vel.y -= lbl_806D56E4;
        if (self->timers[0] == 0) {
            self->slot.alpha -= lbl_806D56B0;
            if (self->slot.alpha < lbl_806D565C) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    self->scale = self->param[0] * self->param[1];
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

extern const float lbl_806D56E8; /* -60.0 */

extern const float lbl_806D56EC; /* -30.0 */

extern const float lbl_806D56F0; /* pi/4 */

void DrawEffect_Splatter_Update(DrawEffect *self)
{
    DrawEffect *e;
    float base = lbl_806D565C;
    float yaw;
    int i;

    for (i = 0; i < 8; i++) {
        e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_SparkDescend_Update);
        if (e != 0) {
            yaw = lbl_806D5660 * Rand_RangeFloat(lbl_806D56D4, lbl_806D56AC) + base;
            GetSpawnPosition(&e->pos, 0.0f, 0.0f, Rand_RangeFloat(lbl_806D56CC, lbl_806D56D8));
            Vec2_RotateY(&e->pos, &e->pos, yaw);
            Vec3_Add_DestFirst(&e->pos, &self->pos, &e->pos);
            GetSpawnPosition(&e->vel, 0.0f, 0.0f, Rand_RangeFloat(lbl_806D56A4, lbl_806D5674));
            Vec2_RotateX(&e->vel, &e->vel, lbl_806D5660 * Rand_RangeFloat(lbl_806D56E8, lbl_806D56EC));
            Vec2_RotateY(&e->vel, &e->vel, yaw);
        }
        base += lbl_806D56F0;
    }
    e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_SmokePuff_Update);
    if (e != 0) {
        Vec3_Copy(&e->pos, &self->pos);
    }
    DrawEffect_Free(self);
}

extern float Rand_RangeFloat(float lo, float hi);

int Rand_RangeIntMax(int max);

int Rand_RangeInt(int lo, int hi);
