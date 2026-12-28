/* DrawEffect callbacks, 0x800CABEC..0x800CC1DC: what the karts' wheels throw
 * up (smoke rings, mud and water), trail dots, the item hit bursts and the
 * shell hit. */
#include "game/TerrainFlags.h"
#include "game/DrawEffectAccess.h"
#include "game/DrawEffectSlotInline.h"
#include "game/MathLib.h"
#include "game/types/CameraView.h"
#include "game/ItemObjectManager.h"

#include "game/DrawEffectPool.h"
#include "game/types/ItemObject.h"
#include "game/Item.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectCallbacks.h"

struct ItemObject;

/* The dust colours of road, sand and mud ground (TerrainType 1..3); they
 * share the TU's data-section base register. */
Vec g_groundTintRoad = { 1.0f, 1.0f, 1.0f };

Vec g_groundTintSand = { 1.0f, 1.0f, 0.9f };

Vec g_groundTintMud = { 0.65f, 0.55f, 0.25f };

/* Defined below. */
extern void DrawEffect_MudOrWater_Update(DrawEffect *self);

static inline void TransformVelocity(Vec *v, float m[4][4]) {
    Mtx44_TransformVec3(v, m, *v);
}

/* Defined below. */
extern void DrawEffect_ShellHit_Update(DrawEffect *effect);

void DrawEffect_KartSmokeRing_Update(DrawEffect *self);
void DrawEffect_WaterRingTimed_Update(DrawEffect *self);
void DrawEffect_MudOrWaterTier_Update(DrawEffect *self);
extern "C" void DrawEffect_WallHitFlash_Spawn(Vec pos, Vec vel, signed char kind, Vec dir);

/* The flash of an item hitting a wall (Item_BounceOffWall): a
 * DrawEffect_ShellHit_Update effect of size `kind` (0: none) facing away
 * from the wall normal `dir`, only within 500 of the camera; vel is unused. */
extern "C" void DrawEffect_WallHitFlash_Spawn(Vec pos, Vec vel, signed char kind, Vec dir)
{
    DrawEffect *e;

    if (kind != 0) {
        if (!(500.0f < Vec3_DistanceSqrt(&g_drawEffectCamera.eye, &pos))) {
            e = DrawEffect_SpawnDirect(DrawEffect_ShellHit_Update);
            if (e != 0) {
                Vec3_Copy(&e->pos, &pos);
                e->rot.y = Angle_Wrap(3.141592f + Vec3_ToYaw(&dir));
                e->work.flags[0] = kind;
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

void DrawEffect_ItemHitBurst_Spawn(Vec pos, Vec vel, signed char strength) {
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

    if (500.0f < Vec3_DistanceSqrt(&g_drawEffectCamera.eye, &pos)) {
        return;
    }
    Vec3_Copy(&p, &pos);
    ground = ItemObject_GetGroundTypeAt(p, &p.y, 0);
    if (ground == TERRAIN_NONE) {
        return;
    }
    pitch = Item_ProbeForwardGroundPitch(p, 0.0f, 10.0f, 0.0f);
    roll = Item_ProbeLateralGroundPitch(p, 0.0f, 10.0f, 0.0f);
    Matrix4_Identity(m);
    Matrix4_PreMultiplyRotX(pitch, m, m);
    Matrix4_PreMultiplyRotZ(roll, m, m);
    speed = FAbs_FloatAsDouble(vel.y);
    if (speed < 3.0f) {
        speed = 3.0f;
    }
    if (5.0f < speed) {
        speed = 5.0f;
    }
    switch (ground) {
    case TERRAIN_ROAD:
    case TERRAIN_SAND:
    case TERRAIN_MUD: {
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
        yaw = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        spread = 0.5f * speed;
        for (i = 0; i < count; i++) {
            self = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
            if (self != 0) {
                Vec3_Copy(&self->pos, &p);
                self->pos.y += 1.5f;
                Vec3_Set(&self->vel, 0.0f, 0.0f, spread * Rand_RangeFloat(0.8f, 1.2f));
                Vec2_RotateY(&self->vel, &self->vel,
                             Angle_Wrap(0.017453289f * Rand_RangeFloat(-15.0f, 15.0f) + yaw));
                TransformVelocity(&self->vel, m);
                switch (strength) {
                case 1:
                    self->work.flags[1] = 1;
                    break;
                case 2:
                    self->work.flags[1] = 1;
                    break;
                case 3:
                    self->work.flags[1] = 2;
                    break;
                }
                self->work.flags[3] = 2;
                switch (ground) {
                case TERRAIN_ROAD:
                    Vec3_Copy(&self->work.offset, &g_groundTintRoad);
                    break;
                case TERRAIN_SAND:
                    Vec3_Copy(&self->work.offset, &g_groundTintSand);
                    break;
                case TERRAIN_MUD:
                    Vec3_Copy(&self->work.offset, &g_groundTintMud);
                    break;
                }
            }
            switch (strength) {
            case 1:
                yaw = Angle_Wrap(3.141592f + yaw);
                break;
            case 2:
                yaw = Angle_Wrap(1.570796f + yaw);
                break;
            case 3:
                yaw = Angle_Wrap(0.785398f + yaw);
                break;
            }
        }
        break;
    }
    case TERRAIN_WATER_SPLASH:
    case TERRAIN_MUD_SPLASH: {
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
        yaw2 = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        spread2 = 0.5f * speed;
        for (i = 0; i < count; i++) {
            self = DrawEffect_SpawnDirect(DrawEffect_MudOrWaterTier_Update);
            if (self != 0) {
                Vec3_Copy(&self->pos, &p);
                Vec3_Set(&self->vel, 0.0f, 0.0f, spread2 * Rand_RangeFloat(0.8f, 1.2f));
                Vec2_RotateX(&self->vel, &self->vel, -0.785398f);
                Vec2_RotateY(&self->vel, &self->vel,
                             Angle_Wrap(0.017453289f * Rand_RangeFloat(-15.0f, 15.0f) + yaw2));
                TransformVelocity(&self->vel, m);
                self->work.flags[0] = strength;
                self->work.flags[1] = ground;
            }
            switch (strength) {
            case 1:
                yaw2 = Angle_Wrap(1.570796f + yaw2);
                break;
            case 2:
                yaw2 = Angle_Wrap(0.785398f + yaw2);
                break;
            case 3:
                yaw2 = Angle_Wrap(0.785398f + yaw2);
                break;
            }
        }
        if (ground == 4) {
            self = DrawEffect_SpawnDirect(DrawEffect_WaterRingTimed_Update);
            if (self != 0) {
                Vec3_Copy(&self->pos, &p);
                self->pos.y += 1.0f;
                self->work.flags[0] = strength;
            }
        }
        break;
    }
    }
}

/* DrawEffect_ItemHitOriented_Spawn (0x800CB8C0): spawn the ground-type
 * specific impact effect (debris, smoke ring or sparks) at a hit position
 * near the camera. */

void DrawEffect_ItemHitOriented_Spawn(Vec pos, Vec vel, signed char kind) {
    float m[4][4];
    Vec p;
    signed char ground;
    float pitch;
    float roll;
    DrawEffect *e;
    int type;

    if (500.0f < Vec3_DistanceSqrt(&g_drawEffectCamera.eye, &pos)) {
        return;
    }
    Vec3_Copy(&p, &pos);
    ground = ItemObject_GetGroundTypeAt(p, &p.y, 0);
    if (ground == TERRAIN_NONE) {
        return;
    }
    pitch = Item_ProbeForwardGroundPitch(p, 0.0f, 10.0f, 0.0f);
    roll = Item_ProbeLateralGroundPitch(p, 0.0f, 10.0f, 0.0f);
    Matrix4_Identity(m);
    Matrix4_PreMultiplyRotX(pitch, m, m);
    Matrix4_PreMultiplyRotZ(roll, m, m);
    Vec3_Magnitude(&vel);
    type = ground;
    switch (type) {
    case TERRAIN_ROAD:
        break;
    case TERRAIN_SAND:
    case TERRAIN_MUD:
        e = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &p);
            e->pos.y += 1.5f;
            Vec3_Set(&e->vel, 0.0f, 0.0f, 0.0f);
            switch (kind) {
            case 1:
                e->work.flags[1] = 1;
                break;
            case 2:
                e->work.flags[1] = 1;
                break;
            case 3:
                e->work.flags[1] = 2;
                break;
            }
            switch (type) {
            case TERRAIN_SAND:
                e->work.flags[3] = 2;
                break;
            case TERRAIN_MUD:
                e->work.flags[3] = 0;
                break;
            }
            switch (type) {
            case TERRAIN_SAND:
                Vec3_Copy(&e->work.offset, &g_groundTintSand);
                break;
            case TERRAIN_MUD:
                Vec3_Copy(&e->work.offset, &g_groundTintMud);
                break;
            }
        }
        break;
    case TERRAIN_WATER_SPLASH:
        e = DrawEffect_SpawnDirect(DrawEffect_WaterRingTimed_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &p);
            e->pos.y += 1.0f;
            e->work.flags[0] = kind;
        }
        break;
    case TERRAIN_MUD_SPLASH:
        e = DrawEffect_SpawnDirect(DrawEffect_MudOrWaterTier_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &p);
            Vec3_Copy(&e->vel, &vel);
            Vec3_Scale(0.9f, &e->vel, &e->vel);
            Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f));
            e->vel.y += 1.5f;
            e->work.flags[0] = kind;
            e->work.flags[1] = ground;
        }
        break;
    }
}

/* The dust or splash of an item landing at `at` (within 500 of the camera):
 * a smoke ring on road, sand and mud, four drops on water and mud
 * splashes, by the ground under it. */
extern "C" void DrawEffect_ItemHitFx_Spawn(Vec at, ItemObject *owner)
{
    Vec pos;
    DrawEffect *e;
    signed char ground;
    int i;

    if (500.0f < Vec3_DistanceSqrt(&g_drawEffectCamera.eye, &at)) {
        return;
    }
    Vec3_Copy(&pos, &at);
    ground = ItemObject_GetGroundTypeAt(pos, &pos.y, 0);
    if (ground == TERRAIN_NONE) {
        return;
    }
    switch (ground) {
    case TERRAIN_ROAD:
    case TERRAIN_SAND:
    case TERRAIN_MUD:
        e = DrawEffect_SpawnDirect(DrawEffect_KartSmokeRing_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &pos);
            e->pos.y += 1.5f;
            e->work.flags[0] = ground;
            e->work.target = owner;
        }
        break;
    case TERRAIN_WATER_SPLASH:
    case TERRAIN_MUD_SPLASH:
        for (i = 0; i < 4; i++) {
            DrawEffect *s = DrawEffect_SpawnDirect(DrawEffect_MudOrWater_Update);
            if (s != 0) {
                Vec3_Copy(&s->pos, &pos);
                s->pos.y += 1.0f;
                s->work.target = owner;
                s->work.flags[0] = ground;
            }
        }
        break;
    }
}

/* The shell hit flash: grows (size 1.5, 3 or 4.5 by flags[0]) and fades
 * over 10 frames. */
void DrawEffect_ShellHit_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_KOURA_HIT, 0);
        switch (self->work.flags[0]) {
        case 1:
            self->work.flash.size = 1.5f;
            break;
        case 2:
            self->work.flash.size = 3.0f;
            break;
        case 3:
            self->work.flash.size = 4.5f;
            break;
        }
        self->slot.SetPositionFromVec(self->pos);
        self->slot.SetRotationXYZFromVec(self->rot);
        self->work.flash.t = 0.0f;
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    self->work.flash.t += 0.1f;
    if (1.0f < self->work.flash.t) {
        self->Free();
        return;
    }
    self->slot.alpha = 1.0f - self->work.flash.t;
    self->scale = 2.0f * (self->work.flash.t * self->work.flash.size);
    self->slot.SetScaleUniform(self->scale);
}

/* DrawEffect_MudOrWaterTier_Update (0x800CB344): free-flying spark
 * (resource 0x13/0x14, or 0x84/0x85 on TERRAIN_WATER_SPLASH ground, its
 * TerrainType in work.flags[1]) that sinks and drifts with its velocity;
 * size and lifetime (5/15/35 frames) follow the strength in work.flags[0],
 * TERRAIN_MUD_SPLASH pieces are half size. */

void DrawEffect_MudOrWaterTier_Update(DrawEffect *self) {
    int i;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if ((int)(unsigned char)self->work.flags[1] == TERRAIN_WATER_SPLASH) {
            if (Rand_RangeIntMax(16) % 2) {
                self->slot.BindResourceEx(FXMODEL_TIP_WATER1, 0);
            } else {
                self->slot.BindResourceEx(FXMODEL_TIP_WATER2, 0);
            }
        } else if (Rand_RangeIntMax(16) % 4) {
            self->slot.BindResourceEx(FXMODEL_DORO_S, 0);
        } else {
            self->slot.BindResourceEx(FXMODEL_DORO_L, 0);
        }
        if ((int)(unsigned char)self->work.flags[1] == TERRAIN_WATER_SPLASH) {
            self->slot.alpha = 1.0f;
        } else {
            self->slot.alpha = 0.4f;
        }
        switch (self->work.flags[0]) {
        case 1:
            self->work.scaled.base = 1.5f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        case 2:
            self->work.scaled.base = 1.5f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        case 3:
            self->work.scaled.base = 3.0f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        }
        if ((int)(unsigned char)self->work.flags[1] == TERRAIN_MUD_SPLASH) {
            self->work.scaled.base *= 0.5f;
        }
        self->work.scaled.grow = 1.0f;
        switch (self->work.flags[0]) {
        case 1:
            self->work.timers[0] = 5;
            break;
        case 2:
            self->work.timers[0] = 15;
            break;
        case 3:
            self->work.timers[0] = 35;
            break;
        }
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    self->vel.y -= 0.09f;
    if (self->work.timers[0] == 0) {
        self->work.scaled.grow -= 0.2f;
        if (self->work.scaled.grow < 0.0f) {
            self->Free();
            return;
        }
    }
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    self->scale = self->work.scaled.base * self->work.scaled.grow;
    { self->slot.SetPositionFromVec(self->pos); }
    self->slot.SetScaleUniform(self->scale);
    for (i = 0; i < 4; i++) {
        DrawEffect_TickTimer(&self->work.timers[i]);
    }
}

/* DrawEffect_WaterRingTimed_Update (0x800CB0C8): water ring (resource
 * 0x86) that waits 3 frames, then drifts with its velocity while growing;
 * the fade length (10/20/40 frames) and size depend on the strength in
 * work.flags[0]. */

void DrawEffect_WaterRingTimed_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        switch (self->step) {
        case DRAWEFFECT_STATE_SETUP:
            self->work.timers[0] = 3;
            self->step++;
        case DRAWEFFECT_STATE_RUN:
            if (self->work.timers[0] == 0) {
                self->state++;
            }
            break;
        }
        break;
    case DRAWEFFECT_STATE_RUN:
        self->slot.BindResource(FXMODEL_PLATE_WATERRING);
        self->slot.alpha = 1.0f;
        switch (self->work.flags[0]) {
        case 1:
            self->work.scaledFade.base = Rand_RangeFloat(0.8f, 1.2f);
            break;
        case 2:
            self->work.scaledFade.base = Rand_RangeFloat(0.8f, 1.2f);
            break;
        case 3:
            self->work.scaledFade.base = 2.0f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        }
        self->work.scaledFade.grow = 1.0f;
        switch (self->work.flags[0]) {
        case 1:
            self->work.scaledFade.fadeFrames = 10.0f;
            break;
        case 2:
            self->work.scaledFade.fadeFrames = 20.0f;
            break;
        case 3:
            self->work.scaledFade.fadeFrames = 40.0f;
            break;
        }
        self->state++;
    case 2:
        if (self->work.timers[0] == 0) {
            self->slot.alpha -= 1.0f / self->work.scaledFade.fadeFrames;
            if (self->slot.alpha < 0.0f) {
                DrawEffect_HideAndFree(self);
                return;
            }
        }
        self->work.scaledFade.grow += 0.1f;
        self->scale = self->work.scaledFade.base * self->work.scaledFade.grow;
        Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
        { self->slot.SetPositionFromVec(self->pos); }
        self->slot.SetScaleUniform(self->scale);
        break;
    }
    DrawEffect_TickTimers(self->work.timers);
}

/* DrawEffect_KartSmokeRing_Update (0x800CAE78): coloured dust puff
 * (FXMODEL_SMOKE_NORMAL_W) trailing a tracked item at a random offset. The colour
 * comes from the ground's TerrainType in work.flags[0]; it grows and fades once the item stops
 * homing or its 5..10-frame timer runs out. */

void DrawEffect_KartSmokeRing_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (self->work.target == 0) {
            self->Free();
            return;
        }
        self->slot.BindResourceEx(FXMODEL_SMOKE_NORMAL_W, 0);
        switch (self->work.flags[0]) {
        case TERRAIN_ROAD:
            Vec3_Copy(&self->slot.color, &g_groundTintRoad);
            break;
        case TERRAIN_SAND:
            Vec3_Copy(&self->slot.color, &g_groundTintSand);
            break;
        case TERRAIN_MUD:
            Vec3_Copy(&self->slot.color, &g_groundTintMud);
            break;
        }
        self->slot.visible = 1;
        self->slot.alpha = 1.0f;
        self->work.scaled.base = 2.0f * Rand_RangeFloat(0.8f, 1.2f);
        self->work.scaled.grow = 1.0f;
        self->work.offset.x = Rand_RangeFloat(-10.0f, 10.0f);
        self->work.offset.y = -5.0f;
        self->work.offset.z = Rand_RangeFloat(-10.0f, 10.0f);
        self->work.timers[0] = Rand_RangeInt(5, 10);
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (Item_AdvanceTrackedHomingState(self->work.item, &self->work.offset, 1.0f) == 1 ||
        self->work.timers[0] == 0) {
        self->work.scaled.grow += 0.1f;
        self->slot.alpha -= 0.1f;
        if (self->slot.alpha < 0.0f) {
            DrawEffect_HideAndFree(self);
            return;
        }
    }
    Vec3_Add_DestFirst(&self->pos, &self->work.item->position, &self->work.offset);
    self->scale = self->work.scaled.base * self->work.scaled.grow;
    { self->slot.SetPositionFromVec(self->pos); }
    self->slot.SetScaleUniform(self->scale);
    DrawEffect_TickTimers(self->work.timers);
}

/* DrawEffect_MudOrWater_Update (0x800CABEC): mud (resource 0x13/0x14
 * [doro_l/_s.dat]) or water (0x84/0x85, on TERRAIN_WATER_SPLASH ground, work.flags[0]) trailing a tracked item at a random offset; it
 * fades once the item stops homing or its 10..40-frame timer runs out. */

void DrawEffect_MudOrWater_Update(DrawEffect *self) {
    int i;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (self->work.target == 0) {
            self->Free();
            return;
        }
        if ((int)(unsigned char)self->work.flags[0] == TERRAIN_WATER_SPLASH) {
            if (Rand_RangeIntMax(15) < 10) {
                self->slot.BindResourceEx(FXMODEL_TIP_WATER1, 0);
            } else {
                self->slot.BindResourceEx(FXMODEL_TIP_WATER2, 0);
            }
        } else if (Rand_RangeIntMax(16) % 4) {
            self->slot.BindResourceEx(FXMODEL_DORO_S, 0);
        } else {
            self->slot.BindResourceEx(FXMODEL_DORO_L, 0);
        }
        self->slot.visible = 1;
        if ((int)(unsigned char)self->work.flags[0] == TERRAIN_WATER_SPLASH) {
            self->slot.alpha = 1.0f;
        } else {
            self->slot.alpha = 0.4f;
        }
        if ((int)(unsigned char)self->work.flags[0] == TERRAIN_WATER_SPLASH) {
            self->work.scaled.base = 2.0f * Rand_RangeFloat(0.5f, 1.5f);
        } else {
            self->work.scaled.base = Rand_RangeFloat(0.5f, 1.5f);
        }
        self->work.scaled.grow = 1.0f;
        self->work.offset.x = Rand_RangeFloat(-10.0f, 10.0f);
        self->work.offset.y = -5.0f;
        self->work.offset.z = Rand_RangeFloat(-10.0f, 10.0f);
        self->work.timers[0] = Rand_RangeInt(10, 40);
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (Item_AdvanceTrackedHomingState(self->work.item, &self->work.offset, 1.0f) == 1 ||
        self->work.timers[0] == 0) {
        self->slot.alpha -= 0.2f;
        if (self->slot.alpha < 0.0f) {
            DrawEffect_HideAndFree(self);
            return;
        }
    }
    Vec3_Add_DestFirst(&self->pos, &self->work.item->position, &self->work.offset);
    self->scale = self->work.scaled.base * self->work.scaled.grow;
    { self->slot.SetPositionFromVec(self->pos); }
    self->slot.SetScaleUniform(self->scale);
    for (i = 0; i < 4; i++) {
        DrawEffect_TickTimer(&self->work.timers[i]);
    }
}
