#include "game/DrawEffectAccess.h"
#include "game/types/CameraView.h"

extern CameraView lbl_805DF3D0;

extern void Mtx44_Inverse_GaussJordan(float dst[4][4], float src[4][4]);

extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);

extern float Vec3_DistanceSqrt(const Vec *a, const Vec *b);

extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);

extern void Matrix4_Identity(float m[4][4]);

extern double atan2(double, double);

extern float BuildOrientationFromYaw(float yaw);

extern void Matrix4_PreMultiplyRotY(float angle, float dst[4][4], float src[4][4]);

extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);

extern void DrawEffect_NoopUpdate(DrawEffect *self);

extern void VfxSlot_SetAnimSpeed(void *slot, float speed);

extern void VfxSlot_SetScaleUniform(float scale, void *slot);

extern float BuildOrientationFromYaw(float angle);

extern int Rand_RangeIntMax(int max);

extern void VfxSlot_SetUVScroll(void *slot, float u, float v);

extern int Rand_RangeInt(int lo, int hi);

#ifdef __MWERKS__
extern float Item_ProbeForwardGroundPitch(Vec pos, float a, float b, float c);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeForwardGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeForwardGroundPitch_ByValue(Vec pos, float a, float b, float c) { return Item_ProbeForwardGroundPitch(&pos, a, b, c); }
#define Item_ProbeForwardGroundPitch Item_ProbeForwardGroundPitch_ByValue
#endif

#ifdef __MWERKS__
extern float Item_ProbeLateralGroundPitch(Vec pos, float a, float b, float c);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeLateralGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec pos, float a, float b, float c) { return Item_ProbeLateralGroundPitch(&pos, a, b, c); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif

#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec pos, float *outGroundY, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif

extern void Matrix4_PreMultiplyRotX(float a, float dst[4][4], float src[4][4]);

extern void Matrix4_PreMultiplyRotZ(float a, float dst[4][4], float src[4][4]);

extern float Rand_RangeFloat(float lo, float hi);

extern const float lbl_806D5770,lbl_806D5774,lbl_806D5778,lbl_806D577C,lbl_806D5780,lbl_806D5784,lbl_806D5788,lbl_806D578C,lbl_806D5790,lbl_806D5794,lbl_806D5798,lbl_806D579C,lbl_806D57A0;

int Rand_RangeIntMax(int max);

double atan2(double, double);

static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }

static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }

void Effect_DustScatter_Update(DrawEffect *effect) {
    switch(effect->state) {
    case 0: {
        Vec cameraPoint;
        float speed;
        int even;
        Vec3_Add_DestFirst(&cameraPoint,&lbl_805DF3D0.eye,&effect->vel);
        Mtx44_TransformVec3_ByValue(&cameraPoint,lbl_805DF3D0.view,cameraPoint);
        if(lbl_806D5770 < cameraPoint.x) effect->flags[0]=0; else effect->flags[0]=1;
        speed=Rand_RangeFloat(lbl_806D5774,lbl_806D5778);
        GetSpawnPosition(&effect->vel,speed,lbl_806D5770,lbl_806D5770);
        Vec2_RotateZ(&effect->vel,&effect->vel,lbl_806D577C*Rand_RangeFloat(lbl_806D5780,lbl_806D5784));
        if(effect->flags[0]) effect->vel.x *= lbl_806D5788;
        Vec3_Copy(&effect->offset,&effect->pos);
        GetSpawnPosition(&effect->origin,lbl_806D5770,lbl_806D5770,lbl_806D5770);
        even = ((Rand_RangeIntMax(15)%2) == 0) ? 1 : 0;
        if(even) {
            if(!effect->flags[0]) VfxSlot_BindResourceEx(&effect->slot,0x50,0);
            else VfxSlot_BindResourceEx(&effect->slot,0x51,0);
        } else {
            if(!effect->flags[0]) VfxSlot_BindResourceEx(&effect->slot,0x52,0);
            else VfxSlot_BindResourceEx(&effect->slot,0x53,0);
        }
        effect->param[0]=lbl_806D578C*Rand_RangeFloat(lbl_806D5774,lbl_806D5778);
        effect->param[1]=lbl_806D5790;
        effect->timers[0]=30;
        if(effect->driver) Mtx44_GetTranslation_RowMajor(&effect->kartPos,KartDriver_GetKartRootMtx(effect->driver));
        ++effect->state;
        break;
    }
    case 1: break;
    }
    if(!effect->timers[0]) {
        effect->param[1] -= lbl_806D5794;
        if(effect->param[1] < lbl_806D5770) { DrawEffect_Free(effect); return; }
    }
    effect->vel.y += lbl_806D5798;
    effect->vel.x *= lbl_806D579C;
    effect->rot.z=atan2(effect->vel.x,effect->vel.y);
    if(effect->flags[0]) effect->rot.z=BuildOrientationFromYaw(lbl_806D57A0+effect->rot.z);
    else effect->rot.z=BuildOrientationFromYaw(effect->rot.z-lbl_806D57A0);
    Vec3_Add_DestFirst(&effect->origin,&effect->origin,&effect->vel);
    if(effect->driver) {
        Vec kartPosition, delta;
        Mtx44_GetTranslation_RowMajor(&kartPosition,KartDriver_GetKartRootMtx(effect->driver));
        Vec3_Subtract_DestFirst(&delta,&kartPosition,&effect->kartPos);
        Vec3_Add_DestFirst(&effect->offset,&effect->offset,&delta);
        Vec3_Copy(&effect->kartPos,&kartPosition);
    }
    {
        Vec worldDelta;
        Mtx44_TransformVec3_ByValue(&worldDelta,lbl_805DF3D0.world,effect->origin);
        Vec3_Subtract_DestFirst(&worldDelta,&worldDelta,&lbl_805DF3D0.eye);
        Vec3_Add_DestFirst(&effect->pos,&effect->offset,&worldDelta);
    }
    effect->scale=effect->param[0]*effect->param[1];
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot,effect->pos);
    VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    if(effect->timers[0]) --effect->timers[0];
    if(effect->timers[1]) --effect->timers[1];
    if(effect->timers[2]) --effect->timers[2];
    if(effect->timers[3]) --effect->timers[3];
    if(FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible=0;
    else effect->slot.visible=1;
}

extern const float lbl_806D57A4, lbl_806D57A8, lbl_806D577C, lbl_806D57AC, lbl_806D57B0;

extern const float lbl_806D57B4, lbl_806D5770, lbl_806D57B8;

extern unsigned char lbl_806CF310[6], lbl_806CF318[6];

int Rand_RangeInt(int lo, int hi);

void Effect_SpinBurst_Update(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        switch (effect->variant) {
        case 0x3D: VfxSlot_BindResourceEx(&effect->slot, lbl_806CF310[Rand_RangeIntMax(4)], 0); break;
        case 0x3F: VfxSlot_BindResourceEx(&effect->slot, lbl_806CF318[Rand_RangeIntMax(4)], 0); break;
        }
        effect->rot.z = lbl_806D577C * Rand_RangeFloat(lbl_806D57A4, lbl_806D57A8);
        effect->param[0] = lbl_806D577C * Rand_RangeFloat(lbl_806D57AC, lbl_806D57B0);
        effect->timers[0] = Rand_RangeInt(0, 15);
        if (effect->driver) {
            Vec root;
            Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(effect->driver));
            Vec3_Subtract_DestFirst(&effect->offset, &effect->pos, &root);
        }
        effect->state = 1;
        effect->step = 0;
        break;
    case 1: break;
    }
    if (!effect->timers[0]) {
        effect->slot.alpha -= lbl_806D57B4;
        if (effect->slot.alpha < lbl_806D5770) { DrawEffect_Free(effect); return; }
    }
    effect->rot.z = BuildOrientationFromYaw(effect->rot.z + effect->param[0]);
    effect->vel.y -= lbl_806D57B8;
    if (!effect->driver) {
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    } else {
        Vec root;
        Vec3_Add_DestFirst(&effect->offset, &effect->offset, &effect->vel);
        Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(effect->driver));
        Vec3_Add_DestFirst(&effect->pos, &root, &effect->offset);
    }
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
}

extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);

extern float Mtx44_GetZAxisScale(float m[4][4]);

void Effect_ApplyParentToChildPair_DcDe(DrawEffect *effect, float matrix[4][4], float alpha) {
    if (effect) {
        Mtx44_GetTranslation_ColMajor(&effect->pos, matrix);
        if (effect->children[0]) {
            DbgScene_CopyMatrix3x4Transpose(effect->children[0]->slot.mtx, matrix);
            Vec3_Copy(&effect->children[0]->pos, &effect->pos);
            effect->children[0]->slot.alpha = alpha;
            effect->children[0]->slot.visible = 1;
        }
        if (effect->children[1]) {
            Vec3_Copy(&effect->children[1]->pos, &effect->pos);
            effect->children[1]->scale = Mtx44_GetZAxisScale(matrix);
            effect->children[1]->slot.alpha = alpha;
            effect->children[1]->slot.visible = 1;
            VfxSlot_SetPositionFromVec_ByValue(&effect->children[1]->slot, effect->children[1]->pos);
            VfxSlot_SetScaleUniform(effect->children[1]->scale, &effect->children[1]->slot);
        }
    }
}

void Effect_TwoChild_Res35_36_Init(DrawEffect *effect) {
    int i;
    DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
    switch (effect->state) {
    case 0:
        for (i = 0; i < 2; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                if (i == 0)
                    VfxSlot_BindResource(&group->children[i]->slot, 0x35);
                else
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x36, 0);
                if (i == 0)
                    VfxSlot_SetMatrixSourceEnabled(&group->children[i]->slot, 1);
                group->children[i]->slot.visible = 0;
            }
        }
        ++effect->state;
        break;
    case 1: break;
    }
    if (effect->finished) {
        for (i = 0; i < 2; ++i) {
            DrawEffect_Free(group->children[i]);
            group->children[i] = 0;
        }
        DrawEffect_Free(effect);
    }
}

extern const float lbl_806D57BC, lbl_806D57C4;

extern const float lbl_806D5770, lbl_806D5790;

void Effect_ApplyUvScrollAlong_E4(DrawEffect *effect, const Vec *position, float scale, float alpha) {
    Vec offset;
    float reciprocal;
    if (!effect) return;
    if (effect->variant) {
        float uv = Vec3_DistanceSqrt(&effect->offset, position) / lbl_806D57BC;
        if (0.033333335f < uv) uv = 0.033333335f;
        if (uv < lbl_806D57C4) uv = lbl_806D57C4;
        VfxSlot_SetUVScroll(&effect->slot, uv, lbl_806D5770);
        Vec3_Copy(&effect->offset, position);
    }
    effect->scale = scale;
    Vec3_Copy(&effect->pos, position);
    Vec3_Subtract_DestFirst(&offset, &lbl_805DF3D0.eye, &effect->pos);
    reciprocal = lbl_806D5790 / Vec3_Magnitude_Wrapper(&offset);
    Vec3_Scale((2.0f * scale) * reciprocal, &offset, &offset);
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &offset);
    effect->slot.alpha = alpha;
    effect->slot.visible = 1;
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
}

void Effect_BindRes31or34_Init(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        if (effect->variant == 0) {
            VfxSlot_BindResourceEx(&effect->slot, 0x31, 0);
        } else {
            VfxSlot_BindResourceEx(&effect->slot, 0x34, 0);
        }
        effect->slot.visible = 0;
        ++effect->state;
        break;
    case 1:
        break;
    }
    if (effect->finished) {
        DrawEffect_Free(effect);
    }
}

void Effect_TwoChildRotate_FromPhase150(DrawEffect *effect, Vec *position, float scale, float alpha) {
    if (effect) {
        DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
        if (group->flags[0]) {
            group->param[0] += 0.05f;
            if (1.0f < group->param[0]) group->param[0] = 1.0f;
        } else {
            group->param[0] -= 0.05f;
            if (group->param[0] < 0.0f) group->param[0] = 0.0f;
        }
        group->param[1] += 0.0033333334f;
        if (1.0f < group->param[1]) group->param[1] -= 1.0f;
        { int i; for (i = 0; i < 2; ++i) {
            if (group->children[i]) {
                Vec3_Copy(&group->children[i]->pos, position);
                if (i == 0) group->children[i]->rot.z = -18.849552f * group->param[1];
                else group->children[i]->rot.z = -31.41592f * group->param[1];
                group->children[i]->scale = scale;
                group->children[i]->slot.alpha = group->param[0] * alpha;
                group->children[i]->slot.visible = 1;
                VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot, group->children[i]->pos);
                VfxSlot_SetRotationZ(group->children[i]->rot.z, &group->children[i]->slot);
                VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
            }
        } }
    }
}

extern const float lbl_806D5770;

void Effect_TwoChild_Res3C_3D_Init(DrawEffect *effect) {
    DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
    int i;
    switch (effect->state) {
    case 0:
        for (i = 0; i < 2; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                if (i == 0)
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x3C, 0);
                else
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x3D, 0);
                group->children[i]->slot.visible = 0;
            }
        }
        group->param[0] = lbl_806D5770;
        group->param[1] = lbl_806D5770;
        group->flags[0] = 0;
        ++effect->state;
        break;
    case 1: break;
    }
    if (effect->finished) {
        DrawEffect_Free(group->children[0]);
        DrawEffect_Free(group->children[1]);
        group->children[0] = 0;
        group->children[1] = 0;
        DrawEffect_Free(effect);
    }
}

extern const float lbl_806D5790, lbl_806D5784, lbl_806D5770;

extern void VfxSlot_Release(void *slot);

extern void VfxSlot_SetAnimFrame(void *slot, float frame);

void Effect_BindRes5Aor5B_AnimSpeed(DrawEffect *effect, float matrix[4][4], float phase) {
    if (effect) {
        if (phase < lbl_806D5790) {
            if ((unsigned char)effect->slot.resource != 0x5A) {
                VfxSlot_Release(&effect->slot);
                VfxSlot_BindResource(&effect->slot, 0x5A);
                VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
            }
            VfxSlot_SetAnimFrame(&effect->slot, lbl_806D5784 * phase);
            VfxSlot_SetAnimSpeed(&effect->slot, lbl_806D5770);
        } else {
            if ((unsigned char)effect->slot.resource != 0x5B) {
                VfxSlot_Release(&effect->slot);
                VfxSlot_BindResource(&effect->slot, 0x5B);
                VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
                VfxSlot_SetAnimSpeed(&effect->slot, lbl_806D5790);
            }
        }
        if (phase != lbl_806D5770) effect->slot.visible = 1;
        else effect->slot.visible = 0;
        DbgScene_CopyMatrix3x4Transpose(effect->slot.mtx, matrix);
        Mtx44_GetTranslation_ColMajor(&effect->pos, matrix);
        effect->scale = lbl_806D5790;
    }
}

extern int SoundMgr_CountActiveSEInstances(int sound);

extern void SoundMgr_PlaySE_Positional(int id, Vec pos, int a);

extern void SoundMgr_PlaySE_WithChannel(int sound, Vec position, int channel);

void SoundMgr_StopSE_OrSpecial(int id, int handle);

void Effect_SeC2_PositionalUpdate(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        effect->slot.visible = 0;
        effect->timers[0] = 0;
        effect->flags[0] = -1;
        ++effect->state;
        break;
    case 1:
        break;
    }
    if (effect->finished) {
        if (effect->flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0xC2, effect->flags[0]);
            effect->flags[0] = -1;
        }
        DrawEffect_Free(effect);
        return;
    }
    if (effect->flags[0] < 0) {
        effect->flags[0] = SoundMgr_CountActiveSEInstances(0xC2);
        if (effect->flags[0] >= 0)
            SoundMgr_PlaySE_Positional(0xC2, effect->pos, effect->flags[0]);
    } else {
        SoundMgr_PlaySE_WithChannel(0xC2, effect->pos, effect->flags[0]);
    }
}

extern const float lbl_806D5790, lbl_806D57D8, lbl_806D57DC, lbl_806D57E0, lbl_806D57E4;

extern float Vec3_HorizontalYawTo(const Vec *from, const Vec *to);

extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);

extern void Matrix4_PreMultiplyRotX(float angle, float dst[4][4], float src[4][4]);

extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec v);

void Effect_BuildYawPitchScaleMtx_48(DrawEffect *effect, const Vec *position, float scale, float alpha) {
    if (effect) {
        float matrix[4][4];
        Vec delta;
        Vec *camera;
        float yaw;
        Vec3_Copy(&effect->pos, position);
        camera = &lbl_805DF3D0.eye;
        Vec3_Subtract_DestFirst(&delta, camera, &effect->pos);
        Vec3_Scale(lbl_806D57D8 * (lbl_806D5790 / Vec3_Magnitude_Wrapper(&delta)), &delta, &delta);
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
        effect->scale = lbl_806D57D8 * scale;
        effect->slot.alpha = alpha;
        effect->slot.visible = 1;
        effect->param[0] = BuildOrientationFromYaw(lbl_806D57DC + effect->param[0]);
        yaw = BuildOrientationFromYaw(lbl_806D57E0 + Vec3_HorizontalYawTo(&effect->pos, camera));
        Matrix4_Identity(matrix);
        Mtx44_Scale_Uniform(effect->scale, matrix, matrix);
        Matrix4_PreMultiplyRotY(effect->param[0], matrix, matrix);
        Matrix4_PreMultiplyRotX(lbl_806D57E4, matrix, matrix);
        Matrix4_PreMultiplyRotY(yaw, matrix, matrix);
        Mtx44_Translate(matrix, matrix, effect->pos);
        DbgScene_CopyMatrix3x4Transpose(effect->slot.mtx, matrix);
    }
}

void Effect_BindRes25_Init(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        VfxSlot_BindResource(&effect->slot, 0x25);
        VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
        effect->param[0] = lbl_806D5770;
        effect->slot.visible = 0;
        ++effect->state;
        break;
    case 1:
        break;
    }
    if (effect->finished) {
        DrawEffect_Free(effect);
    }
}

extern const float lbl_806D57E8;

extern void Effect_SparkSpray_PlaceChildren(DrawEffect *effect, Vec position, float scale, float alpha);

void Effect_TwoChildPlace_AndForward_E4(DrawEffect *effect, const Vec *position, float scale, float alpha) {
    if (effect) {
        DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
        Vec3_Copy(&effect->pos, position);
        effect->scale = lbl_806D57E8 * scale;
        effect->slot.alpha = alpha;
        { int i; for (i = 0; i < 2; ++i) {
            if (group->children[i]) {
                Vec3_Copy(&group->children[i]->pos, &effect->pos);
                group->children[i]->scale = effect->scale;
                group->children[i]->slot.alpha = effect->slot.alpha;
                VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot, group->children[i]->pos);
                VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                group->children[i]->slot.visible = 1;
            }
        } }
        Effect_SparkSpray_PlaceChildren(group->children[2], *position, scale, alpha);
    }
}

extern void Effect_SparkSprayCompound_Update(DrawEffect *effect);

void Effect_SparkSprayCompound_Init(DrawEffect *effect) {
    DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
    int i;
    switch (effect->state) {
    case 0:
        for (i = 0; i < 2; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                if (i == 0)
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x26, 0);
                else
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x27, 0);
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
    case 1: break;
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

void Effect_FourSpark_Res65_68_Update(DrawEffect *effect) {
    int i;
    DrawEffectLinks *group=(DrawEffectLinks *)&effect->target;
    Vec root;
    if(group->driver) Mtx44_GetTranslation_RowMajor(&root,KartDriver_GetKartRootMtx(group->driver));
    switch(effect->state) {
    case 0:
        for(i=0;i<4;++i) {
            group->children[i]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(group->children[i]) {
                switch(i) {
                case 0: VfxSlot_BindResourceEx(&group->children[i]->slot,0x68,0); break;
                case 1: VfxSlot_BindResourceEx(&group->children[i]->slot,0x65,0); break;
                case 2: VfxSlot_BindResourceEx(&group->children[i]->slot,0x66,0); break;
                case 3: VfxSlot_BindResourceEx(&group->children[i]->slot,0x67,0); break;
                }
            }
        }
        effect->scale *= 0.8f;
        if(group->driver) Vec3_Subtract_DestFirst(&group->offset,&effect->pos,&root);
        group->param[0]=0.0f;
        ++effect->state;
        break;
    case 1: break;
    }
    group->param[0] += 1.0f;
    if(24.0f < group->param[0]) {
        for(i=0;i<4;++i) { DrawEffect_Free(group->children[i]); group->children[i]=0; }
        DrawEffect_Free(effect);
        return;
    }
    if(group->driver) Vec3_Add_DestFirst(&effect->pos,&root,&group->offset);
    if(FinalLapCoinJump_CheckActiveForObject(group->driver)) effect->slot.visible=0;
    else effect->slot.visible=1;
    for(i=0;i<4;++i) {
        if(group->children[i]) {
            switch((unsigned char)group->children[i]->slot.resource) {
            case 0x68: {
                float t=group->param[0] / 6.0f;
                if(0.0f<=t && t<=1.0f) {
                    Vec3_Copy(&group->children[i]->pos,&effect->pos);
                    group->children[i]->rot.z=3.141592f*t;
                    group->children[i]->scale=t*effect->scale;
                    VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot,group->children[i]->pos);
                    VfxSlot_SetRotationZ(group->children[i]->rot.z, &group->children[i]->slot);
                    VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                    group->children[i]->slot.visible=effect->slot.visible;
                } else group->children[i]->slot.visible=0;
                break;
            }
            case 0x65: {
                float t=(group->param[0]-6.0f)/6.0f;
                if(0.0f<=t && t<=1.0f) {
                    float threshold;
                    Vec3_Copy(&group->children[i]->pos,&effect->pos);
                    threshold=0.3f;
                    group->children[i]->rot.z=3.141592f*t;
                    group->children[i]->scale=effect->scale;
                    if(t<threshold) group->children[i]->scale *= t/threshold;
                    else group->children[i]->scale *= 1.0f-(t-threshold)/0.7f;
                    VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot,group->children[i]->pos);
                    VfxSlot_SetRotationZ(group->children[i]->rot.z, &group->children[i]->slot);
                    VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                    group->children[i]->slot.visible=effect->slot.visible;
                } else group->children[i]->slot.visible=0;
                break;
            }
            case 0x66: {
                float t=(group->param[0]-12.0f)/6.0f;
                if(0.0f<=t && t<=1.0f) {
                    Vec3_Copy(&group->children[i]->pos,&effect->pos);
                    group->children[i]->rot.z=1.570796f*t;
                    group->children[i]->scale=1.5f*effect->scale;
                    VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot,group->children[i]->pos);
                    VfxSlot_SetRotationZ(group->children[i]->rot.z, &group->children[i]->slot);
                    VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                    group->children[i]->slot.visible=effect->slot.visible;
                } else group->children[i]->slot.visible=0;
                break;
            }
            case 0x67: {
                float t=(group->param[0]-12.0f)/12.0f;
                if(0.0f<=t && t<=1.0f) {
                    Vec3_Copy(&group->children[i]->pos,&effect->pos);
                    group->children[i]->rot.z=6.283184f*t;
                    group->children[i]->scale=(0.6f*(1.0f+2.0f*t))*effect->scale;
                    group->children[i]->slot.alpha=1.0f-0.5f*t;
                    VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot,group->children[i]->pos);
                    VfxSlot_SetRotationZ(group->children[i]->rot.z, &group->children[i]->slot);
                    VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                    group->children[i]->slot.visible=effect->slot.visible;
                } else group->children[i]->slot.visible=0;
                break;
            }
            }
        }
    }
}

extern const float lbl_806D5790,lbl_806D5770,lbl_806D578C,lbl_806D580C,lbl_806D5810,lbl_806D57B8,lbl_806D5814,lbl_806D5818;

extern void Matrix4_PreMultiplyRotZ(float angle, float dst[4][4], float src[4][4]);

extern signed char ItemObject_GetGroundTypeAt(Vec pos, float *y, int flag);

void Effect_KartTrailRes3A_Update(DrawEffect *effect) {
 float root[4][4];
 float inverse[4][4];
 float matrix[4][4];
 Mtx_TransposeToMtx44(root,KartDriver_GetKartRootMtx(effect->driver));
 switch(effect->state) {
 case 0: {
  VfxSlot_BindResource(&effect->slot,0x3A);
  VfxSlot_SetMatrixSourceEnabled(&effect->slot,1);
  Mtx44_Inverse_GaussJordan(inverse,root);
  Mtx44_TransformVec3_ByValue(&effect->offset,inverse,effect->pos);
  effect->slot.alpha=lbl_806D5790;
  effect->param[0]=lbl_806D5770;
  effect->timers[0]=10;
  ++effect->state;
  break;
 }
 case 1: break;
 }
 if(effect->timers[0]==0) {
  effect->slot.alpha-=lbl_806D578C;
  if(effect->slot.alpha<lbl_806D5770) {DrawEffect_Free(effect);return;}
 }
 Mtx44_TransformVec3_ByValue(&effect->pos,root,effect->offset);
 if(ItemObject_GetGroundTypeAt(effect->pos,&effect->pos.y,0)) {
  effect->rot.x=Item_ProbeForwardGroundPitch(effect->pos,lbl_806D5770,lbl_806D580C,lbl_806D5770);
  effect->rot.z=Item_ProbeLateralGroundPitch(effect->pos,lbl_806D5770,lbl_806D580C,lbl_806D5770);
  effect->pos.y+=lbl_806D5810;
 }
 effect->param[0]+=lbl_806D57B8;
 effect->scale=lbl_806D5814*effect->param[0];
 Matrix4_Identity(matrix);
 Matrix4_PreMultiplyRotX(lbl_806D5818, matrix, matrix);
 Mtx44_Scale_Uniform(effect->scale, matrix, matrix);
 Matrix4_PreMultiplyRotZ(effect->rot.z, matrix, matrix);
 Matrix4_PreMultiplyRotX(effect->rot.x, matrix, matrix);
 Mtx44_Translate(matrix,matrix,effect->pos);
 DbgScene_CopyMatrix3x4Transpose(effect->slot.mtx,matrix);
 if(FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible=0;
 else effect->slot.visible=1;
 if(effect->timers[0]) --effect->timers[0];
 if(effect->timers[1]) --effect->timers[1];
 if(effect->timers[2]) --effect->timers[2];
 if(effect->timers[3]) --effect->timers[3];
}

void CoinJumpFx_UpdateParticleGrid(DrawEffect *effect,const Vec *position,float scale,float alpha) {
    if(effect) {
        float particleScale=1.8f*scale;
        DrawEffectLinks *group=(DrawEffectLinks *)&effect->target;
        DrawEffect *child;
        int i;
        int j;
        for(i=0;i<2;++i) {
            for(j=0;j<2;++j) {
                int index=i*2+j;
                if (group->children[index]) {
                    child = group->children[index];
                    Vec3_Copy(&child->pos,position);
                    child->scale=particleScale;
                    child->slot.alpha=alpha;
                    if(i==0) {
                        group->param[index]+=0.5f;
                        if(90.0f<group->param[index]) group->param[index]-=90.0f;
                        child->rot.z=BuildOrientationFromYaw(0.017453288659453392f*((-6.0f)*group->param[index]));
                        child->scale*=(-0.006666666828095913f)*group->param[index]+1.0f;
                        if(0.0f<=group->param[index] && group->param[index]<=15.0f)
                            child->slot.alpha*=0.06666667014360428f*group->param[index];
                        else if(15.0f<=group->param[index] && group->param[index]<=70.0f) { }
                        else if(70.0f<=group->param[index] && group->param[index]<=90.0f)
                            child->slot.alpha*=(-0.05f)*(group->param[index]-70.0f)+1.0f;
                    } else {
                        Vec delta;
                        float inv;
                        group->param[index]+=0.5f;
                        if(60.0f<group->param[index]) group->param[index]-=60.0f;
                        Vec3_Subtract_DestFirst(&delta,&lbl_805DF3D0.eye,&child->pos);
                        inv=1.0f/Vec3_Magnitude_Wrapper(&delta);
                        Vec3_Scale(scale*(5.0f*inv), &delta, &delta);
                        Vec3_Add_DestFirst(&child->pos,&child->pos,&delta);
                        if(0.0f<=group->param[index] && group->param[index]<=30.0f)
                            child->scale*=(-0.0033333341125398874f)*group->param[index]+1.0f;
                        else child->scale*=(-0.026666665449738503f)*(group->param[index]-30.0f)+0.9f;
                        if(0.0f<=group->param[index] && group->param[index]<=15.0f)
                            child->slot.alpha*=0.06666667014360428f*group->param[index];
                    }
                    VfxSlot_SetPositionFromVec_ByValue(&child->slot,child->pos);
                    VfxSlot_SetRotationZ(child->rot.z, &child->slot);
                    VfxSlot_SetScaleUniform(child->scale, &child->slot);
                    child->slot.visible=1;
                }
            }
        }
        if(effect->variant) {
            child=group->children[4];
            if(child) {
                Vec delta;
                float inv;
                Vec3_Copy(&child->pos,position);
                child->scale=1.2f*scale;
                child->slot.alpha=alpha;
                group->param[4]+=1.0f;
                if(360.0f<group->param[4]) group->param[4]-=360.0f;
                Vec3_Subtract_DestFirst(&delta,&lbl_805DF3D0.eye,&child->pos);
                inv=1.0f/Vec3_Magnitude_Wrapper(&delta);
                Vec3_Scale(scale*(6.0f*inv), &delta, &delta);
                Vec3_Add_DestFirst(&child->pos,&child->pos,&delta);
                child->rot.z=BuildOrientationFromYaw(0.017453288659453392f*(-group->param[4]));
                VfxSlot_SetPositionFromVec_ByValue(&child->slot,child->pos);
                VfxSlot_SetRotationZ(child->rot.z, &child->slot);
                VfxSlot_SetScaleUniform(child->scale, &child->slot);
                child->slot.visible=1;
            }
        }
    }
}

/* Spawns the sprites CoinJumpFx_UpdateParticleGrid places. */

extern const float lbl_806D5770, lbl_806D577C, lbl_806D5780, lbl_806D5784, lbl_806D5790, lbl_806D5798, lbl_806D57D8;

extern const float lbl_806D5810, lbl_806D5814, lbl_806D584C;

void CoinJumpFx_SpawnSlots(DrawEffect *effect) {
    int i,j;
    DrawEffectLinks *group=(DrawEffectLinks *)&effect->target;
    switch(effect->state) {
    case 0:
        for(i=0;i<2;++i) {
            for(j=0;j<2;++j) {
                int index=i*2+j;
                group->children[index]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
                if(group->children[index]) {
                    if(i==0) VfxSlot_BindResourceEx(&group->children[index]->slot,0x2B,0);
                    else VfxSlot_BindResourceEx(&group->children[index]->slot,0x2A,0);
                    group->children[index]->slot.visible=0;
                    switch(index) {
                    case 0: group->param[index]=lbl_806D5770; break;
                    case 1: group->param[index]=lbl_806D5814; break;
                    case 2: group->param[index]=lbl_806D5770; break;
                    case 3: group->param[index]=lbl_806D5780; break;
                    }
                }
            }
        }
        if(effect->variant) {
            group->children[4]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(group->children[4]) {
                VfxSlot_BindResourceEx(&group->children[4]->slot,0x2C,0);
                VfxSlot_SetUVScroll(&group->children[4]->slot,lbl_806D5770,lbl_806D584C);
                group->children[4]->slot.visible=0;
                group->param[4]=lbl_806D5770;
            }
        }
        ++effect->state;
        break;
    case 1: break;
    }
    if(effect->finished) {
        for(i=0;i<2;++i) {
            for(j=0;j<2;++j) {
                int index=i*2+j;
                DrawEffect_Free(group->children[index]);
                group->children[index]=0;
            }
        }
        if(effect->variant) {
            DrawEffect_Free(group->children[4]);
            group->children[4]=0;
        }
        DrawEffect_Free(effect);
    }
}
