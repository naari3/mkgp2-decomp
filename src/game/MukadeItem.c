#include "game/voice/RaceVoice.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/clGame.h"

extern float AngleStepTowards_Shortest(float, float, float);
extern float BuildOrientationFromYaw(float);
extern void *DrawEffect_SpawnDirect();
extern unsigned char FinalLapCoinJump_CheckActiveForObject();
extern void GetSpawnPosition(Vec *, float, float, float);
extern short ItemAlias_HitRemapLookup();
extern void ItemHit_Dispatch();
extern int Item_AdvanceTetherToJoint13(float, float, float, ItemObject *, float *);
extern void Item_DecayVelocityScalar(void *, float);
extern int KartCharacterParam_GetIdentityIndex();
#include "game/KartItem.h"
extern float KartFxParam_GetConst1p5();
extern void KartItem_ApplyEffectToTarget();
extern int KartItem_QueryEffectStateFromIse();
extern void Mtx44_GetTranslation_RowMajor();
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional();
extern void Vec3_Add_DestFirst();
extern void Vec3_Copy();
extern void Vec3_Lerp(void *, void *, void *, float);
extern void Vec3_Subtract_DestFirst();
extern double sin(double);
extern unsigned int Effect_KartJoint15_Res7B_Update[];
extern const float g_mukadeHeadHeights[];
extern void *FindNearestDriverWithinConeAndRadius(void *, void *, int, float, float, float);
extern signed char ItemObject_GetGroundTypeAt();
extern void Item_AccelClampVelocity(void *, float, float);
extern int Item_AdvanceProjectileSimple(float, float, void *, void *);
extern void Item_BendVelocityByGroundProbe(void *, void *, float, float, float);
extern void Item_BounceOffWall(float, float, void *, void *, int, int);
extern int Item_CheckWallCollision();
extern void Item_HomingScanAndSteer();
extern void Item_InitLaunchFromKart(float, float, void *, void *);
#ifdef __MWERKS__
extern void Item_RenderCharacterScaledFromJoint12(void *item, const void *offset, const void *euler, int mode, float scale);
#else /* this unit passes the two vectors as addresses of its own copies (ItemCharacterRender.c) */
#define Item_RenderCharacterScaledFromJoint12 Item_RenderCharacterScaledFromJoint12_ByAddress
extern void Item_RenderCharacterScaledFromJoint12(void *item, const void *offset, const void *euler, int mode, float scale);
#endif
extern float KartCharacterParam_GetVfxBindHeightOffset();
extern void KartDriver_TransformWorldToLocalY0();
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed();
extern float Vec3_ToYaw();
extern const Vec g_mukadeBindOffset;
extern const Vec g_mukadeBindRotation;
extern void ItemObject_DecrementCategoryBudget();
extern int Item_OrbitAnchorKart(void *, void *, void *, float, float);
extern void SpriteSlot_Container_Free();
extern void SpriteSlot_InitNonLoop();
extern void SpriteSlot_SetTransform(void *, void *, void *, float);

/* Enter the retreat phase with the requested number of remaining tethers. */
static inline void MukadeItem_BeginRetreat(ItemObject *item, ItemWorkCommon *state, unsigned char count)
{
    item->step = 2;
    item->subStep = 0;
    state->u00.count = count;
}

static void MukadeItem_OrbitBack(ItemObject *item, ItemWorkCommon *state)
{
    switch (item->step) {
    case 0:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        item->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&state->anchor, &item->position, &item->hitBy->position);
        state->timers[0] = 30;
        item->step++;
    case 1:
    default:
        break;
    }
    Item_DecayVelocityScalar(item, 3.0f);
    if (Item_OrbitAnchorKart(item, &state->anchor, (void *)state->timers[0], 0.26179934f, 0.26179934f)) {
        item->sprite.animated = 0;
        item->state = 3;
        item->step = 0;
    }
}

void MukadeItem_Tick_HeldAndHoming_3839(ItemObject *item, ItemWorkCommon *state)
{
    struct Heights { float values[11]; } heights;
    Vec root, joint;
    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(state->target));
    if (FinalLapCoinJump_CheckActiveForObject(state->target)) item->sprite.animated = 0;
    else item->sprite.animated = 1;
    switch (item->step) {
    case 0:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        if (item->kind == 0x39) state->u00.count = 1;
        else state->u00.count = 3;
        item->step++;
        item->subStep = 0;
    case 1:
        switch (item->subStep) {
        case 0:
            state->timers[0] = 20;
            state->u14.groundY = 0.0f;
            state->u18.lift = 11.0f;
            state->u1C.gravity = 0.0f;
            state->wobble = 0.0f;
            item->subStep++;
        case 1:
            item->rotation.y = BuildOrientationFromYaw(0.34906578063964844f + item->rotation.y);
            state->wobble = BuildOrientationFromYaw(0.5235986709594727f + state->wobble);
            item->rotation.x = 0.26179933547973633f * (float)sin(state->wobble);
            if (state->timers[0] == 0) item->subStep++;
            break;
        case 2:
            item->rotation.x = AngleStepTowards_Shortest(item->rotation.x, 0.0f, 0.08726644515991211f);
            state->u1C.gravity += -0.10000000149011612f;
            break;
        }
        {
            float zero = 0.0f;
            state->u18.lift += state->u1C.gravity;
            if (state->u18.lift <= zero) state->u18.lift = zero;
        }
        heights = *(const struct Heights *)g_mukadeHeadHeights;
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(state->target, 15));
        joint.y += state->u18.lift + heights.values[KartCharacterParam_GetIdentityIndex(state->target)];
        state->u14.groundY += 0.20000000298023224f;
        if (1.0f < state->u14.groundY) state->u14.groundY = 1.0f;
        {
            Vec a, b = item->position;
            a = joint;
            Vec3_Lerp(&item->position, &a, &b, state->u14.groundY);
        }
        if (state->u18.lift <= 0.0f) {
            int effect = KartItem_QueryEffectStateFromIse(state->target);
            KartItem_ApplyEffectToTarget(item, state->target, effect);
            switch (effect) {
            case 1:
                RaceVoice_OnItemHitKart(state->driver, state->target, (short)ItemAlias_HitRemapLookup(item->kind), 0);
                ItemHit_Dispatch(item, 0, &item->position, state->target);
                {
                    Vec pos = item->position;
                    SoundMgr_PlaySE_Positional(0x85, &pos, 0);
                }
                {
                    char *fx = DrawEffect_SpawnDirect(Effect_KartJoint15_Res7B_Update);
                    if (fx != 0) {
                        Vec3_Copy(fx + 0x8c, &item->position);
                        *(float *)(fx + 0xb0) = item->scale;
                        *(void **)(fx + 0x11c) = state->target;
                    }
                }
                break;
            case 2:
                RaceVoice_OnItemBlocked(state->driver, state->target);
            case 3:
                if (effect == 3) RaceVoice_OnItemResult3(state->driver, state->target);
                {
                    Vec pos = item->position;
                    SoundMgr_PlaySE_Positional(0x85, &pos, 0);
                }
                break;
            case 4:
                RaceVoice_OnItemResult4(state->driver, state->target);
                item->step = 3;
                item->subStep = 0;
                return;
            case 5:
                MukadeItem_BeginRetreat(item, state, 1);
                state->u14.groundY = state->u1C.gravity;
                Vec3_Subtract_DestFirst(&state->anchor, &item->position, &root);
                return;
            }
            if (state->u00.count != 0) state->u00.count--;
            if (state->u00.count != 0) item->subStep = 0;
            else {
                MukadeItem_BeginRetreat(item, state, 0);
                Vec3_Subtract_DestFirst(&state->anchor, &item->position, &root);
                return;
            }
        }
        Item_DecayVelocityScalar(item, 3.0f * KartFxParam_GetConst1p5(state->target));
        break;
    case 2:
        switch (item->subStep) {
        case 0:
            if (state->u00.count == 0) state->u14.groundY = 2.0f;
            item->rotation.x = BuildOrientationFromYaw(0.17453289031982422f + item->rotation.x);
            state->timers[0] = 10;
            item->subStep++;
        case 1:
        default:
            break;
        }
        if (state->timers[0] == 0) {
            item->sprite.alpha -= 0.05000000074505806f;
            if (item->sprite.alpha < 0.0f) {
                item->sprite.animated = 0;
                item->state = 3;
                item->step = 0;
                return;
            }
        }
        state->u14.groundY += -0.10000000149011612f;
        state->anchor.y += state->u14.groundY;
        Vec3_Add_DestFirst(&item->position, &root, &state->anchor);
        item->rotation.x = BuildOrientationFromYaw(0.05235986411571503f + item->rotation.x);
        Item_DecayVelocityScalar(item, 3.0f * KartFxParam_GetConst1p5(state->target));
        break;
    case 3:
        switch (item->subStep) {
        case 0:
            GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
            item->sprite.castShadow = 0;
            state->u14.groundY = 0.0f;
            state->u18.lift = item->scale;
            item->subStep++;
        case 1:
        default:
            break;
        }
        if (Item_AdvanceTetherToJoint13(state->u18.lift, 0.08726644515991211f, 0.08726644515991211f, item, &state->u14.groundY)) {
            item->sprite.animated = 0;
            item->state = 3;
            item->step = 0;
        }
        break;
    }
}

void MukadeItem_TickHeldOrSnake_3839(ItemObject *item, ItemWorkCommon *state)
{
    Vec bind;
    Vec wall;
    switch (item->step) {
    case 0:
        if (item->variant != 0) {
            float speed = g_ccClass == 0 ? 17.0f : 22.0f;
            Vec probe = item->position;
            Item_BendVelocityByGroundProbe(&item->velocity, &probe, item->rotation.y,
                speed, 0.0f);
            {
                Vec pos = item->position;
                KartDriver_TransformWorldToLocalY0(&item->position, &pos, state->driver);
            }
            item->scale = 3.0f;
            item->sprite.alpha = 1.0f;
            item->sprite.animated = 1;
            item->step = 2;
            item->subStep = 0;
            break;
        }
        item->step++;
        item->subStep = 0;
    case 1:
        switch (item->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite, 1);
            item->sprite.animated = 1;
            item->sprite.alpha = 0.0f;
            item->subStep++;
        case 1:
            if (FinalLapCoinJump_CheckActiveForObject(state->driver)) item->sprite.animated = 0;
            else item->sprite.animated = 1;
            bind = g_mukadeBindOffset;
            bind.x = 1.8f + KartCharacterParam_GetVfxBindHeightOffset(state->driver);
            {
                Vec offset;
                Vec rotation = g_mukadeBindRotation;
                offset = bind;
                Item_RenderCharacterScaledFromJoint12(item, &offset, &rotation, 1, 3.0f);
            }
            switch (state->launch) {
            case 1:
                item->sprite.animated = 1;
                state->launch = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite, 0);
                Item_InitLaunchFromKart(5.0f, 0.0f, item, &state->anchor);
                item->step++;
                item->subStep = 0;
                break;
            case 2:
                state->launch = 0;
                item->sprite.animated = 0;
                item->state = 3;
                item->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&state->anchor, KartDriver_GetJointByIdx(state->driver, 12));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (item->subStep) {
        case 0:
            item->hitState = 1;
            item->sprite.castShadow = 1;
            {
                Vec pos = item->position;
                ItemObject_GetGroundTypeAt(&pos, &state->u14.groundY, 0);
            }
            state->u14.groundY = item->position.y - state->u14.groundY;
            state->timers[0] = 300;
            state->u18.lift = 0.0f;
            item->subStep++;
            item->mode = 0;
        case 1:
        default:
            break;
        }
        Item_HomingScanAndSteer(item, 0, 0);
        Item_AccelClampVelocity(item, g_ccClass == 0 ? 17.0f : 22.0f,
            g_ccClass == 0 ? 1.0f : 2.0f);
        RaceVoice_OnItemMove(&item->position);
        item->rotation.y = BuildOrientationFromYaw(0.34906578f + item->rotation.y);
        state->u18.lift = BuildOrientationFromYaw(0.5235987f + state->u18.lift);
        item->rotation.x = 0.26179934f * (float)sin(state->u18.lift);
        Item_DecayVelocityScalar(item, 3.0f);
        {
            Vec pos = item->position;
            state->target = FindNearestDriverWithinConeAndRadius(&pos, state->driver, 0,
                Vec3_ToYaw(&item->velocity), 0.785398f, 30.0f);
        }
        if (state->target != 0) {
            item->hitState = 0;
            item->state = 2;
            item->step = 0;
            item->mode = 0;
            break;
        }
        if (item->hitState == 2) {
            item->hitState = 0;
            if (item->hitSource == 1) {
                Vec pos = item->position;
                SoundMgr_PlaySE_Positional(0x86, &pos, 0);
                Vec3_Add_DestFirst(&item->velocity, &item->velocity, &item->hitImpulse);
                item->velocity.y = 2.0f;
                item->velocity.x *= 0.1f;
                item->velocity.z *= 0.1f;
                item->state = 2;
                item->step = 0;
                item->mode = 4;
            } else {
                item->state = 2;
                item->step = 0;
                item->mode = 6;
            }
            break;
        }
        if (Item_CheckWallCollision(item, &wall, 0)) {
            Vec normal;
            item->hitState = 0;
            normal = wall;
            Item_BounceOffWall(0.2f, 2.0f, item, &normal, 0x86, 2);
            item->rotation.x = BuildOrientationFromYaw(0.17453289f + item->rotation.x);
            item->state = 2;
            item->step = 0;
            item->mode = 7;
            break;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, item, &state->u14.groundY)) {
            item->hitState = 0;
            item->state = 2;
            item->step = 0;
            item->mode = 9;
            break;
        }
        if (state->timers[0] == 0) {
            item->hitState = 0;
            item->state = 2;
            item->step = 0;
            item->mode = 5;
        }
        break;
    }
}

static inline void MukadeItem_FallAndFade(ItemObject *item, ItemWorkCommon *state)
{
    switch (item->step) {
    case 0:
        {
            Vec pos = item->position;
            ItemObject_GetGroundTypeAt(&pos, &state->u14.groundY, 0);
        }
        if (item->mode != 5) state->timers[0] = 10;
        else state->timers[0] = 0;
        if (item->mode == 5) item->velocity.y = 0.0f;
        item->step++;
    case 1:
    default:
        break;
    }
    if (state->timers[0] == 0) {
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            item->sprite.animated = 0;
            item->state = 3;
            item->step = 0;
            return;
        }
    }
    if (item->mode != 5) item->velocity.y += (-0.1f);
    {
        float height;
        Vec pos = item->position;
        if (ItemObject_GetGroundTypeAt(&pos, &height, 0)) {
            item->position.y += height - state->u14.groundY;
            state->u14.groundY = height;
        }
    }
    if (item->mode != 5) item->rotation.x = BuildOrientationFromYaw(0.052359864f + item->rotation.x);
    Item_DecayVelocityScalar(item, 3.0f);
}

void MukadeItem_Dispatch_3839(ItemObject *item)
{
    ItemWorkCommon *state = &item->common;
    switch (item->state) {
    case 0:
        if (item->kind == 0x39) SpriteSlot_InitNonLoop(&item->sprite, 0x3d);
        else SpriteSlot_InitNonLoop(&item->sprite, 0x3e);
        item->hitPriority = 3;
        item->hitState = 0;
        item->state = 1;
        item->step = 0;
    case 1:
        MukadeItem_TickHeldOrSnake_3839(item, state);
        break;
    case 2:
        switch (item->mode) {
        case 0:
            MukadeItem_Tick_HeldAndHoming_3839(item, state);
            break;
        case 4:
            MukadeItem_FallAndFade(item, state);
            break;
        case 6:
            MukadeItem_OrbitBack(item, state);
            break;
        case 7:
            MukadeItem_FallAndFade(item, state);
            break;
        case 9:
            MukadeItem_FallAndFade(item, state);
            break;
        case 5:
            MukadeItem_FallAndFade(item, state);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(item);
        SpriteSlot_Container_Free(item);
        return;
    }
    Vec3_Add_DestFirst(&item->position, &item->position, &item->velocity);
    {
        Vec pos;
        Vec rotation = item->rotation;
        pos = item->position;
        SpriteSlot_SetTransform(&item->sprite, &pos, &rotation, item->scale);
    }
    if (state->timers[0]) state->timers[0]--;
    if (state->timers[1]) state->timers[1]--;
    if (state->timers[2]) state->timers[2]--;
    if (state->timers[3]) state->timers[3]--;
}
