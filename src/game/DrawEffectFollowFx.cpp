/* DrawEffect callbacks, 0x800CC1DC..0x800CE4C4, mostly effects that follow an
 * item or a kart: the magnet rings (ef_9syu_*), the klaxon wave, the pooka
 * balloon, the star rings, the refresh standby glow, the boss garaga beam, the
 * guru swirl, the shield spheres, the uso alarm lights, the shell shards and
 * the ink splats. */
#include "game/DrawEffectAccess.h"
#include "game/ItemTimer.h"
#include "game/DrawEffectFreeInline.h"
#include "game/DrawEffectSlotInline.h"
#include "game/MathLib.h"
#include "game/types/CameraView.h"
#include "game/types/VfxSlot.h"
#include "game/ItemObjectManager.h"

#include "game/DrawEffectPool.h"

#include "game/types/math_fns.h"

#include "game/Item.h"
#include "game/SoundMgr_SE.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectFollowFx.h"

/* The shell pieces' effect models; Effect_ShellShard_Update picks one of the
 * first four at random (.sdata 0x806CF310..0x806CF320). */
unsigned char g_greenShellShardResIds[6] = {
    FXMODEL_IT_A_00_GREEN_SHELL_PIECE1, FXMODEL_IT_A_00_GREEN_SHELL_PIECE2, FXMODEL_IT_A_00_GREEN_SHELL_PIECE3,
    FXMODEL_IT_A_00_GREEN_SHELL_PIECE4, FXMODEL_IT_A_00_GREEN_SHELL_PIECE5, 0
};
unsigned char g_goldShellShardResIds[6] = {
    FXMODEL_IT_A_05_GOLD_SHELL_PIECE1, FXMODEL_IT_A_05_GOLD_SHELL_PIECE2, FXMODEL_IT_A_05_GOLD_SHELL_PIECE3,
    FXMODEL_IT_A_05_GOLD_SHELL_PIECE4, FXMODEL_IT_A_05_GOLD_SHELL_PIECE5, 0
};

/* The magnet's rings (KartFx_Kyuusyuu_Update): two swirls (FXMODEL_9SYU_UZU)
 * and two rings (FXMODEL_9SYU_RING) that Effect_Kyuusyuu_FollowItem places each
 * frame; frees them when finished. */
void Effect_Kyuusyuu_Init(DrawEffect *self) {
    int i, j;
    DrawEffectWork *group = &self->work;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 2; ++i) {
            for (j = 0; j < 2; ++j) {
                int index = i * 2 + j;
                group->children[index] = DrawEffect_SpawnDirect(Effect_Noop_Update);
                if (group->children[index]) {
                    if (i == 0) {
                        group->children[index]->slot.BindResourceEx(FXMODEL_9SYU_UZU, 0);
                    } else {
                        group->children[index]->slot.BindResourceEx(FXMODEL_9SYU_RING, 0);
                    }
                    group->children[index]->slot.visible = 0;
                    switch (index) {
                    case 0:
                        group->kyuusyuu.childPhase[index] = 0.0f;
                        break;
                    case 1:
                        group->kyuusyuu.childPhase[index] = 45.0f;
                        break;
                    case 2:
                        group->kyuusyuu.childPhase[index] = 0.0f;
                        break;
                    case 3:
                        group->kyuusyuu.childPhase[index] = 30.0f;
                        break;
                    }
                }
            }
        }
        if (self->variant) {
            group->children[4] = DrawEffect_SpawnDirect(Effect_Noop_Update);
            if (group->children[4]) {
                group->children[4]->slot.BindResourceEx(FXMODEL_9SYU_WIND, 0);
                group->children[4]->slot.SetUVScroll(0.0f, -0.033333335f);
                group->children[4]->slot.visible = 0;
                group->kyuusyuu.spin = 0.0f;
            }
        }
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (self->finished) {
        for (i = 0; i < 2; ++i) {
            for (j = 0; j < 2; ++j) {
                int index = i * 2 + j;
                group->children[index]->Free();
                group->children[index] = 0;
            }
        }
        if (self->variant) {
            group->children[4]->Free();
            group->children[4] = 0;
        }
        self->Free();
    }
}

/* Places, scales and fades the kyuusyuu rings Effect_Kyuusyuu_Init spawned
 * (resources 0x2A, 0x2B and, for the kart variant, 0x2C: ef_9syu_*.dat). */

void Effect_Kyuusyuu_FollowItem(DrawEffect *effect, Vec position, float scale, float alpha) {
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
                        group->kyuusyuu.childPhase[index] += 0.5f;
                        if (90.0f < group->kyuusyuu.childPhase[index]) {
                            group->kyuusyuu.childPhase[index] -= 90.0f;
                        }
                        child->rot.z = Angle_Wrap(0.017453289f *
                                                               (-6.0f * group->kyuusyuu.childPhase[index]));
                        child->scale *= -0.006666667f * group->kyuusyuu.childPhase[index] + 1.0f;
                        if (0.0f <= group->kyuusyuu.childPhase[index] &&
                            group->kyuusyuu.childPhase[index] <= 15.0f) {
                            child->slot.alpha *= 0.06666667f * group->kyuusyuu.childPhase[index];
                        } else if (15.0f <= group->kyuusyuu.childPhase[index] &&
                                   group->kyuusyuu.childPhase[index] <= 70.0f) {
                        } else if (70.0f <= group->kyuusyuu.childPhase[index] &&
                                   group->kyuusyuu.childPhase[index] <= 90.0f) {
                            child->slot.alpha *= -0.05f * (group->kyuusyuu.childPhase[index] - 70.0f) + 1.0f;
                        }
                    } else {
                        Vec delta;
                        float inv;
                        group->kyuusyuu.childPhase[index] += 0.5f;
                        if (60.0f < group->kyuusyuu.childPhase[index]) {
                            group->kyuusyuu.childPhase[index] -= 60.0f;
                        }
                        Vec3_Subtract_DestFirst(&delta, &g_drawEffectCamera.eye, &child->pos);
                        inv = 1.0f / Vec3_Magnitude(&delta);
                        Vec3_Scale(scale * (5.0f * inv), &delta, &delta);
                        Vec3_Add_DestFirst(&child->pos, &child->pos, &delta);
                        if (0.0f <= group->kyuusyuu.childPhase[index] &&
                            group->kyuusyuu.childPhase[index] <= 30.0f) {
                            child->scale *= -0.003333334f * group->kyuusyuu.childPhase[index] + 1.0f;
                        } else {
                            child->scale *=
                                -0.026666665f * (group->kyuusyuu.childPhase[index] - 30.0f) + 0.9f;
                        }
                        if (0.0f <= group->kyuusyuu.childPhase[index] &&
                            group->kyuusyuu.childPhase[index] <= 15.0f) {
                            child->slot.alpha *= 0.06666667f * group->kyuusyuu.childPhase[index];
                        }
                    }
                    child->slot.SetPositionFromVec(child->pos);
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
                group->kyuusyuu.spin += 1.0f;
                if (360.0f < group->kyuusyuu.spin) {
                    group->kyuusyuu.spin -= 360.0f;
                }
                Vec3_Subtract_DestFirst(&delta, &g_drawEffectCamera.eye, &child->pos);
                inv = 1.0f / Vec3_Magnitude(&delta);
                Vec3_Scale(scale * (6.0f * inv), &delta, &delta);
                Vec3_Add_DestFirst(&child->pos, &child->pos, &delta);
                child->rot.z = Angle_Wrap(0.017453289f * (-group->kyuusyuu.spin));
                child->slot.SetPositionFromVec(child->pos);
                DrawEffect_UpdateSlotRotScale(child);
                child->slot.visible = 1;
            }
        }
    }
}

/* The klaxon's wave (FXMODEL_KLAXON_WAVE) around the item
 * (ItemObject_Klaxon.cpp). */
void Effect_KlaxonWave_Update(DrawEffect *self) {
    float root[4][4];
    float inverse[4][4];
    float matrix[4][4];
    Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        self->slot.BindResource(FXMODEL_KLAXON_WAVE);
        self->slot.SetMatrixSourceEnabled(1);
        Mtx44_Inverse_GaussJordan(inverse, root);
        Mtx44_TransformVec3(&self->work.offset, inverse, self->pos);
        self->slot.alpha = 1.0f;
        self->work.ramp.t = 0.0f;
        self->work.timers[0] = 10;
        ++self->state;
        break;
    }
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (self->work.timers[0] == 0) {
        self->slot.alpha -= 0.4f;
        if (self->slot.alpha < 0.0f) {
            self->Free();
            return;
        }
    }
    Mtx44_TransformVec3(&self->pos, root, self->work.offset);
    if (ItemObject_GetGroundTypeAt(self->pos, &self->pos.y, 0)) {
        self->rot.x = Item_ProbeForwardGroundPitch(self->pos, 0.0f, 10.0f, 0.0f);
        self->rot.z = Item_ProbeLateralGroundPitch(self->pos, 0.0f, 10.0f, 0.0f);
        self->pos.y += 5.0f;
    }
    self->work.ramp.t += 0.1f;
    self->scale = 45.0f * self->work.ramp.t;
    Matrix4_Identity(matrix);
    Matrix4_PreMultiplyRotX(-1.570796f, matrix, matrix);
    Mtx44_Scale_Uniform(self->scale, matrix, matrix);
    Matrix4_PreMultiplyRotZ(self->rot.z, matrix, matrix);
    Matrix4_PreMultiplyRotX(self->rot.x, matrix, matrix);
    Mtx44_Translate(matrix, matrix, self->pos);
    Mtx_TransposeFromMtx44(self->slot.mtx, matrix);
    DrawEffect_HideInFirstPerson(self, self->work.driver);
    DrawEffect_TickTimers(self->work.timers);
}

/* The Pooka's balloon on a kart (Item_Pooka.cpp): the balloon, the small
 * and large bursts and the explosion (FXMODEL_IT_S_01_POOKA_*). */
void Effect_PookaBalloon_Update(DrawEffect *self) {
    int i;
    DrawEffectWork *group = &self->work;
    Vec root;
    if (group->driver) {
        Mtx44_GetTranslation_RowMajor(&root, group->driver->GetKartRootMtx());
    }
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 4; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(Effect_Noop_Update);
            if (group->children[i]) {
                switch (i) {
                case 0:
                    group->children[i]->slot.BindResourceEx(FXMODEL_IT_S_01_POOKA_BALLOON, 0);
                    break;
                case 1:
                    group->children[i]->slot.BindResourceEx(FXMODEL_IT_S_01_POOKA_BURST_SMALL, 0);
                    break;
                case 2:
                    group->children[i]->slot.BindResourceEx(FXMODEL_IT_S_01_POOKA_BURST_LARGE, 0);
                    break;
                case 3:
                    group->children[i]->slot.BindResourceEx(FXMODEL_IT_S_01_POOKA_EXPLOSION, 0);
                    break;
                }
            }
        }
        self->scale *= 0.8f;
        if (group->driver) {
            Vec3_Subtract_DestFirst(&group->offset, &self->pos, &root);
        }
        group->ramp.t = 0.0f;
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    group->ramp.t += 1.0f;
    if (24.0f < group->ramp.t) {
        for (i = 0; i < 4; ++i) {
            group->children[i]->Free();
            group->children[i] = 0;
        }
        self->Free();
        return;
    }
    if (group->driver) {
        Vec3_Add_DestFirst(&self->pos, &root, &group->offset);
    }
    DrawEffect_HideInFirstPerson(self, group->driver);
    for (i = 0; i < 4; ++i) {
        if (group->children[i]) {
            switch ((unsigned char)group->children[i]->slot.resource) {
            case 0x68: {
                float t = group->ramp.t / 6.0f;
                if (0.0f <= t && t <= 1.0f) {
                    Vec3_Copy(&group->children[i]->pos, &self->pos);
                    group->children[i]->rot.z = 3.141592f * t;
                    group->children[i]->scale = t * self->scale;
                    group->children[i]->slot.SetPositionFromVec(group->children[i]->pos);
                    group->children[i]->slot.SetRotationZ(group->children[i]->rot.z);
                    group->children[i]->slot.SetScaleUniform(group->children[i]->scale);
                    group->children[i]->slot.visible = self->slot.visible;
                } else {
                    group->children[i]->slot.visible = 0;
                }
                break;
            }
            case 0x65: {
                float t = (group->ramp.t - 6.0f) / 6.0f;
                if (0.0f <= t && t <= 1.0f) {
                    Vec3_Copy(&group->children[i]->pos, &self->pos);
                    group->children[i]->rot.z = 3.141592f * t;
                    group->children[i]->scale = self->scale;
                    if (t < 0.3f) {
                        group->children[i]->scale *= t / 0.3f;
                    } else {
                        group->children[i]->scale *= 1.0f - (t - 0.3f) / 0.7f;
                    }
                    group->children[i]->slot.SetPositionFromVec(group->children[i]->pos);
                    group->children[i]->slot.SetRotationZ(group->children[i]->rot.z);
                    group->children[i]->slot.SetScaleUniform(group->children[i]->scale);
                    group->children[i]->slot.visible = self->slot.visible;
                } else {
                    group->children[i]->slot.visible = 0;
                }
                break;
            }
            case 0x66: {
                float t = (group->ramp.t - 12.0f) / 6.0f;
                if (0.0f <= t && t <= 1.0f) {
                    Vec3_Copy(&group->children[i]->pos, &self->pos);
                    group->children[i]->rot.z = 1.570796f * t;
                    group->children[i]->scale = 1.5f * self->scale;
                    group->children[i]->slot.SetPositionFromVec(group->children[i]->pos);
                    group->children[i]->slot.SetRotationZ(group->children[i]->rot.z);
                    group->children[i]->slot.SetScaleUniform(group->children[i]->scale);
                    group->children[i]->slot.visible = self->slot.visible;
                } else {
                    group->children[i]->slot.visible = 0;
                }
                break;
            }
            case 0x67: {
                float t = (group->ramp.t - 12.0f) / 12.0f;
                if (0.0f <= t && t <= 1.0f) {
                    Vec3_Copy(&group->children[i]->pos, &self->pos);
                    group->children[i]->rot.z = 6.283184f * t;
                    group->children[i]->scale = (0.6f * (1.0f + 2.0f * t)) * self->scale;
                    group->children[i]->slot.alpha = 1.0f - 0.5f * t;
                    group->children[i]->slot.SetPositionFromVec(group->children[i]->pos);
                    group->children[i]->slot.SetRotationZ(group->children[i]->rot.z);
                    group->children[i]->slot.SetScaleUniform(group->children[i]->scale);
                    group->children[i]->slot.visible = self->slot.visible;
                } else {
                    group->children[i]->slot.visible = 0;
                }
                break;
            }
            }
        }
    }
}

/* The star item's rings (FXMODEL_MUTEKI_RING1/2) and spark spray, placed
 * by Effect_MutekiRings_FollowItem (ItemObject_Tick.cpp). */
void Effect_MutekiRings_Init(DrawEffect *self) {
    DrawEffectWork *group = &self->work;
    int i;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 2; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(Effect_Noop_Update);
            if (group->children[i]) {
                if (i == 0) {
                    group->children[i]->slot.BindResourceEx(FXMODEL_MUTEKI_RING1, 0);
                } else {
                    group->children[i]->slot.BindResourceEx(FXMODEL_MUTEKI_RING2, 0);
                }
                group->children[i]->slot.visible = 0;
            }
        }
        group->children[2] = DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Update);
        if (group->children[2]) {
            Vec3_Copy(&group->children[2]->pos, &self->pos);
            group->children[2]->variant = 1;
        }
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (self->finished) {
        group->children[0]->Free();
        group->children[1]->Free();
        group->children[2]->Free();
        group->children[0] = 0;
        group->children[1] = 0;
        group->children[2] = 0;
        self->Free();
    }
}

/* Puts the star rings at position with scale and alpha. */
void Effect_MutekiRings_FollowItem(DrawEffect *effect, Vec position, float scale, float alpha) {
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
                    group->children[i]->slot.SetPositionFromVec(group->children[i]->pos);
                    group->children[i]->slot.SetScaleUniform(group->children[i]->scale);
                    group->children[i]->slot.visible = 1;
                }
            }
        }
        Effect_SparkSpray_PlaceChildren(group->children[2], position, scale, alpha);
    }
}

/* The glow (FXMODEL_REFRESH_STANDBY) of an item waiting to be used
 * (ItemObject_Tick.cpp). */
void Effect_RefreshStandby_Init(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_REFRESH_STANDBY);
        self->slot.SetMatrixSourceEnabled(1);
        self->work.turn.yaw = 0.0f;
        self->slot.visible = 0;
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (self->finished) {
        self->Free();
    }
}

/* Puts the standby glow at position, pulled toward the camera and
 * spinning. */
void Effect_RefreshStandby_FollowItem(DrawEffect *effect, Vec position, float scale, float alpha) {
    if (effect) {
        float matrix[4][4];
        Vec delta;
        Vec *camera;
        float yaw;
        Vec3_Copy(&effect->pos, &position);
        camera = &g_drawEffectCamera.eye;
        Vec3_Subtract_DestFirst(&delta, camera, &effect->pos);
        Vec3_Scale(0.5f * (1.0f / Vec3_Magnitude(&delta)), &delta, &delta);
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
        effect->scale = 0.5f * scale;
        effect->slot.alpha = alpha;
        effect->slot.visible = 1;
        effect->work.turn.yaw = Angle_Wrap(0.10471973f + effect->work.turn.yaw);
        yaw = Angle_Wrap(-0.5235987f + Vec3_HorizontalYawTo(&effect->pos, camera));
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
 * Effect_BossGaraga_FollowItem each frame: FXMODEL_TRACTORBEAM_UPDOWN held
 * at a frame of the phase while it is below 1, then FXMODEL_TRACTORBEAM_LOOP
 * playing, on the item's matrix. */
void Effect_BossGaraga_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.visible = 0;
        self->work.timers[0] = 0;
        self->work.flags[0] = -1;
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (self->finished) {
        if (self->work.flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0xC2, self->work.flags[0]);
            self->work.flags[0] = -1;
        }
        self->Free();
        return;
    }
    if (self->work.flags[0] < 0) {
        self->work.flags[0] = SoundMgr_FindFreeSEChannel(0xC2);
        if (self->work.flags[0] >= 0) {
            SoundMgr_PlaySE_Positional(0xC2, self->pos, self->work.flags[0]);
        }
    } else {
        SoundMgr_PlaySE_WithChannel(0xC2, self->pos, self->work.flags[0]);
    }
}

/* Puts the tractor beam on matrix (see Effect_BossGaraga_Update). */
void Effect_BossGaraga_FollowItem(DrawEffect *effect, float matrix[4][4], float phase) {
    if (effect) {
        if (phase < 1.0f) {
            if ((unsigned char)effect->slot.resource != 0x5A) {
                effect->slot.Release();
                effect->slot.BindResource(FXMODEL_TRACTORBEAM_UPDOWN);
                effect->slot.SetMatrixSourceEnabled(1);
            }
            effect->slot.SetAnimFrame(60.0f * phase);
            effect->slot.SetAnimSpeed(0.0f);
        } else {
            if ((unsigned char)effect->slot.resource != 0x5B) {
                effect->slot.Release();
                effect->slot.BindResource(FXMODEL_TRACTORBEAM_LOOP);
                effect->slot.SetMatrixSourceEnabled(1);
                effect->slot.SetAnimSpeed(1.0f);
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

/* The memai kin's swirl (FXMODEL_GURU2 and FXMODEL_K_GURU2), placed by
 * Effect_GuruSwirl_FollowItem. */
void Effect_GuruSwirl_Init(DrawEffect *self) {
    DrawEffectWork *group = &self->work;
    int i;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 2; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(Effect_Noop_Update);
            if (group->children[i]) {
                if (i == 0) {
                    group->children[i]->slot.BindResourceEx(FXMODEL_GURU2, 0);
                } else {
                    group->children[i]->slot.BindResourceEx(FXMODEL_K_GURU2, 0);
                }
                group->children[i]->slot.visible = 0;
            }
        }
        group->guruSwirl.fade = 0.0f;
        group->guruSwirl.turn = 0.0f;
        group->flags[0] = 0;
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (self->finished) {
        group->children[0]->Free();
        group->children[1]->Free();
        group->children[0] = 0;
        group->children[1] = 0;
        self->Free();
    }
}

/* Puts the two swirls at position, turning. */
void Effect_GuruSwirl_FollowItem(DrawEffect *effect, Vec position, float scale, float alpha) {
    if (effect) {
        DrawEffectWork *group = &effect->work;
        if (group->flags[0]) {
            group->guruSwirl.fade += 0.05f;
            if (1.0f < group->guruSwirl.fade) {
                group->guruSwirl.fade = 1.0f;
            }
        } else {
            group->guruSwirl.fade -= 0.05f;
            if (group->guruSwirl.fade < 0.0f) {
                group->guruSwirl.fade = 0.0f;
            }
        }
        group->guruSwirl.turn += 0.0033333334f;
        if (1.0f < group->guruSwirl.turn) {
            group->guruSwirl.turn -= 1.0f;
        }
        {
            int i;
            for (i = 0; i < 2; ++i) {
                if (group->children[i]) {
                    Vec3_Copy(&group->children[i]->pos, &position);
                    if (i == 0) {
                        group->children[i]->rot.z = -18.849552f * group->guruSwirl.turn;
                    } else {
                        group->children[i]->rot.z = -31.41592f * group->guruSwirl.turn;
                    }
                    group->children[i]->scale = scale;
                    group->children[i]->slot.alpha = group->guruSwirl.fade * alpha;
                    group->children[i]->slot.visible = 1;
                    group->children[i]->slot.SetPositionFromVec(group->children[i]->pos);
                    group->children[i]->slot.SetRotationZ(group->children[i]->rot.z);
                    group->children[i]->slot.SetScaleUniform(group->children[i]->scale);
                }
            }
        }
    }
}

/* The shield's sphere (variant 0, FXMODEL_IT_G_00_SHILD_SPHERE) or the
 * reflect shield's (variant 1). */
void Effect_ShieldSphere_Init(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (self->variant == 0) {
            self->slot.BindResourceEx(FXMODEL_IT_G_00_SHILD_SPHERE, 0);
        } else {
            self->slot.BindResourceEx(FXMODEL_IT_G_01_REFLECT_SHIELD_SPHERE, 0);
        }
        self->slot.visible = 0;
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (self->finished) {
        self->Free();
    }
}

/* Puts the shield sphere at position with scale and alpha. */
void Effect_ShieldSphere_FollowItem(DrawEffect *effect, Vec position, float scale, float alpha) {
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
        effect->slot.SetUVScroll(uv, 0.0f);
        Vec3_Copy(&effect->work.offset, &position);
    }
    effect->scale = scale;
    Vec3_Copy(&effect->pos, &position);
    Vec3_Subtract_DestFirst(&offset, &g_drawEffectCamera.eye, &effect->pos);
    reciprocal = 1.0f / Vec3_Magnitude(&offset);
    Vec3_Scale((2.0f * scale) * reciprocal, &offset, &offset);
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &offset);
    effect->slot.alpha = alpha;
    effect->slot.visible = 1;
    effect->slot.SetPositionFromVec(effect->pos);
    effect->slot.SetScaleUniform(effect->scale);
}

/* The uso alarm's two lights (FXMODEL_IT_E_04_USO_ALARM_LIGHT1/2), placed
 * by Effect_UsoAlarmLights_FollowItem while it rings. */
void Effect_UsoAlarmLights_Init(DrawEffect *self) {
    int i;
    DrawEffectWork *group = &self->work;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 2; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(Effect_Noop_Update);
            if (group->children[i]) {
                if (i == 0) {
                    group->children[i]->slot.BindResource(FXMODEL_IT_E_04_USO_ALARM_LIGHT1);
                } else {
                    group->children[i]->slot.BindResourceEx(FXMODEL_IT_E_04_USO_ALARM_LIGHT2, 0);
                }
                if (i == 0) {
                    group->children[i]->slot.SetMatrixSourceEnabled(1);
                }
                group->children[i]->slot.visible = 0;
            }
        }
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (self->finished) {
        for (i = 0; i < 2; ++i) {
            DrawEffect_FreeAndClear(&group->children[i]);
        }
        self->Free();
    }
}

/* Puts the alarm lights on matrix. */
void Effect_UsoAlarmLights_FollowItem(DrawEffect *effect, float matrix[4][4], float alpha) {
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
            effect->work.children[1]->slot.SetPositionFromVec(effect->work.children[1]->pos);
            effect->work.children[1]->slot.SetScaleUniform(effect->work.children[1]->scale);
        }
    }
}

/* One of the 15 pieces a green or gold shell breaks into (variant = the
 * shell's item id): falls, spins and fades; with work.driver set it moves
 * relative to that kart. */
void Effect_ShellShard_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        switch (self->variant) {
        case ITEM_MIDORI_KOURA:
            self->slot.BindResourceEx(g_greenShellShardResIds[Rand_RangeIntMax(4)], 0);
            break;
        case ITEM_GOLD_KOURA:
            self->slot.BindResourceEx(g_goldShellShardResIds[Rand_RangeIntMax(4)], 0);
            break;
        }
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->work.roll.step = 0.017453289f * Rand_RangeFloat(-20.0f, 20.0f);
        self->work.timers[0] = Rand_RangeInt(0, 15);
        if (self->work.driver) {
            Vec root;
            Mtx44_GetTranslation_RowMajor(&root, self->work.driver->GetKartRootMtx());
            Vec3_Subtract_DestFirst(&self->work.offset, &self->pos, &root);
        }
        self->state = DRAWEFFECT_STATE_RUN;
        self->step = 0;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (!self->work.timers[0]) {
        self->slot.alpha -= 0.03f;
        if (self->slot.alpha < 0.0f) {
            self->Free();
            return;
        }
    }
    self->rot.z = Angle_Wrap(self->rot.z + self->work.roll.step);
    self->vel.y -= 0.1f;
    if (!self->work.driver) {
        Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    } else {
        Vec root;
        Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &self->vel);
        Mtx44_GetTranslation_RowMajor(&root, self->work.driver->GetKartRootMtx());
        Vec3_Add_DestFirst(&self->pos, &root, &self->work.offset);
    }
    DrawEffect_HideInFirstPerson(self, self->work.driver);
    self->slot.SetPositionFromVec(self->pos);
    DrawEffect_UpdateSlotRotScale(self);
    ItemObject_TickTimers(self->work.timers);
}

/* One ink blot of the pump shot (Item_PumpShot.cpp, FXMODEL_INK_*): flung
 * out to the left or right as seen from the camera, then falling. */
void Effect_InkSplat_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        Vec cameraPoint;
        float speed;
        int even;
        Vec3_Add_DestFirst(&cameraPoint, &g_drawEffectCamera.eye, &self->vel);
        Mtx44_TransformVec3(&cameraPoint, g_drawEffectCamera.view, cameraPoint);
        if (0.0f < cameraPoint.x) {
            self->work.flags[0] = 0;
        } else {
            self->work.flags[0] = 1;
        }
        speed = Rand_RangeFloat(0.7f, 1.3f);
        Vec3_Set(&self->vel, speed, 0.0f, 0.0f);
        Vec2_RotateZ(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(30.0f, 60.0f));
        if (self->work.flags[0]) {
            self->vel.x *= -1.0f;
        }
        Vec3_Copy(&self->work.offset, &self->pos);
        Vec3_Set(&self->work.origin, 0.0f, 0.0f, 0.0f);
        even = ((Rand_RangeIntMax(15) % 2) == 0) ? 1 : 0;
        if (even) {
            if (!self->work.flags[0]) {
                self->slot.BindResourceEx(FXMODEL_INK_PL, 0);
            } else {
                self->slot.BindResourceEx(FXMODEL_INK_PR, 0);
            }
        } else {
            if (!self->work.flags[0]) {
                self->slot.BindResourceEx(FXMODEL_INK_YL, 0);
            } else {
                self->slot.BindResourceEx(FXMODEL_INK_YR, 0);
            }
        }
        self->work.scaled.base = 0.4f * Rand_RangeFloat(0.7f, 1.3f);
        self->work.scaled.grow = 1.0f;
        self->work.timers[0] = 30;
        if (self->work.driver) {
            Mtx44_GetTranslation_RowMajor(&self->work.kartPos, self->work.driver->GetKartRootMtx());
        }
        ++self->state;
        break;
    }
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (!self->work.timers[0]) {
        self->work.scaled.grow -= 0.05f;
        if (self->work.scaled.grow < 0.0f) {
            self->Free();
            return;
        }
    }
    self->vel.y += -0.05f;
    self->vel.x *= 0.99f;
    self->rot.z = atan2f(self->vel.x, self->vel.y);
    if (self->work.flags[0]) {
        self->rot.z = Angle_Wrap(1.570796f + self->rot.z);
    } else {
        self->rot.z = Angle_Wrap(self->rot.z - 1.570796f);
    }
    Vec3_Add_DestFirst(&self->work.origin, &self->work.origin, &self->vel);
    if (self->work.driver) {
        Vec kartPosition, delta;
        Mtx44_GetTranslation_RowMajor(&kartPosition, self->work.driver->GetKartRootMtx());
        Vec3_Subtract_DestFirst(&delta, &kartPosition, &self->work.kartPos);
        Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &delta);
        Vec3_Copy(&self->work.kartPos, &kartPosition);
    }
    {
        Vec worldDelta;
        Mtx44_TransformVec3(&worldDelta, g_drawEffectCamera.world, self->work.origin);
        Vec3_Subtract_DestFirst(&worldDelta, &worldDelta, &g_drawEffectCamera.eye);
        Vec3_Add_DestFirst(&self->pos, &self->work.offset, &worldDelta);
    }
    self->scale = self->work.scaled.base * self->work.scaled.grow;
    self->slot.SetPositionFromVec(self->pos);
    DrawEffect_UpdateSlotRotScale(self);
    DrawEffect_TickTimers(self->work.timers);
    DrawEffect_HideInFirstPerson(self, self->work.driver);
}
