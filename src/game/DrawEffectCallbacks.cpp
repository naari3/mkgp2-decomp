/* DrawEffect callbacks: what items throw up from the ground they touch (dust,
 * mud and water, rings on the water) and their flash on a wall. One unit:
 * DrawEffect_ItemHitBurst_Spawn reaches the ground tints through one pooled
 * base, which CW only does for objects its own unit defines. */
#include "game/DegToRad.h"
#include "game/TerrainFlags.h"
#include "game/DrawEffectAccess.h"
#include "game/DrawEffectSlotInline.h"
#include "game/MathLib.h"
#include "game/ItemObjectManager.h"

#include "game/DrawEffectPool.h"
#include "game/types/ItemObject.h"
#include "game/Item.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectCallbacks.h"
#include "game/AngleTurnInline.h"
#include "game/RandAngleInline.h"
#include "game/KeepWithin.h"

/* The dust colours of road, sand and mud ground (TerrainType 1..3); they
 * share the TU's data-section base register. */
Vec g_groundTintRoad = { 1.0f, 1.0f, 1.0f };

Vec g_groundTintSand = { 1.0f, 1.0f, 0.9f };

Vec g_groundTintMud = { 0.65f, 0.55f, 0.25f };

/* Defined below. */
void Effect_MudOrWater_Update(DrawEffect *self);
void Effect_ShellHit_Update(DrawEffect *self);
void Effect_ItemDust_Update(DrawEffect *self);
void Effect_WaterRingTimed_Update(DrawEffect *self);
void Effect_MudOrWaterDrop_Update(DrawEffect *self);

static void TransformVelocity(Vec *v, float m[4][4]) {
    Mtx44_TransformVec3(v, m, *v);
}

/* The flash of an item hitting a wall (Item_BounceOffWall): a
 * Effect_ShellHit_Update effect of size `kind` (0: none) facing away
 * from the wall normal `dir`, only within 500 of the camera; vel is unused. */
void DrawEffect_WallHitFlash_Spawn(Vec pos, Vec vel, signed char kind, Vec dir)
{
    if (kind != 0 && !(500.0f < Vec3_Distance(&g_drawEffectCamera.eye, &pos))) {
        DrawEffect *flash = DrawEffect_SpawnDirect(Effect_ShellHit_Update);
        if (flash != 0) {
            Vec3_Copy(&flash->pos, &pos);
            flash->rot.y = Angle_Wrap(DEG_TO_RAD(180.0f) + Vec3_ToYaw(&dir));
            flash->work.impact.strength = kind;
        }
    }
}

/* A ring on the water at place. */
static inline void SpawnWaterRing(const Vec &place, signed char strength) {
    DrawEffect *ring = DrawEffect_SpawnDirect(Effect_WaterRingTimed_Update);
    if (ring != 0) {
        Vec3_Copy(&ring->pos, &place);
        ring->pos.y += 1.0f;
        ring->work.impact.strength = strength;
    }
}

/* The turn that lays an effect on ground with this pitch and roll. */
static inline void SetSlope(float (*m)[4], float pitch, float roll) {
    Matrix4_Identity(m);
    Matrix4_PreMultiplyRotX(pitch, m, m);
    Matrix4_PreMultiplyRotZ(roll, m, m);
}

/* One puff of dust in the colour of the ground, outwards along the slope m. */
static inline void ThrowDust(DrawEffect *self, Vec &place, float (*m)[4], signed char strength, signed char ground,
                             float yaw, float speed) {
    if (self != 0) {
        Vec3_Copy(&self->pos, &place);
        self->pos.y += 1.5f;
        Vec3_Set(&self->vel, 0.0f, 0.0f, speed * Rand_RangeFloat(0.8f, 1.2f));
        Vec2_RotateY(&self->vel, &self->vel,
                     Angle_Wrap(DEG_TO_RAD(Rand_RangeFloat(-15.0f, 15.0f)) + yaw));
        TransformVelocity(&self->vel, m);
        switch (strength) {
        case HITFX_SMALL:
            self->work.smoke.size = SMOKE_SMALL;
            break;
        case HITFX_MEDIUM:
            self->work.smoke.size = SMOKE_SMALL;
            break;
        case HITFX_LARGE:
            self->work.smoke.size = SMOKE_NORMAL;
            break;
        }
        self->work.smoke.shade = SMOKE_THIN;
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
}

/* One splash of water or mud, outwards along the slope m. */
static inline void ThrowWater(DrawEffect *self, Vec &place, float (*m)[4], signed char strength, signed char ground,
                              float yaw, float speed) {
    if (self != 0) {
        Vec3_Copy(&self->pos, &place);
        Vec3_Set(&self->vel, 0.0f, 0.0f, speed * Rand_RangeFloat(0.8f, 1.2f));
        Vec2_RotateX(&self->vel, &self->vel, DEG_TO_RAD(-45.0f));
        Vec2_RotateY(&self->vel, &self->vel,
                     Angle_Wrap(DEG_TO_RAD(Rand_RangeFloat(-15.0f, 15.0f)) + yaw));
        TransformVelocity(&self->vel, m);
        self->work.impact.strength = strength;
        self->work.impact.ground = ground;
    }
}

/* What an item throws up all round where it hits the ground, within 500 of
 * the camera: puffs of dust in the ground's colour on road, sand and mud,
 * drops on the two splash grounds, with a ring on water. `strength`
 * (HitFxStrength) sets how many. They fly out along the slope. */
void DrawEffect_ItemHitBurst_Spawn(Vec pos, Vec vel, signed char strength) {
    float m[4][4];
    Vec place;
    DrawEffect *self;
    int count;
    float waterSpread;
    float spread;
    float pitch;
    float roll;
    float speed;
    float waterYaw;
    float yaw;

    if (500.0f < Vec3_Distance(&g_drawEffectCamera.eye, &pos)) {
        return;
    }
    Vec3_Copy(&place, &pos);
    signed char ground = ItemObject_GetGroundTypeAt(place, &place.y);
    if (ground == TERRAIN_NONE) {
        return;
    }
    pitch = Item_ProbeForwardGroundPitch(place, 0.0f, 10.0f, 0.0f);
    roll = Item_ProbeLateralGroundPitch(place, 0.0f, 10.0f, 0.0f);
    SetSlope(m, pitch, roll);
    speed = Math_FAbs(vel.y);
    KeepWithin(speed, 3.0f, 5.0f);
    switch (ground) {
    case TERRAIN_ROAD:
    case TERRAIN_SAND:
    case TERRAIN_MUD: {
        switch (strength) {
        case HITFX_SMALL:
            count = 2;
            break;
        case HITFX_MEDIUM:
            count = 4;
            break;
        case HITFX_LARGE:
            count = 8;
            break;
        }
        yaw = DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f));
        spread = 0.5f * speed;
        for (int i = 0; i < count; i++) {
            self = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
            ThrowDust(self, place, m, strength, ground, yaw, spread);
            switch (strength) {
            case HITFX_SMALL:
                Angle_TurnBy(yaw, 180.0f);
                break;
            case HITFX_MEDIUM:
                Angle_TurnBy(yaw, 90.0f);
                break;
            case HITFX_LARGE:
                Angle_TurnBy(yaw, 45.0f);
                break;
            }
        }
        break;
    }
    case TERRAIN_WATER_SPLASH:
    case TERRAIN_MUD_SPLASH: {
        switch (strength) {
        case HITFX_SMALL:
            count = 4;
            break;
        case HITFX_MEDIUM:
            count = 8;
            break;
        case HITFX_LARGE:
            count = 8;
            break;
        }
        waterYaw = DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f));
        waterSpread = 0.5f * speed;
        for (int i = 0; i < count; i++) {
            self = DrawEffect_SpawnDirect(Effect_MudOrWaterDrop_Update);
            ThrowWater(self, place, m, strength, ground, waterYaw, waterSpread);
            switch (strength) {
            case HITFX_SMALL:
                Angle_TurnBy(waterYaw, 90.0f);
                break;
            case HITFX_MEDIUM:
                Angle_TurnBy(waterYaw, 45.0f);
                break;
            case HITFX_LARGE:
                Angle_TurnBy(waterYaw, 45.0f);
                break;
            }
        }
        if (ground == TERRAIN_WATER_SPLASH) {
            SpawnWaterRing(place, strength);
        }
        break;
    }
    }
}

/* The dust of a hit on sand or mud: its place, size and colour. */
static inline void SetDust(DrawEffect *effect, Vec &place, signed char kind, signed char ground) {
    if (effect != 0) {
        Vec3_Copy(&effect->pos, &place);
        effect->pos.y += 1.5f;
        Vec3_Set(&effect->vel, 0.0f, 0.0f, 0.0f);
        switch (kind) {
        case HITFX_SMALL:
            effect->work.smoke.size = SMOKE_SMALL;
            break;
        case HITFX_MEDIUM:
            effect->work.smoke.size = SMOKE_SMALL;
            break;
        case HITFX_LARGE:
            effect->work.smoke.size = SMOKE_NORMAL;
            break;
        }
        switch (ground) {
        case TERRAIN_SAND:
            effect->work.smoke.shade = SMOKE_THIN;
            break;
        case TERRAIN_MUD:
            effect->work.smoke.shade = SMOKE_HALF;
            break;
        }
        switch (ground) {
        case TERRAIN_SAND:
            Vec3_Copy(&effect->work.offset, &g_groundTintSand);
            break;
        case TERRAIN_MUD:
            Vec3_Copy(&effect->work.offset, &g_groundTintMud);
            break;
        }
    }
}

/* What an item moving along at vel throws up from the ground, within 500 of
 * the camera: nothing on road, one puff of dust on sand and mud, a ring on
 * water, and one drop flying on with it on splashing mud. */
void DrawEffect_ItemHitOriented_Spawn(Vec pos, Vec vel, signed char kind) {
    float m[4][4];
    Vec place;
    DrawEffect *effect;

    if (500.0f < Vec3_Distance(&g_drawEffectCamera.eye, &pos)) {
        return;
    }
    Vec3_Copy(&place, &pos);
    signed char ground = ItemObject_GetGroundTypeAt(place, &place.y);
    if (ground == TERRAIN_NONE) {
        return;
    }
    float pitch = Item_ProbeForwardGroundPitch(place, 0.0f, 10.0f, 0.0f);
    float roll = Item_ProbeLateralGroundPitch(place, 0.0f, 10.0f, 0.0f);
    SetSlope(m, pitch, roll);
    Vec3_Magnitude(&vel);
    switch (ground) {
    case TERRAIN_ROAD:
        break;
    case TERRAIN_SAND:
    case TERRAIN_MUD:
        effect = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
        SetDust(effect, place, kind, ground);
        break;
    case TERRAIN_WATER_SPLASH:
        SpawnWaterRing(place, kind);
        break;
    case TERRAIN_MUD_SPLASH:
        effect = DrawEffect_SpawnDirect(Effect_MudOrWaterDrop_Update);
        if (effect != 0) {
            Vec3_Copy(&effect->pos, &place);
            Vec3_Copy(&effect->vel, &vel);
            Vec3_Scale(0.9f, &effect->vel, &effect->vel);
            Vec2_RotateY(&effect->vel, &effect->vel, Rand_Angle(-10.0f, 10.0f));
            effect->vel.y += 1.5f;
            effect->work.impact.strength = kind;
            effect->work.impact.ground = ground;
        }
        break;
    }
}

/* The dust or splash of an item landing at `at` (within 500 of the camera):
 * a puff of dust on road, sand and mud, four drops on water and mud
 * splashes, by the ground under it. */
void DrawEffect_ItemHitFx_Spawn(Vec at, ItemObject *owner)
{
    Vec pos;
    DrawEffect *effect;

    if (500.0f < Vec3_Distance(&g_drawEffectCamera.eye, &at)) {
        return;
    }
    Vec3_Copy(&pos, &at);
    signed char ground = ItemObject_GetGroundTypeAt(pos, &pos.y);
    if (ground == TERRAIN_NONE) {
        return;
    }
    switch (ground) {
    case TERRAIN_ROAD:
    case TERRAIN_SAND:
    case TERRAIN_MUD:
        effect = DrawEffect_SpawnDirect(Effect_ItemDust_Update);
        if (effect != 0) {
            Vec3_Copy(&effect->pos, &pos);
            effect->pos.y += 1.5f;
            effect->work.spray.ground = ground;
            effect->work.item = owner;
        }
        break;
    case TERRAIN_WATER_SPLASH:
    case TERRAIN_MUD_SPLASH:
        for (int i = 0; i < 4; i++) {
            DrawEffect *splash = DrawEffect_SpawnDirect(Effect_MudOrWater_Update);
            if (splash != 0) {
                Vec3_Copy(&splash->pos, &pos);
                splash->pos.y += 1.0f;
                splash->work.item = owner;
                splash->work.spray.ground = ground;
            }
        }
        break;
    }
}

/* The shell hit flash: grows (size 1.5, 3 or 4.5 by work.impact.strength) and fades
 * over 10 frames. */
void Effect_ShellHit_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_KOURA_HIT);
        switch (self->work.impact.strength) {
        case HITFX_SMALL:
            self->work.flash.size = 1.5f;
            break;
        case HITFX_MEDIUM:
            self->work.flash.size = 3.0f;
            break;
        case HITFX_LARGE:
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

/* A thrown drop of mud (FXMODEL_DORO_L/_S) or, on TERRAIN_WATER_SPLASH
 * ground (work.impact.ground), of water (FXMODEL_TIP_WATER1/2): it falls, and
 * shrinks away after 5, 15 or 35 frames. That time and its size follow
 * work.impact.strength; mud is half the size. */
void Effect_MudOrWaterDrop_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if ((int)(unsigned char)self->work.impact.ground == TERRAIN_WATER_SPLASH) {
            self->BindEither(FXMODEL_TIP_WATER1, FXMODEL_TIP_WATER2);
        } else if (Rand_RangeIntMax(16) % 4) {
            self->slot.BindResourceEx(FXMODEL_DORO_S);
        } else {
            self->slot.BindResourceEx(FXMODEL_DORO_L);
        }
        if (self->work.impact.ground == TERRAIN_WATER_SPLASH) {
            self->slot.alpha = 1.0f;
        } else {
            self->slot.alpha = 0.4f;
        }
        switch (self->work.impact.strength) {
        case HITFX_SMALL:
            self->work.scaled.base = 1.5f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        case HITFX_MEDIUM:
            self->work.scaled.base = 1.5f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        case HITFX_LARGE:
            self->work.scaled.base = 3.0f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        }
        if (self->work.impact.ground == TERRAIN_MUD_SPLASH) {
            self->work.scaled.base *= 0.5f;
        }
        self->work.scaled.grow = 1.0f;
        switch (self->work.impact.strength) {
        case HITFX_SMALL:
            self->work.timers[0] = 5;
            break;
        case HITFX_MEDIUM:
            self->work.timers[0] = 15;
            break;
        case HITFX_LARGE:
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
    self->Move();
    self->UpdateGrownScale();
    self->PlaceSlotUnturned();
    for (int i = 0; i < 4; i++) {
        Timer_Tick(&self->work.timers[i]);
    }
}

/* Water ring (FXMODEL_PLATE_WATERRING) that waits 3 frames, then drifts with
 * its velocity while growing; the fade length (10/20/40 frames) and size
 * depend on the strength in work.impact.strength. */
void Effect_WaterRingTimed_Update(DrawEffect *self) {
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
        switch (self->work.impact.strength) {
        case HITFX_SMALL:
            self->work.scaledFade.base = Rand_RangeFloat(0.8f, 1.2f);
            break;
        case HITFX_MEDIUM:
            self->work.scaledFade.base = Rand_RangeFloat(0.8f, 1.2f);
            break;
        case HITFX_LARGE:
            self->work.scaledFade.base = 2.0f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        }
        self->work.scaledFade.grow = 1.0f;
        switch (self->work.impact.strength) {
        case HITFX_SMALL:
            self->work.scaledFade.fadeFrames = 10.0f;
            break;
        case HITFX_MEDIUM:
            self->work.scaledFade.fadeFrames = 20.0f;
            break;
        case HITFX_LARGE:
            self->work.scaledFade.fadeFrames = 40.0f;
            break;
        }
        self->state++;
    case DRAWEFFECT_STATE_OUT:
        if (self->work.timers[0] == 0 && self->FadeStep(1.0f / self->work.scaledFade.fadeFrames)) {
            self->HideAndFree();
            return;
        }
        self->work.scaledFade.grow += 0.1f;
        self->scale = self->work.scaledFade.base * self->work.scaledFade.grow;
        self->Move();
        self->PlaceSlotUnturned();
        break;
    }
    self->TickTimers();
}

/* A puff or drop behind an item: starts full grown at a random place under the
 * item. */
static inline void ItemSpray_Start(DrawEffect *self)
{
    self->work.scaled.grow = 1.0f;
    self->work.offset.x = Rand_RangeFloat(-10.0f, 10.0f);
    self->work.offset.y = -5.0f;
    self->work.offset.z = Rand_RangeFloat(-10.0f, 10.0f);
}

/* Keeps it at that place while the item flies on. */
static inline void ItemSpray_Place(DrawEffect *self)
{
    Vec3_Add_DestFirst(&self->pos, &self->work.item->position, &self->work.offset);
    self->UpdateGrownScale();
    self->PlaceSlotUnturned();
}

/* Coloured dust puff (FXMODEL_SMOKE_NORMAL_W) trailing a tracked item at a
 * random offset. The colour comes from the ground's TerrainType in
 * work.spray.ground; it grows and fades once the item stops homing or its
 * 5..10-frame timer runs out. */
void Effect_ItemDust_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (self->work.item == 0) {
            self->Free();
            return;
        }
        self->slot.BindResourceEx(FXMODEL_SMOKE_NORMAL_W);
        switch (self->work.spray.ground) {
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
        ItemSpray_Start(self);
        self->work.timers[0] = Rand_RangeInt(5, 10);
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.item->AdvanceTrackedHomingState(&self->work.offset, 1.0f) == 1 ||
        self->work.timers[0] == 0) {
        self->work.scaled.grow += 0.1f;
        if (self->FadeStep(0.1f)) {
            self->HideAndFree();
            return;
        }
    }
    ItemSpray_Place(self);
    self->TickTimers();
}

/* A drop of water or a lump of mud, each in two sizes. */
static inline void BindSplashModel(DrawEffect *self) {
    if ((int)(unsigned char)self->work.spray.ground == TERRAIN_WATER_SPLASH) {
        if (Rand_RangeIntMax(15) < 10) {
            self->slot.BindResourceEx(FXMODEL_TIP_WATER1);
        } else {
            self->slot.BindResourceEx(FXMODEL_TIP_WATER2);
        }
    } else if (Rand_RangeIntMax(16) % 4) {
        self->slot.BindResourceEx(FXMODEL_DORO_S);
    } else {
        self->slot.BindResourceEx(FXMODEL_DORO_L);
    }
}

/* Mud (FXMODEL_DORO_L/_S) or water (FXMODEL_TIP_WATER1/2, on
 * TERRAIN_WATER_SPLASH ground, work.spray.ground) trailing a tracked item at a
 * random offset; it fades once the item stops homing or its 10..40-frame
 * timer runs out. */
void Effect_MudOrWater_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (self->work.item == 0) {
            self->Free();
            return;
        }
        BindSplashModel(self);
        self->slot.visible = 1;
        if (self->work.spray.ground == TERRAIN_WATER_SPLASH) {
            self->slot.alpha = 1.0f;
        } else {
            self->slot.alpha = 0.4f;
        }
        if (self->work.spray.ground == TERRAIN_WATER_SPLASH) {
            self->work.scaled.base = 2.0f * Rand_RangeFloat(0.5f, 1.5f);
        } else {
            self->work.scaled.base = Rand_RangeFloat(0.5f, 1.5f);
        }
        ItemSpray_Start(self);
        self->work.timers[0] = Rand_RangeInt(10, 40);
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.item->AdvanceTrackedHomingState(&self->work.offset, 1.0f) == 1 ||
        self->work.timers[0] == 0) {
        if (self->FadeStep(0.2f)) {
            self->HideAndFree();
            return;
        }
    }
    ItemSpray_Place(self);
    for (int i = 0; i < 4; i++) {
        Timer_Tick(&self->work.timers[i]);
    }
}
