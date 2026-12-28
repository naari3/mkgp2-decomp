#include "game/DrawEffectAccess.h"
#include "game/ItemTimer.h"
#include "game/DrawEffectFreeInline.h"
#include "game/DrawEffectSlotInline.h"
#include "game/MathLib.h"
#include "game/types/CameraView.h"
#include "game/VfxSlot.h"
#include "game/ItemObjectManager.h"

#include "game/DrawEffectPool.h"

#include "game/types/math_fns.h"


#include "game/Item.h"
#include "game/SoundMgr_SE.h"

/* Effect_SpinBurst_Update picks one of the first four resource ids at
 * random (.sdata 0x806CF310..0x806CF320). */
unsigned char g_spinBurstResIdsA[6] = { 0x3F, 0x40, 0x41, 0x42, 0x43, 0 };
unsigned char g_spinBurstResIdsB[6] = { 0x44, 0x45, 0x46, 0x47, 0x48, 0 };

#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectCoinFx.h"

void CoinJumpFx_SpawnSlots(DrawEffect *effect) {
    int i, j;
    DrawEffectWork *group = &effect->work;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 2; ++i) {
            for (j = 0; j < 2; ++j) {
                int index = i * 2 + j;
                group->children[index] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
                if (group->children[index]) {
                    if (i == 0) {
                        VfxSlot_BindResourceEx(&group->children[index]->slot, 0x2B, 0);
                    } else {
                        VfxSlot_BindResourceEx(&group->children[index]->slot, 0x2A, 0);
                    }
                    group->children[index]->slot.visible = 0;
                    switch (index) {
                    case 0:
                        group->coinJump.childPhase[index] = 0.0f;
                        break;
                    case 1:
                        group->coinJump.childPhase[index] = 45.0f;
                        break;
                    case 2:
                        group->coinJump.childPhase[index] = 0.0f;
                        break;
                    case 3:
                        group->coinJump.childPhase[index] = 30.0f;
                        break;
                    }
                }
            }
        }
        if (effect->variant) {
            group->children[4] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[4]) {
                VfxSlot_BindResourceEx(&group->children[4]->slot, 0x2C, 0);
                VfxSlot_SetUVScroll(&group->children[4]->slot, 0.0f, -0.033333335f);
                group->children[4]->slot.visible = 0;
                group->coinJump.spin = 0.0f;
            }
        }
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (effect->finished) {
        for (i = 0; i < 2; ++i) {
            for (j = 0; j < 2; ++j) {
                int index = i * 2 + j;
                DrawEffect_Free(group->children[index]);
                group->children[index] = 0;
            }
        }
        if (effect->variant) {
            DrawEffect_Free(group->children[4]);
            group->children[4] = 0;
        }
        DrawEffect_Free(effect);
    }
}

/* Spawns the sprites CoinJumpFx_UpdateParticleGrid places. */

void CoinJumpFx_UpdateParticleGrid(DrawEffect *effect, Vec position, float scale, float alpha) {
    if (effect) {
        float particleScale = 1.8f * scale;
        DrawEffectWork *group = &effect->work;
        DrawEffect *child;
        int i;
        int j;
        for (i = 0; i < 2; ++i) {
            for (j = 0; j < 2; ++j) {
                int index = i * 2 + j;
                if (group->children[index]) {
                    child = group->children[index];
                    Vec3_Copy(&child->pos, &position);
                    child->scale = particleScale;
                    child->slot.alpha = alpha;
                    if (i == 0) {
                        group->coinJump.childPhase[index] += 0.5f;
                        if (90.0f < group->coinJump.childPhase[index]) {
                            group->coinJump.childPhase[index] -= 90.0f;
                        }
                        child->rot.z = BuildOrientationFromYaw(0.017453289f *
                                                               (-6.0f * group->coinJump.childPhase[index]));
                        child->scale *= -0.006666667f * group->coinJump.childPhase[index] + 1.0f;
                        if (0.0f <= group->coinJump.childPhase[index] &&
                            group->coinJump.childPhase[index] <= 15.0f) {
                            child->slot.alpha *= 0.06666667f * group->coinJump.childPhase[index];
                        } else if (15.0f <= group->coinJump.childPhase[index] &&
                                   group->coinJump.childPhase[index] <= 70.0f) {
                        } else if (70.0f <= group->coinJump.childPhase[index] &&
                                   group->coinJump.childPhase[index] <= 90.0f) {
                            child->slot.alpha *= -0.05f * (group->coinJump.childPhase[index] - 70.0f) + 1.0f;
                        }
                    } else {
                        Vec delta;
                        float inv;
                        group->coinJump.childPhase[index] += 0.5f;
                        if (60.0f < group->coinJump.childPhase[index]) {
                            group->coinJump.childPhase[index] -= 60.0f;
                        }
                        Vec3_Subtract_DestFirst(&delta, &g_drawEffectCamera.eye, &child->pos);
                        inv = 1.0f / Vec3_Magnitude_Wrapper(&delta);
                        Vec3_Scale(scale * (5.0f * inv), &delta, &delta);
                        Vec3_Add_DestFirst(&child->pos, &child->pos, &delta);
                        if (0.0f <= group->coinJump.childPhase[index] &&
                            group->coinJump.childPhase[index] <= 30.0f) {
                            child->scale *= -0.003333334f * group->coinJump.childPhase[index] + 1.0f;
                        } else {
                            child->scale *=
                                -0.026666665f * (group->coinJump.childPhase[index] - 30.0f) + 0.9f;
                        }
                        if (0.0f <= group->coinJump.childPhase[index] &&
                            group->coinJump.childPhase[index] <= 15.0f) {
                            child->slot.alpha *= 0.06666667f * group->coinJump.childPhase[index];
                        }
                    }
                    VfxSlot_SetPositionFromVec(&child->slot, child->pos);
                    DrawEffect_UpdateSlotRotScale(child);
                    child->slot.visible = 1;
                }
            }
        }
        if (effect->variant) {
            child = group->children[4];
            if (child) {
                Vec delta;
                float inv;
                Vec3_Copy(&child->pos, &position);
                child->scale = 1.2f * scale;
                child->slot.alpha = alpha;
                group->coinJump.spin += 1.0f;
                if (360.0f < group->coinJump.spin) {
                    group->coinJump.spin -= 360.0f;
                }
                Vec3_Subtract_DestFirst(&delta, &g_drawEffectCamera.eye, &child->pos);
                inv = 1.0f / Vec3_Magnitude_Wrapper(&delta);
                Vec3_Scale(scale * (6.0f * inv), &delta, &delta);
                Vec3_Add_DestFirst(&child->pos, &child->pos, &delta);
                child->rot.z = BuildOrientationFromYaw(0.017453289f * (-group->coinJump.spin));
                VfxSlot_SetPositionFromVec(&child->slot, child->pos);
                DrawEffect_UpdateSlotRotScale(child);
                child->slot.visible = 1;
            }
        }
    }
}

void Effect_KartTrailRes3A_Update(DrawEffect *effect) {
    float root[4][4];
    float inverse[4][4];
    float matrix[4][4];
    Mtx_TransposeToMtx44(root, effect->work.driver->GetKartRootMtx());
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP: {
        VfxSlot_BindResource(&effect->slot, 0x3A);
        VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
        Mtx44_Inverse_GaussJordan(inverse, root);
        Mtx44_TransformVec3(&effect->work.offset, inverse, effect->pos);
        effect->slot.alpha = 1.0f;
        effect->work.ramp.t = 0.0f;
        effect->work.timers[0] = 10;
        ++effect->state;
        break;
    }
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (effect->work.timers[0] == 0) {
        effect->slot.alpha -= 0.4f;
        if (effect->slot.alpha < 0.0f) {
            DrawEffect_Free(effect);
            return;
        }
    }
    Mtx44_TransformVec3(&effect->pos, root, effect->work.offset);
    if (ItemObject_GetGroundTypeAt(effect->pos, &effect->pos.y, 0)) {
        effect->rot.x = Item_ProbeForwardGroundPitch(effect->pos, 0.0f, 10.0f, 0.0f);
        effect->rot.z = Item_ProbeLateralGroundPitch(effect->pos, 0.0f, 10.0f, 0.0f);
        effect->pos.y += 5.0f;
    }
    effect->work.ramp.t += 0.1f;
    effect->scale = 45.0f * effect->work.ramp.t;
    Matrix4_Identity(matrix);
    Matrix4_PreMultiplyRotX(-1.570796f, matrix, matrix);
    Mtx44_Scale_Uniform(effect->scale, matrix, matrix);
    Matrix4_PreMultiplyRotZ(effect->rot.z, matrix, matrix);
    Matrix4_PreMultiplyRotX(effect->rot.x, matrix, matrix);
    Mtx44_Translate(matrix, matrix, effect->pos);
    Mtx_TransposeFromMtx44(effect->slot.mtx, matrix);
    if (FinalLapCoinJump_CheckActiveForObject(effect->work.driver)) {
        effect->slot.visible = 0;
    } else {
        effect->slot.visible = 1;
    }
    DrawEffect_TickTimers(effect->work.timers);
}

void Effect_FourSpark_Res65_68_Update(DrawEffect *effect) {
    int i;
    DrawEffectWork *group = &effect->work;
    Vec root;
    if (group->driver) {
        Mtx44_GetTranslation_RowMajor(&root, group->driver->GetKartRootMtx());
    }
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 4; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                switch (i) {
                case 0:
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x68, 0);
                    break;
                case 1:
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x65, 0);
                    break;
                case 2:
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x66, 0);
                    break;
                case 3:
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x67, 0);
                    break;
                }
            }
        }
        effect->scale *= 0.8f;
        if (group->driver) {
            Vec3_Subtract_DestFirst(&group->offset, &effect->pos, &root);
        }
        group->ramp.t = 0.0f;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    group->ramp.t += 1.0f;
    if (24.0f < group->ramp.t) {
        for (i = 0; i < 4; ++i) {
            DrawEffect_Free(group->children[i]);
            group->children[i] = 0;
        }
        DrawEffect_Free(effect);
        return;
    }
    if (group->driver) {
        Vec3_Add_DestFirst(&effect->pos, &root, &group->offset);
    }
    if (FinalLapCoinJump_CheckActiveForObject(group->driver)) {
        effect->slot.visible = 0;
    } else {
        effect->slot.visible = 1;
    }
    for (i = 0; i < 4; ++i) {
        if (group->children[i]) {
            switch ((unsigned char)group->children[i]->slot.resource) {
            case 0x68: {
                float t = group->ramp.t / 6.0f;
                if (0.0f <= t && t <= 1.0f) {
                    Vec3_Copy(&group->children[i]->pos, &effect->pos);
                    group->children[i]->rot.z = 3.141592f * t;
                    group->children[i]->scale = t * effect->scale;
                    VfxSlot_SetPositionFromVec(&group->children[i]->slot, group->children[i]->pos);
                    VfxSlot_SetRotationZ(group->children[i]->rot.z, &group->children[i]->slot);
                    VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                    group->children[i]->slot.visible = effect->slot.visible;
                } else {
                    group->children[i]->slot.visible = 0;
                }
                break;
            }
            case 0x65: {
                float t = (group->ramp.t - 6.0f) / 6.0f;
                if (0.0f <= t && t <= 1.0f) {
                    float threshold;
                    Vec3_Copy(&group->children[i]->pos, &effect->pos);
                    threshold = 0.3f;
                    group->children[i]->rot.z = 3.141592f * t;
                    group->children[i]->scale = effect->scale;
                    if (t < threshold) {
                        group->children[i]->scale *= t / threshold;
                    } else {
                        group->children[i]->scale *= 1.0f - (t - threshold) / 0.7f;
                    }
                    VfxSlot_SetPositionFromVec(&group->children[i]->slot, group->children[i]->pos);
                    VfxSlot_SetRotationZ(group->children[i]->rot.z, &group->children[i]->slot);
                    VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                    group->children[i]->slot.visible = effect->slot.visible;
                } else {
                    group->children[i]->slot.visible = 0;
                }
                break;
            }
            case 0x66: {
                float t = (group->ramp.t - 12.0f) / 6.0f;
                if (0.0f <= t && t <= 1.0f) {
                    Vec3_Copy(&group->children[i]->pos, &effect->pos);
                    group->children[i]->rot.z = 1.570796f * t;
                    group->children[i]->scale = 1.5f * effect->scale;
                    VfxSlot_SetPositionFromVec(&group->children[i]->slot, group->children[i]->pos);
                    VfxSlot_SetRotationZ(group->children[i]->rot.z, &group->children[i]->slot);
                    VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                    group->children[i]->slot.visible = effect->slot.visible;
                } else {
                    group->children[i]->slot.visible = 0;
                }
                break;
            }
            case 0x67: {
                float t = (group->ramp.t - 12.0f) / 12.0f;
                if (0.0f <= t && t <= 1.0f) {
                    Vec3_Copy(&group->children[i]->pos, &effect->pos);
                    group->children[i]->rot.z = 6.283184f * t;
                    group->children[i]->scale = (0.6f * (1.0f + 2.0f * t)) * effect->scale;
                    group->children[i]->slot.alpha = 1.0f - 0.5f * t;
                    VfxSlot_SetPositionFromVec(&group->children[i]->slot, group->children[i]->pos);
                    VfxSlot_SetRotationZ(group->children[i]->rot.z, &group->children[i]->slot);
                    VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                    group->children[i]->slot.visible = effect->slot.visible;
                } else {
                    group->children[i]->slot.visible = 0;
                }
                break;
            }
            }
        }
    }
}

void Effect_SparkSprayCompound_Init(DrawEffect *effect) {
    DrawEffectWork *group = &effect->work;
    int i;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 2; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                if (i == 0) {
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x26, 0);
                } else {
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x27, 0);
                }
                group->children[i]->slot.visible = 0;
            }
        }
        group->children[2] = DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Update);
        if (group->children[2]) {
            Vec3_Copy(&group->children[2]->pos, &effect->pos);
            group->children[2]->variant = 1;
        }
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (effect->finished) {
        DrawEffect_Free(group->children[0]);
        DrawEffect_Free(group->children[1]);
        DrawEffect_Free(group->children[2]);
        group->children[0] = 0;
        group->children[1] = 0;
        group->children[2] = 0;
        DrawEffect_Free(effect);
    }
}

void Effect_SparkSprayCompound_FollowItem(DrawEffect *effect, Vec position, float scale, float alpha) {
    if (effect) {
        DrawEffectWork *group = &effect->work;
        Vec3_Copy(&effect->pos, &position);
        effect->scale = 0.6f * scale;
        effect->slot.alpha = alpha;
        {
            int i;
            for (i = 0; i < 2; ++i) {
                if (group->children[i]) {
                    Vec3_Copy(&group->children[i]->pos, &effect->pos);
                    group->children[i]->scale = effect->scale;
                    group->children[i]->slot.alpha = effect->slot.alpha;
                    VfxSlot_SetPositionFromVec(&group->children[i]->slot, group->children[i]->pos);
                    VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                    group->children[i]->slot.visible = 1;
                }
            }
        }
        Effect_SparkSpray_PlaceChildren(group->children[2], position, scale, alpha);
    }
}

void Effect_BindRes25_Init(DrawEffect *effect) {
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResource(&effect->slot, 0x25);
        VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
        effect->work.turn.yaw = 0.0f;
        effect->slot.visible = 0;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (effect->finished) {
        DrawEffect_Free(effect);
    }
}

void Effect_BindRes25_FollowItem(DrawEffect *effect, Vec position, float scale, float alpha) {
    if (effect) {
        float matrix[4][4];
        Vec delta;
        Vec *camera;
        float yaw;
        Vec3_Copy(&effect->pos, &position);
        camera = &g_drawEffectCamera.eye;
        Vec3_Subtract_DestFirst(&delta, camera, &effect->pos);
        Vec3_Scale(0.5f * (1.0f / Vec3_Magnitude_Wrapper(&delta)), &delta, &delta);
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
        effect->scale = 0.5f * scale;
        effect->slot.alpha = alpha;
        effect->slot.visible = 1;
        effect->work.turn.yaw = BuildOrientationFromYaw(0.10471973f + effect->work.turn.yaw);
        yaw = BuildOrientationFromYaw(-0.5235987f + Vec3_HorizontalYawTo(&effect->pos, camera));
        Matrix4_Identity(matrix);
        Mtx44_Scale_Uniform(effect->scale, matrix, matrix);
        Matrix4_PreMultiplyRotY(effect->work.turn.yaw, matrix, matrix);
        Matrix4_PreMultiplyRotX(0.5235987f, matrix, matrix);
        Matrix4_PreMultiplyRotY(yaw, matrix, matrix);
        Mtx44_Translate(matrix, matrix, effect->pos);
        Mtx_TransposeFromMtx44(effect->slot.mtx, matrix);
    }
}

/* The Boss Galaga item's effect (Item_BossGaraga.cpp): keeps sound effect
 * 0xC2 playing at its position until it is finished. The item calls
 * Effect_BossGaraga_FollowItem each frame: model 0x5A held at a frame of
 * the phase while it is below 1, then model 0x5B playing, on the item's
 * matrix. */
void Effect_BossGaraga_Update(DrawEffect *effect) {
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.visible = 0;
        effect->work.timers[0] = 0;
        effect->work.flags[0] = -1;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (effect->finished) {
        if (effect->work.flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0xC2, effect->work.flags[0]);
            effect->work.flags[0] = -1;
        }
        DrawEffect_Free(effect);
        return;
    }
    if (effect->work.flags[0] < 0) {
        effect->work.flags[0] = SoundMgr_CountActiveSEInstances(0xC2);
        if (effect->work.flags[0] >= 0) {
            SoundMgr_PlaySE_Positional(0xC2, effect->pos, effect->work.flags[0]);
        }
    } else {
        SoundMgr_PlaySE_WithChannel(0xC2, effect->pos, effect->work.flags[0]);
    }
}

void Effect_BossGaraga_FollowItem(DrawEffect *effect, float matrix[4][4], float phase) {
    if (effect) {
        if (phase < 1.0f) {
            if ((unsigned char)effect->slot.resource != 0x5A) {
                VfxSlot_Release(&effect->slot);
                VfxSlot_BindResource(&effect->slot, 0x5A);
                VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
            }
            VfxSlot_SetAnimFrame(&effect->slot, 60.0f * phase);
            VfxSlot_SetAnimSpeed(&effect->slot, 0.0f);
        } else {
            if ((unsigned char)effect->slot.resource != 0x5B) {
                VfxSlot_Release(&effect->slot);
                VfxSlot_BindResource(&effect->slot, 0x5B);
                VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
                VfxSlot_SetAnimSpeed(&effect->slot, 1.0f);
            }
        }
        if (phase) {
            effect->slot.visible = 1;
        } else {
            effect->slot.visible = 0;
        }
        Mtx_TransposeFromMtx44(effect->slot.mtx, matrix);
        Mtx44_GetTranslation_ColMajor(&effect->pos, matrix);
        effect->scale = 1.0f;
    }
}

void Effect_TwoChild_Res3C_3D_Init(DrawEffect *effect) {
    DrawEffectWork *group = &effect->work;
    int i;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 2; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                if (i == 0) {
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x3C, 0);
                } else {
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x3D, 0);
                }
                group->children[i]->slot.visible = 0;
            }
        }
        group->twoChild.fade = 0.0f;
        group->twoChild.turn = 0.0f;
        group->flags[0] = 0;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (effect->finished) {
        DrawEffect_Free(group->children[0]);
        DrawEffect_Free(group->children[1]);
        group->children[0] = 0;
        group->children[1] = 0;
        DrawEffect_Free(effect);
    }
}

void Effect_TwoChild_Res3C_3D_FollowItem(DrawEffect *effect, Vec position, float scale, float alpha) {
    if (effect) {
        DrawEffectWork *group = &effect->work;
        if (group->flags[0]) {
            group->twoChild.fade += 0.05f;
            if (1.0f < group->twoChild.fade) {
                group->twoChild.fade = 1.0f;
            }
        } else {
            group->twoChild.fade -= 0.05f;
            if (group->twoChild.fade < 0.0f) {
                group->twoChild.fade = 0.0f;
            }
        }
        group->twoChild.turn += 0.0033333334f;
        if (1.0f < group->twoChild.turn) {
            group->twoChild.turn -= 1.0f;
        }
        {
            int i;
            for (i = 0; i < 2; ++i) {
                if (group->children[i]) {
                    Vec3_Copy(&group->children[i]->pos, &position);
                    if (i == 0) {
                        group->children[i]->rot.z = -18.849552f * group->twoChild.turn;
                    } else {
                        group->children[i]->rot.z = -31.41592f * group->twoChild.turn;
                    }
                    group->children[i]->scale = scale;
                    group->children[i]->slot.alpha = group->twoChild.fade * alpha;
                    group->children[i]->slot.visible = 1;
                    VfxSlot_SetPositionFromVec(&group->children[i]->slot, group->children[i]->pos);
                    VfxSlot_SetRotationZ(group->children[i]->rot.z, &group->children[i]->slot);
                    VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                }
            }
        }
    }
}

void Effect_BindRes31or34_Init(DrawEffect *effect) {
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (effect->variant == 0) {
            VfxSlot_BindResourceEx(&effect->slot, 0x31, 0);
        } else {
            VfxSlot_BindResourceEx(&effect->slot, 0x34, 0);
        }
        effect->slot.visible = 0;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (effect->finished) {
        DrawEffect_Free(effect);
    }
}

void Effect_BindRes31or34_FollowItem(DrawEffect *effect, Vec position, float scale, float alpha) {
    Vec offset;
    float reciprocal;
    if (!effect) {
        return;
    }
    if (effect->variant) {
        float uv = Vec3_DistanceSqrt(&effect->work.offset, &position) / 100.0f;
        if (0.033333335f < uv) {
            uv = 0.033333335f;
        }
        if (uv < 0.001f) {
            uv = 0.001f;
        }
        VfxSlot_SetUVScroll(&effect->slot, uv, 0.0f);
        Vec3_Copy(&effect->work.offset, &position);
    }
    effect->scale = scale;
    Vec3_Copy(&effect->pos, &position);
    Vec3_Subtract_DestFirst(&offset, &g_drawEffectCamera.eye, &effect->pos);
    reciprocal = 1.0f / Vec3_Magnitude_Wrapper(&offset);
    Vec3_Scale((2.0f * scale) * reciprocal, &offset, &offset);
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &offset);
    effect->slot.alpha = alpha;
    effect->slot.visible = 1;
    VfxSlot_SetPositionFromVec(&effect->slot, effect->pos);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
}

void Effect_TwoChild_Res35_36_Init(DrawEffect *effect) {
    int i;
    DrawEffectWork *group = &effect->work;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 2; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                if (i == 0) {
                    VfxSlot_BindResource(&group->children[i]->slot, 0x35);
                } else {
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x36, 0);
                }
                if (i == 0) {
                    VfxSlot_SetMatrixSourceEnabled(&group->children[i]->slot, 1);
                }
                group->children[i]->slot.visible = 0;
            }
        }
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (effect->finished) {
        for (i = 0; i < 2; ++i) {
            DrawEffect_FreeAndClear(&group->children[i]);
        }
        DrawEffect_Free(effect);
    }
}

void Effect_TwoChild_Res35_36_FollowItem(DrawEffect *effect, float matrix[4][4], float alpha) {
    if (effect) {
        Mtx44_GetTranslation_ColMajor(&effect->pos, matrix);
        if (effect->work.children[0]) {
            Mtx_TransposeFromMtx44(effect->work.children[0]->slot.mtx, matrix);
            Vec3_Copy(&effect->work.children[0]->pos, &effect->pos);
            effect->work.children[0]->slot.alpha = alpha;
            effect->work.children[0]->slot.visible = 1;
        }
        if (effect->work.children[1]) {
            Vec3_Copy(&effect->work.children[1]->pos, &effect->pos);
            effect->work.children[1]->scale = Mtx44_GetZAxisScale(matrix);
            effect->work.children[1]->slot.alpha = alpha;
            effect->work.children[1]->slot.visible = 1;
            VfxSlot_SetPositionFromVec(&effect->work.children[1]->slot, effect->work.children[1]->pos);
            VfxSlot_SetScaleUniform(effect->work.children[1]->scale, &effect->work.children[1]->slot);
        }
    }
}

void Effect_SpinBurst_Update(DrawEffect *effect) {
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        switch (effect->variant) {
        case 0x3D:
            VfxSlot_BindResourceEx(&effect->slot, g_spinBurstResIdsA[Rand_RangeIntMax(4)], 0);
            break;
        case 0x3F:
            VfxSlot_BindResourceEx(&effect->slot, g_spinBurstResIdsB[Rand_RangeIntMax(4)], 0);
            break;
        }
        effect->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        effect->work.roll.step = 0.017453289f * Rand_RangeFloat(-20.0f, 20.0f);
        effect->work.timers[0] = Rand_RangeInt(0, 15);
        if (effect->work.driver) {
            Vec root;
            Mtx44_GetTranslation_RowMajor(&root, effect->work.driver->GetKartRootMtx());
            Vec3_Subtract_DestFirst(&effect->work.offset, &effect->pos, &root);
        }
        effect->state = 1;
        effect->step = 0;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (!effect->work.timers[0]) {
        effect->slot.alpha -= 0.03f;
        if (effect->slot.alpha < 0.0f) {
            DrawEffect_Free(effect);
            return;
        }
    }
    effect->rot.z = BuildOrientationFromYaw(effect->rot.z + effect->work.roll.step);
    effect->vel.y -= 0.1f;
    if (!effect->work.driver) {
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    } else {
        Vec root;
        Vec3_Add_DestFirst(&effect->work.offset, &effect->work.offset, &effect->vel);
        Mtx44_GetTranslation_RowMajor(&root, effect->work.driver->GetKartRootMtx());
        Vec3_Add_DestFirst(&effect->pos, &root, &effect->work.offset);
    }
    DrawEffect_HideDuringCoinJump(effect, effect->work.driver);
    VfxSlot_SetPositionFromVec(&effect->slot, effect->pos);
    DrawEffect_UpdateSlotRotScale(effect);
    ItemObject_TickTimers(effect->work.timers);
}

void Effect_DustScatter_Update(DrawEffect *effect) {
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP: {
        Vec cameraPoint;
        float speed;
        int even;
        Vec3_Add_DestFirst(&cameraPoint, &g_drawEffectCamera.eye, &effect->vel);
        Mtx44_TransformVec3(&cameraPoint, g_drawEffectCamera.view, cameraPoint);
        if (0.0f < cameraPoint.x) {
            effect->work.flags[0] = 0;
        } else {
            effect->work.flags[0] = 1;
        }
        speed = Rand_RangeFloat(0.7f, 1.3f);
        Vec3_Set(&effect->vel, speed, 0.0f, 0.0f);
        Vec2_RotateZ(&effect->vel, &effect->vel, 0.017453289f * Rand_RangeFloat(30.0f, 60.0f));
        if (effect->work.flags[0]) {
            effect->vel.x *= -1.0f;
        }
        Vec3_Copy(&effect->work.offset, &effect->pos);
        Vec3_Set(&effect->work.origin, 0.0f, 0.0f, 0.0f);
        even = ((Rand_RangeIntMax(15) % 2) == 0) ? 1 : 0;
        if (even) {
            if (!effect->work.flags[0]) {
                VfxSlot_BindResourceEx(&effect->slot, 0x50, 0);
            } else {
                VfxSlot_BindResourceEx(&effect->slot, 0x51, 0);
            }
        } else {
            if (!effect->work.flags[0]) {
                VfxSlot_BindResourceEx(&effect->slot, 0x52, 0);
            } else {
                VfxSlot_BindResourceEx(&effect->slot, 0x53, 0);
            }
        }
        effect->work.scaled.base = 0.4f * Rand_RangeFloat(0.7f, 1.3f);
        effect->work.scaled.grow = 1.0f;
        effect->work.timers[0] = 30;
        if (effect->work.driver) {
            Mtx44_GetTranslation_RowMajor(&effect->work.kartPos, effect->work.driver->GetKartRootMtx());
        }
        ++effect->state;
        break;
    }
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (!effect->work.timers[0]) {
        effect->work.scaled.grow -= 0.05f;
        if (effect->work.scaled.grow < 0.0f) {
            DrawEffect_Free(effect);
            return;
        }
    }
    effect->vel.y += -0.05f;
    effect->vel.x *= 0.99f;
    effect->rot.z = atan2(effect->vel.x, effect->vel.y);
    if (effect->work.flags[0]) {
        effect->rot.z = BuildOrientationFromYaw(1.570796f + effect->rot.z);
    } else {
        effect->rot.z = BuildOrientationFromYaw(effect->rot.z - 1.570796f);
    }
    Vec3_Add_DestFirst(&effect->work.origin, &effect->work.origin, &effect->vel);
    if (effect->work.driver) {
        Vec kartPosition, delta;
        Mtx44_GetTranslation_RowMajor(&kartPosition, effect->work.driver->GetKartRootMtx());
        Vec3_Subtract_DestFirst(&delta, &kartPosition, &effect->work.kartPos);
        Vec3_Add_DestFirst(&effect->work.offset, &effect->work.offset, &delta);
        Vec3_Copy(&effect->work.kartPos, &kartPosition);
    }
    {
        Vec worldDelta;
        Mtx44_TransformVec3(&worldDelta, g_drawEffectCamera.world, effect->work.origin);
        Vec3_Subtract_DestFirst(&worldDelta, &worldDelta, &g_drawEffectCamera.eye);
        Vec3_Add_DestFirst(&effect->pos, &effect->work.offset, &worldDelta);
    }
    effect->scale = effect->work.scaled.base * effect->work.scaled.grow;
    VfxSlot_SetPositionFromVec(&effect->slot, effect->pos);
    DrawEffect_UpdateSlotRotScale(effect);
    DrawEffect_TickTimers(effect->work.timers);
    if (FinalLapCoinJump_CheckActiveForObject(effect->work.driver)) {
        effect->slot.visible = 0;
    } else {
        effect->slot.visible = 1;
    }
}
