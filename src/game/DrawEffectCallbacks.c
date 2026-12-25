#include "game/DrawEffectAccess.h"
#include "game/DrawEffectSlotInline.h"
#include "game/MathLib.h"
#include "game/types/CameraView.h"
#include "game/ItemObjectManager.h"

#include "game/DrawEffectPool.h"
#include "game/types/ItemObject.h"


struct ItemObject;
/* kept local: with game/Item.h in place of the local copies this unit does not build */
extern int Item_AdvanceTrackedHomingState(struct ItemObject *item, Vec *offset, float k);


/* The three tiers share the TU's data-section base register. */
Vec g_groundTint1 = { 1.0f, 1.0f, 1.0f };

Vec g_groundTint2 = { 1.0f, 1.0f, 0.9f };

Vec g_groundTint3 = { 0.65f, 0.55f, 0.25f };

#ifdef __MWERKS__
/* kept local: with game/Item.h in place of the local copies this unit does not build */
extern float Item_ProbeForwardGroundPitch(Vec pos, float yaw, float distance, float heightAdjustment);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeForwardGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeForwardGroundPitch_ByValue(Vec pos, float yaw, float distance, float heightAdjustment) { return Item_ProbeForwardGroundPitch(&pos, yaw, distance, heightAdjustment); }
#define Item_ProbeForwardGroundPitch Item_ProbeForwardGroundPitch_ByValue
#endif

#ifdef __MWERKS__
/* kept local: with game/Item.h in place of the local copies this unit does not build */
extern float Item_ProbeLateralGroundPitch(Vec pos, float yaw, float distance, float heightAdjustment);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeLateralGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec pos, float yaw, float distance, float heightAdjustment) { return Item_ProbeLateralGroundPitch(&pos, yaw, distance, heightAdjustment); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif

#include "game/byvalue/ItemObject_GetGroundTypeAt.h"

extern void DrawEffect_KartSpark_Update(DrawEffect *self);


#include "game/DrawEffectHitFx.h"
static inline void VfxSlot_SetRotationXYZFromVec_ByValue(void *slot, Vec rot) { VfxSlot_SetRotationXYZFromVec(slot, &rot); }
#define VfxSlot_SetRotationXYZFromVec VfxSlot_SetRotationXYZFromVec_ByValue


static inline void TransformVelocity(Vec *v, float m[4][4])
{
    Vec local = *v;
    Mtx44_TransformVec3(v, m, &local);
}

extern void DrawEffect_HitFlash_Update(DrawEffect *effect);


void DrawEffect_KartDustRing_Update(DrawEffect *self);
void DrawEffect_SmokeRingTimed_Update(DrawEffect *self);
void DrawEffect_KartSparkTier_Update(DrawEffect *self);
void DrawEffect_ItemHitFx_Spawn(const Vec *at, int owner);
void DrawEffect_ItemHitOriented_Spawn(Vec *pos, Vec *vel, signed char kind);
void DrawEffect_ItemHitBurst_Spawn(Vec *pos, Vec *vel, signed char strength);
void DrawEffect_TrailDot_Spawn(const Vec *pos, void *unused, signed char kind, const Vec *dir);

void DrawEffect_TrailDot_Spawn(const Vec *pos, void *unused, signed char kind, const Vec *dir)
{
    DrawEffect *e;

    if (kind != 0) {
        if (!(500.0f < Vec3_DistanceSqrt(&g_drawEffectCamera.eye, pos))) {
            e = DrawEffect_SpawnDirect(DrawEffect_HitFlash_Update);
            if (e != 0) {
                Vec3_Copy(&e->pos, pos);
                e->rot.y = BuildOrientationFromYaw(3.141592f + Vec3_ToYaw(dir));
                e->flags[0] = kind;
            }
        }
    }
}

/* DrawEffect impact/ring effects TU (0x800CAE78..0x800CC130): dust ring,
 * timed smoke ring, spark tiers, hit flash and the item-hit spawners. One TU:
 * DrawEffect_ItemHitBurst_Spawn reaches the tint table .data 0x8041A4D0
 * through one pooled base, which CW only does for objects its own TU defines. */

/* DrawEffect_ItemHitBurst_Spawn (0x800CBBD4): debris burst when an item
 * hits the ground near the camera. Ground types 1..3 throw explosion
 * pieces tinted per ground type; types 4..5 throw spark tiers, and type 4
 * also leaves a timed smoke ring. `strength` (1..3) sets the piece count
 * and the angular spread. Pieces fan out on the local ground slope. */

void DrawEffect_ItemHitBurst_Spawn(Vec *pos, Vec *vel, signed char strength)
{
    float m[4][4];
    Vec p;
    DrawEffect *self;
    int count;
    int i;
    signed char ground;
    float spread2;
    float spread;
    float pitch;
    float roll;
    float speed;
    float yaw2;
    float yaw;

    if (500.0f < Vec3_DistanceSqrt(&g_drawEffectCamera.eye, pos)) {
        return;
    }
    Vec3_Copy(&p, pos);
    ground = ItemObject_GetGroundTypeAt(p, &p.y, 0);
    if (ground == 0) {
        return;
    }
    pitch = Item_ProbeForwardGroundPitch(p, 0.0f, 10.0f, 0.0f);
    roll = Item_ProbeLateralGroundPitch(p, 0.0f, 10.0f, 0.0f);
    Matrix4_Identity(m);
    Matrix4_PreMultiplyRotX(pitch, m, m);
    Matrix4_PreMultiplyRotZ(roll, m, m);
    speed = FAbs_FloatAsDouble(vel->y);
    if (speed < 3.0f) {
        speed = 3.0f;
    }
    if (5.0f < speed) {
        speed = 5.0f;
    }
    switch (ground) {
    case 1:
    case 2:
    case 3: {
        switch (strength) {
        case 1:
            count = 2;
            break;
        case 2:
            count = 4;
            break;
        case 3:
            count = 8;
            break;
        }
        yaw = 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f);
        spread = 0.5f * speed;
        for (i = 0; i < count; i++) {
            self = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
            if (self != 0) {
                Vec3_Copy(&self->pos, &p);
                self->pos.y += 1.5f;
                GetSpawnPosition(&self->vel, 0.0f, 0.0f,
                                 spread * Rand_RangeFloat(0.8f, 1.2f));
                Vec2_RotateY(&self->vel, &self->vel,
                             BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat((-15.0f), 15.0f) + yaw));
                TransformVelocity(&self->vel, m);
                switch (strength) {
                case 1:
                    self->flags[1] = 1;
                    break;
                case 2:
                    self->flags[1] = 1;
                    break;
                case 3:
                    self->flags[1] = 2;
                    break;
                }
                self->flags[3] = 2;
                switch (ground) {
                case 1:
                    Vec3_Copy(&self->offset, &g_groundTint1);
                    break;
                case 2:
                    Vec3_Copy(&self->offset, &g_groundTint2);
                    break;
                case 3:
                    Vec3_Copy(&self->offset, &g_groundTint3);
                    break;
                }
            }
            switch (strength) {
            case 1:
                yaw = BuildOrientationFromYaw(3.141592f + yaw);
                break;
            case 2:
                yaw = BuildOrientationFromYaw(1.570796f + yaw);
                break;
            case 3:
                yaw = BuildOrientationFromYaw(0.785398f + yaw);
                break;
            }
        }
        break;
    }
    case 4:
    case 5: {
        switch (strength) {
        case 1:
            count = 4;
            break;
        case 2:
            count = 8;
            break;
        case 3:
            count = 8;
            break;
        }
        yaw2 = 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f);
        spread2 = 0.5f * speed;
        for (i = 0; i < count; i++) {
            self = DrawEffect_SpawnDirect(DrawEffect_KartSparkTier_Update);
            if (self != 0) {
                Vec3_Copy(&self->pos, &p);
                GetSpawnPosition(&self->vel, 0.0f, 0.0f,
                                 spread2 * Rand_RangeFloat(0.8f, 1.2f));
                Vec2_RotateX(&self->vel, &self->vel, (-0.785398f));
                Vec2_RotateY(&self->vel, &self->vel,
                             BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat((-15.0f), 15.0f) + yaw2));
                TransformVelocity(&self->vel, m);
                self->flags[0] = strength;
                self->flags[1] = ground;
            }
            switch (strength) {
            case 1:
                yaw2 = BuildOrientationFromYaw(1.570796f + yaw2);
                break;
            case 2:
                yaw2 = BuildOrientationFromYaw(0.785398f + yaw2);
                break;
            case 3:
                yaw2 = BuildOrientationFromYaw(0.785398f + yaw2);
                break;
            }
        }
        if (ground == 4) {
            self = DrawEffect_SpawnDirect(DrawEffect_SmokeRingTimed_Update);
            if (self != 0) {
                Vec3_Copy(&self->pos, &p);
                self->pos.y += 1.0f;
                self->flags[0] = strength;
            }
        }
        break;
    }
    }
}

/* DrawEffect_ItemHitOriented_Spawn (0x800CB8C0): spawn the ground-type
 * specific impact effect (debris, smoke ring or sparks) at a hit position
 * near the camera. */

void DrawEffect_ItemHitOriented_Spawn(Vec *pos, Vec *vel, signed char kind)
{
    float m[4][4];
    Vec p;
    signed char ground;
    float pitch;
    float roll;
    DrawEffect *e;
    int type;

    if (500.0f < Vec3_DistanceSqrt(&g_drawEffectCamera.eye, pos)) {
        return;
    }
    Vec3_Copy(&p, pos);
    ground = ItemObject_GetGroundTypeAt(p, &p.y, 0);
    if (ground == 0) {
        return;
    }
    pitch = Item_ProbeForwardGroundPitch(p, 0.0f, 10.0f, 0.0f);
    roll = Item_ProbeLateralGroundPitch(p, 0.0f, 10.0f, 0.0f);
    Matrix4_Identity(m);
    Matrix4_PreMultiplyRotX(pitch, m, m);
    Matrix4_PreMultiplyRotZ(roll, m, m);
    Vec3_Magnitude_Wrapper(vel);
    type = ground;
    switch (type) {
    case 1:
        break;
    case 2:
    case 3:
        e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &p);
            e->pos.y += 1.5f;
            GetSpawnPosition(&e->vel, 0.0f, 0.0f, 0.0f);
            switch (kind) {
            case 1:
                e->flags[1] = 1;
                break;
            case 2:
                e->flags[1] = 1;
                break;
            case 3:
                e->flags[1] = 2;
                break;
            }
            switch (type) {
            case 2:
                e->flags[3] = 2;
                break;
            case 3:
                e->flags[3] = 0;
                break;
            }
            switch (type) {
            case 2:
                Vec3_Copy(&e->offset, &g_groundTint2);
                break;
            case 3:
                Vec3_Copy(&e->offset, &g_groundTint3);
                break;
            }
        }
        break;
    case 4:
        e = DrawEffect_SpawnDirect(DrawEffect_SmokeRingTimed_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &p);
            e->pos.y += 1.0f;
            e->flags[0] = kind;
        }
        break;
    case 5:
        e = DrawEffect_SpawnDirect(DrawEffect_KartSparkTier_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &p);
            Vec3_Copy(&e->vel, vel);
            Vec3_Scale(0.9f, &e->vel, &e->vel);
            Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f));
            e->vel.y += 1.5f;
            e->flags[0] = kind;
            e->flags[1] = ground;
        }
        break;
    }
}

void DrawEffect_ItemHitFx_Spawn(const Vec *at, int owner)
{
    Vec pos;
    DrawEffect *e;
    signed char ground;
    int i;

    if (500.0f < Vec3_DistanceSqrt(&g_drawEffectCamera.eye, at)) {
        return;
    }
    Vec3_Copy(&pos, at);
    ground = ItemObject_GetGroundTypeAt(pos, &pos.y, 0);
    if (ground == 0) {
        return;
    }
    switch (ground) {
    case 1:
    case 2:
    case 3:
        e = DrawEffect_SpawnDirect(DrawEffect_KartDustRing_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &pos);
            e->pos.y += 1.5f;
            e->flags[0] = ground;
            e->target = (unsigned char *)owner;
        }
        break;
    case 4:
    case 5:
        for (i = 0; i < 4; i++) {
            DrawEffect *s = DrawEffect_SpawnDirect(DrawEffect_KartSpark_Update);
            if (s != 0) {
                Vec3_Copy(&s->pos, &pos);
                s->pos.y += 1.0f;
                s->target = (unsigned char *)owner;
                s->flags[0] = ground;
            }
        }
        break;
    }
}

void DrawEffect_HitFlash_Update(DrawEffect *self)
{
    Vec pos;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResourceEx(&self->slot, 0x1B, 0);
        switch (self->flags[0]) {
        case 1:
            self->flash.size = 1.5f;
            break;
        case 2:
            self->flash.size = 3.0f;
            break;
        case 3:
            self->flash.size = 4.5f;
            break;
        }
        pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
        VfxSlot_SetRotationXYZFromVec(&self->slot, self->rot);
        self->flash.t = 0.0f;
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    self->flash.t += 0.1f;
    if (1.0f < self->flash.t) {
        DrawEffect_Free(self);
        return;
    }
    self->slot.alpha = 1.0f - self->flash.t;
    self->scale = 2.0f * (self->flash.t * self->flash.size);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
}

/* DrawEffect_KartSparkTier_Update (0x800CB344): free-flying spark
 * (resource 0x13/0x14, or 0x84/0x85 for kind 4) that sinks and drifts with
 * its velocity; size and lifetime (5/15/35 frames) follow the tier in
 * +0x190, kind 5 is half size. */

void DrawEffect_KartSparkTier_Update(DrawEffect *self)
{
    int i;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if ((int)(unsigned char)self->flags[1] == 4) {
            if (Rand_RangeIntMax(16) % 2) {
                VfxSlot_BindResourceEx(&self->slot, 0x84, 0);
            } else {
                VfxSlot_BindResourceEx(&self->slot, 0x85, 0);
            }
        } else if (Rand_RangeIntMax(16) % 4) {
            VfxSlot_BindResourceEx(&self->slot, 0x14, 0);
        } else {
            VfxSlot_BindResourceEx(&self->slot, 0x13, 0);
        }
        if ((int)(unsigned char)self->flags[1] == 4) {
            self->slot.alpha = 1.0f;
        } else {
            self->slot.alpha = 0.4f;
        }
        switch (self->flags[0]) {
        case 1:
            self->scaled.base = 1.5f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        case 2:
            self->scaled.base = 1.5f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        case 3:
            self->scaled.base = 3.0f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        }
        if ((int)(unsigned char)self->flags[1] == 5) {
            self->scaled.base *= 0.5f;
        }
        self->scaled.grow = 1.0f;
        switch (self->flags[0]) {
        case 1:
            self->timers[0] = 5;
            break;
        case 2:
            self->timers[0] = 15;
            break;
        case 3:
            self->timers[0] = 35;
            break;
        }
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    self->vel.y -= 0.09f;
    if (self->timers[0] == 0) {
        self->scaled.grow -= 0.2f;
        if (self->scaled.grow < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
    }
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    self->scale = self->scaled.base * self->scaled.grow;
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    for (i = 0; i < 4; i++) {
        DrawEffect_TickTimer(&self->timers[i]);
    }
}

/* DrawEffect_SmokeRingTimed_Update (0x800CB0C8): smoke ring (resource
 * 0x86) that waits 3 frames, then drifts with its velocity while growing;
 * the fade length (10/20/40 frames) and size depend on the tier in +0x190. */

void DrawEffect_SmokeRingTimed_Update(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        switch (self->step) {
        case DRAWEFFECT_STATE_SETUP:
            self->timers[0] = 3;
            self->step++;
        case DRAWEFFECT_STATE_RUN:
            if (self->timers[0] == 0) {
                self->state++;
            }
            break;
        }
        break;
    case 1:
        VfxSlot_BindResource(&self->slot, 0x86);
        self->slot.alpha = 1.0f;
        switch (self->flags[0]) {
        case 1:
            self->scaledFade.base = Rand_RangeFloat(0.8f, 1.2f);
            break;
        case 2:
            self->scaledFade.base = Rand_RangeFloat(0.8f, 1.2f);
            break;
        case 3:
            self->scaledFade.base = 2.0f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        }
        self->scaledFade.grow = 1.0f;
        switch (self->flags[0]) {
        case 1:
            self->scaledFade.fadeFrames = 10.0f;
            break;
        case 2:
            self->scaledFade.fadeFrames = 20.0f;
            break;
        case 3:
            self->scaledFade.fadeFrames = 40.0f;
            break;
        }
        self->state++;
    case 2:
        if (self->timers[0] == 0) {
            self->slot.alpha -= 1.0f / self->scaledFade.fadeFrames;
            if (self->slot.alpha < 0.0f) {
                DrawEffect_HideAndFree(self);
                return;
            }
        }
        self->scaledFade.grow += 0.1f;
        self->scale = self->scaledFade.base * self->scaledFade.grow;
        Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
        {
            Vec pos = self->pos;
            VfxSlot_SetPositionFromVec(&self->slot, &pos);
        }
        VfxSlot_SetScaleUniform(self->scale, &self->slot);
        break;
    }
    DrawEffect_TickTimers(self->timers);
}

/* DrawEffect_KartDustRing_Update (0x800CAE78): coloured dust puff
 * (resource 0x6D) trailing a tracked item at a random offset. The colour
 * comes from the tier in +0x190; it grows and fades once the item stops
 * homing or its 5..10-frame timer runs out. */

void DrawEffect_KartDustRing_Update(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (self->target == 0) {
            DrawEffect_Free(self);
            return;
        }
        VfxSlot_BindResourceEx(&self->slot, 0x6D, 0);
        switch (self->flags[0]) {
        case 1:
            Vec3_Copy(&self->slot.color, &g_groundTint1);
            break;
        case 2:
            Vec3_Copy(&self->slot.color, &g_groundTint2);
            break;
        case 3:
            Vec3_Copy(&self->slot.color, &g_groundTint3);
            break;
        }
        self->slot.visible = 1;
        self->slot.alpha = 1.0f;
        self->scaled.base = 2.0f * Rand_RangeFloat(0.8f, 1.2f);
        self->scaled.grow = 1.0f;
        self->offset.x = Rand_RangeFloat((-10.0f), 10.0f);
        self->offset.y = (-5.0f);
        self->offset.z = Rand_RangeFloat((-10.0f), 10.0f);
        self->timers[0] = Rand_RangeInt(5, 10);
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (Item_AdvanceTrackedHomingState(self->item, &self->offset, 1.0f) == 1 || self->timers[0] == 0) {
        self->scaled.grow += 0.1f;
        self->slot.alpha -= 0.1f;
        if (self->slot.alpha < 0.0f) {
            DrawEffect_HideAndFree(self);
            return;
        }
    }
    Vec3_Add_DestFirst(&self->pos, &self->item->position, &self->offset);
    self->scale = self->scaled.base * self->scaled.grow;
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimers(self->timers);
}

/* DrawEffect_KartSpark_Update (0x800CABEC): spark (resource 0x13/0x14, or
 * 0x84/0x85 for tier 4) trailing a tracked item at a random offset; it
 * fades once the item stops homing or its 10..40-frame timer runs out. */

void DrawEffect_KartSpark_Update(DrawEffect *self)
{
    int i;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (self->target == 0) {
            DrawEffect_Free(self);
            return;
        }
        if ((int)(unsigned char)self->flags[0] == 4) {
            if (Rand_RangeIntMax(15) < 10) {
                VfxSlot_BindResourceEx(&self->slot, 0x84, 0);
            } else {
                VfxSlot_BindResourceEx(&self->slot, 0x85, 0);
            }
        } else if (Rand_RangeIntMax(16) % 4) {
            VfxSlot_BindResourceEx(&self->slot, 0x14, 0);
        } else {
            VfxSlot_BindResourceEx(&self->slot, 0x13, 0);
        }
        self->slot.visible = 1;
        if ((int)(unsigned char)self->flags[0] == 4) {
            self->slot.alpha = 1.0f;
        } else {
            self->slot.alpha = 0.4f;
        }
        if ((int)(unsigned char)self->flags[0] == 4) {
            self->scaled.base = 2.0f * Rand_RangeFloat(0.5f, 1.5f);
        } else {
            self->scaled.base = Rand_RangeFloat(0.5f, 1.5f);
        }
        self->scaled.grow = 1.0f;
        self->offset.x = Rand_RangeFloat((-10.0f), 10.0f);
        self->offset.y = (-5.0f);
        self->offset.z = Rand_RangeFloat((-10.0f), 10.0f);
        self->timers[0] = Rand_RangeInt(10, 40);
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (Item_AdvanceTrackedHomingState(self->item, &self->offset, 1.0f) == 1 || self->timers[0] == 0) {
        self->slot.alpha -= 0.2f;
        if (self->slot.alpha < 0.0f) {
            DrawEffect_HideAndFree(self);
            return;
        }
    }
    Vec3_Add_DestFirst(&self->pos, &self->item->position, &self->offset);
    self->scale = self->scaled.base * self->scaled.grow;
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    for (i = 0; i < 4; i++) {
        DrawEffect_TickTimer(&self->timers[i]);
    }
}
