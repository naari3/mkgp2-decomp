#include "game/DrawEffectAccess.h"
#include "game/types/CameraView.h"

extern CameraView g_drawEffectCamera;

extern float BuildOrientationFromYaw(float yaw);

extern void DrawEffect_NoopUpdate(DrawEffect *self);

extern void VfxSlot_SetScaleUniform(float scale, void *slot);

extern float BuildOrientationFromYaw(float angle);

extern int Rand_RangeIntMax(int max);

extern int Rand_RangeInt(int lo, int hi);

extern double cos(double x);

extern float FAbs_FloatAsDouble(float x);

extern void VfxSlot_SetScaleVec3(void *slot, float x, float y, float z);

extern float Rand_RangeFloat(float lo, float hi);

int Rand_RangeIntMax(int max);

int Rand_RangeInt(int lo, int hi);

void DrawEffect_Cb_KartSparkleSpray_Tick(DrawEffect *self);
void DrawEffect_Cb_KartSparkleSpray_Spawner(DrawEffect *self);
void DrawEffect_Cb_KartRotatingSparkle_Tick(DrawEffect *self);
void DrawEffect_Cb_KartHaloPlate_Init(DrawEffect *self);
void DrawEffect_Cb_KartFlatBurst_Tick(DrawEffect *self);
void DrawEffect_Cb_KartFlatBurst_Spawner(DrawEffect *self);
void DrawEffect_Cb_KartTwoPlaneRing_Tick(DrawEffect *self);
void DrawEffect_SmokePuff_Update(DrawEffect *self);
void DrawEffect_SparkDescend_Update(DrawEffect *self);
void DrawEffect_Splatter_Update(DrawEffect *self);

void DrawEffect_Splatter_Update(DrawEffect *self)
{
    DrawEffect *e;
    float base = 0.0f;
    float yaw;
    int i;

    for (i = 0; i < 8; i++) {
        e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_SparkDescend_Update);
        if (e != 0) {
            yaw = 0.017453289f * Rand_RangeFloat((-20.0f), 20.0f) + base;
            GetSpawnPosition(&e->pos, 0.0f, 0.0f, Rand_RangeFloat(2.0f, 5.0f));
            Vec2_RotateY(&e->pos, &e->pos, yaw);
            Vec3_Add_DestFirst(&e->pos, &self->pos, &e->pos);
            GetSpawnPosition(&e->vel, 0.0f, 0.0f, Rand_RangeFloat(0.5f, 1.5f));
            Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat((-60.0f), (-30.0f)));
            Vec2_RotateY(&e->vel, &e->vel, yaw);
        }
        base += 0.785398f;
    }
    e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_SmokePuff_Update);
    if (e != 0) {
        Vec3_Copy(&e->pos, &self->pos);
    }
    DrawEffect_Free(self);
}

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
        self->slot.alpha = 1.0f;
        self->param[0] = Rand_RangeFloat(0.5f, 1.5f);
        self->param[1] = 1.0f;
        self->timers[0] = 0xA;
        self->state++;
    case 1:
        self->vel.y -= 0.09f;
        if (self->timers[0] == 0) {
            self->slot.alpha -= 0.2f;
            if (self->slot.alpha < 0.0f) {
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

void DrawEffect_SmokePuff_Update(DrawEffect *self)
{
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x86);
        self->slot.alpha = 1.0f;
        self->scale = 0.2f;
        self->timers[0] = 0xA;
        self->state++;
    case 1:
        self->scale += 0.1f;
        if (self->timers[0] == 0) {
            self->slot.alpha -= 0.1f;
            if (self->slot.alpha < 0.0f) {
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
            Vec3_Subtract_DestFirst(&d, &self->pos, &g_drawEffectCamera.eye);
            Vec3_Scale(dist[i] * (1.0f / Vec3_Magnitude_Wrapper(&d)), &d, &d);
            Vec3_Add_DestFirst(&work->children[i]->pos, &self->pos, &d);
            p = work->children[i]->pos;
            VfxSlot_SetPositionFromVec(&work->children[i]->slot, &p);
        }
    }
}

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
                e->pos.x = Rand_RangeFloat((-20.0f), 20.0f);
                e->pos.y = Rand_RangeFloat(2.0f, 5.0f);
                e->pos.z = Rand_RangeFloat((-2.0f), 2.0f);
                Vec3_Scale(8.0f, &e->pos, &e->pos);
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

/* DrawEffect_Cb_KartFlatBurst_Tick (0x800CA2C4): flat burst plane
 * (resource 0x12) with a random roll. It fades in over 15 frames, then
 * keeps growing and fades out once its timer runs down. */

void DrawEffect_Cb_KartFlatBurst_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x12, 0);
        GetSpawnPosition(&self->slot.color, 1.0f, 1.0f, 1.0f);
        self->param[0] = Rand_RangeFloat(0.5f, 1.5f);
        self->param[1] = 1.0f;
        self->slot.alpha = 0.0f;
        self->rot.z = 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f);
        self->state++;
    case 1:
        self->slot.alpha += 0.06666667f;
        if (1.0f <= self->slot.alpha) {
            self->timers[0] = 0;
            self->state++;
        }
        break;
    case 2:
        self->param[1] += 0.01f;
        if (self->timers[0] == 0) {
            self->slot.alpha -= 0.06666667f;
            if (self->slot.alpha <= 0.0f) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    self->scale = 8.0f * (2.0f * (self->param[0] * self->param[1]));
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    {
        float w = 3.0f * self->scale;
        VfxSlot_SetScaleVec3(&self->slot, w, self->scale, w);
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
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

/* DrawEffect_Cb_KartRotatingSparkle_Tick (0x800CA000): tumbling sparkle
 * (resource 0x87 or 0x88) with random spin rates. It bobs by |f(yaw)|,
 * lives 120 frames and then fades out. */

void DrawEffect_Cb_KartRotatingSparkle_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        if (self->variant == 0) {
            VfxSlot_BindResource(&self->slot, 0x87);
        } else {
            VfxSlot_BindResource(&self->slot, 0x88);
        }
        self->scale = 0.2f;
        self->timers[0] = 0x78;
        self->rot.x = 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f);
        self->rot.y = 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f);
        self->param[0] = 0.017453289f * Rand_RangeFloat((-10.0f), 10.0f);
        self->param[1] = 0.017453289f * Rand_RangeFloat((-10.0f), 10.0f);
        self->state++;
    case 1:
        if (self->timers[0] == 0) {
            self->slot.alpha -= 0.05f;
            if (self->slot.alpha <= 0.0f) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    self->rot.x = BuildOrientationFromYaw(self->rot.x + self->param[0]);
    self->rot.y = BuildOrientationFromYaw(self->rot.y + self->param[1]);
    self->vel.y = (-0.2f) * FAbs_FloatAsDouble((float)cos(self->rot.x)) + (-0.05f);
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

/* DrawEffect_Cb_KartSparkleSpray_Tick (0x800C9BE8): sparkle spray puff
 * (resource 0x6D) with a random roll that drifts backward. Variant 0 is a
 * small long-lived puff; other variants are large, grow slowly and fade
 * in to half opacity. */

void DrawEffect_Cb_KartSparkleSpray_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x6D, 0);
        self->param[3] = 1.0f;
        self->slot.alpha = 0.0f;
        self->rot.z = 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f);
        if (self->variant == 0) {
            GetSpawnPosition(&self->slot.color, 0.6f, 0.6f, 0.7f);
            self->param[0] = Rand_RangeFloat(1.5f, 2.5f);
            GetSpawnPosition(&self->vel, 0.0f, Rand_RangeFloat(0.15f, 0.25f), Rand_RangeFloat(0.05f, 0.15f));
            Vec2_RotateY(&self->vel, &self->vel, 3.141592f);
            self->timers[0] = 600;
            self->param[1] = 0.02f;
            self->param[2] = 0.3f;
        } else {
            GetSpawnPosition(&self->slot.color, 0.9f, 0.9f, 1.0f);
            self->param[0] = Rand_RangeFloat(30.0f, 45.0f);
            GetSpawnPosition(&self->vel, 0.0f, 1.0f, Rand_RangeFloat(0.9f, 1.0f));
            Vec2_RotateY(&self->vel, &self->vel, 3.141592f);
            self->timers[0] = 500;
            self->param[1] = 0.01f;
            self->param[2] = 0.5f;
            self->slot.active = 1;
        }
        self->state++;
    case 1:
        if (self->variant != 0) {
            self->param[3] += 0.002f;
        }
        if (self->timers[0] != 0) {
            self->slot.alpha += self->param[2] / 20.0f;
            if (self->param[2] < self->slot.alpha) {
                self->slot.alpha = self->param[2];
            }
        } else {
            self->slot.alpha -= self->param[1];
            if (self->slot.alpha <= 0.0f) {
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
