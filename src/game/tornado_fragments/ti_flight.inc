extern char *ItemObject_AllocFromPool();
extern int Item_AdvanceFallingDrop(void *, void *, void *, float);
extern int Item_AdvanceTetherToJoint13(void *, void *, float, float, float);
extern int SoundMgr_CountActiveSEInstances(int se);
extern void SoundMgr_PlaySE_Positional();
extern void SoundMgr_PlaySE_WithChannel();
extern void SoundMgr_StopSE_OrSpecial();
extern void SpriteSlot_InitNonLoop();
extern void SpriteSlot_SetJointVisibilityByName();
extern void SpriteSlot_SetPositionFromVec();
extern void SpriteSlot_SetRotationQuatFromVec();
extern void SpriteSlot_SetScaleXYZ(void *slot, float x, float y, float z);
extern void SpriteSlot_SetTranslateDxDy(void *slot, float dx, float dy);
extern void Tornado_LockOnHomingTick();
extern void Vec3_Scale(void *dst, void *src, float k);
extern double sin(double);

extern void fn_800D748C(void);
extern const char lbl_8032FE74[];
extern const unsigned int Tornado_FlightTick_rodata_8032FE8C[];

/* Thrown tornado. Three funnel sprites follow its flight, spin and fade. */
#pragma exceptions on
static inline void TornadoFlight_Shrink(char *self, char *sub)
{
    switch (TI_S8(self, 0xc9)) {
    case 0:
        TI_F32(sub, 0x18) = 0.2f;
        TI_U8(self, 0xc9) = TI_U8(self, 0xc9) + 1;
        /* fall through */
    case 1:
        TI_F32(self, 0x2c) = TI_F32(self, 0x2c) - 0.05f;
        if (TI_F32(self, 0x2c) < 0.0f) {
            TI_F32(self, 0x2c) = 0.0f;
            TI_U32(sub, 4) = 0x78;
            TI_U8(self, 0xc9) = TI_U8(self, 0xc9) + 1;
            break;
        }
        Vec3_Scale(self + 0xb8, self + 0xb8, 0.9f);
        if (Item_AdvanceFallingDrop(self, 0, 0, 0.0f) != 0) {
            TI_F32(self, 0xbc) += -0.6f;
        } else {
            TI_F32(self, 0xbc) = 0.0f;
        }
        TI_F32(sub, 0x18) *= 0.8f;
        TI_F32(sub, 0x20) = TI_F32(sub, 0x20) + TI_F32(sub, 0x18);
        break;
    case 2:
        if (TI_U32(sub, 4) == 0) {
            TI_U8(self, 0xc8) = 3;
            TI_U8(self, 0xc9) = 0;
        }
        break;
    }
}

#pragma use_lmw_stmw on
#define TORNADO_CHILD(p) TI_PTR(p, 0x5c)
void Tornado_FlightTick(char *self)
{
    TIVec3 sePos;
    TIVec3 sePos2;
    TIVec3 v;
    TIVec3 v2;
    int j;
    char *p;
    char *slot;
    char *sub;
    float phase;
    TIVec3 scale;
    int i;

    sub = self + 0xec;
    switch (TI_S8(self, 0xc8)) {
    case 0:
        TI_U32(self, 8) = 0x4f;
        SpriteSlot_InitNonLoop(self + 0x14, 0x50);
        TI_U8(self, 0x28) = 0;
        TI_U8(self, 0x8c) = 5;
        TI_U8(self, 0x8d) = 0;
        TI_F32(sub, 0x1c) = 0.0f;
        TI_F32(sub, 0x20) = 1.0f;
        *(int *)(sub + 0x30) = -1;
        slot = sub;
        for (i = 0; i < 3; i++, slot += sizeof(char *)) {
            TORNADO_CHILD(slot) = ItemObject_AllocFromPool(fn_800D748C);
            if (TORNADO_CHILD(slot) != 0) {
                SpriteSlot_InitNonLoop(TORNADO_CHILD(slot) + 0x14, 0x50);
                if (i == 0) {
                    SpriteSlot_SetTranslateDxDy(TORNADO_CHILD(slot) + 0x14, 0.08888889f, 0.0f);
                }
                if (i == 0) {
                    SpriteSlot_SetJointVisibilityByName(TORNADO_CHILD(slot) + 0x14, lbl_8032FE74, 0x10, 0);
                    SpriteSlot_SetJointVisibilityByName(TORNADO_CHILD(slot) + 0x14, Tornado_FlightTick_rodata_8032FE8C, 0x10, 1);
                } else {
                    SpriteSlot_SetJointVisibilityByName(TORNADO_CHILD(slot) + 0x14, lbl_8032FE74, 0x10, 1);
                    SpriteSlot_SetJointVisibilityByName(TORNADO_CHILD(slot) + 0x14, Tornado_FlightTick_rodata_8032FE8C, 0x10, 0);
                }
            }
        }
        TI_U8(self, 0xc8) = 1;
        TI_U8(self, 0xc9) = 0;
        /* fall through */
    case 1:
        Tornado_LockOnHomingTick(self, sub);
        break;
    case 2:
        switch (TI_S8(self, 0xcb)) {
        case 3:
            switch (TI_S8(self, 0xc9)) {
            case 0:
                GetSpawnPosition(self + 0xb8, 0.0f, 0.0f, 0.0f);
                TI_F32(sub, 0x14) = 0.0f;
                TI_F32(sub, 0x18) = TI_F32(self, 0xc4);
                TI_U8(self, 0xc9) = TI_U8(self, 0xc9) + 1;
                /* fall through */
            case 1:
                if (Item_AdvanceTetherToJoint13(self, sub + 0x14, TI_F32(sub, 0x18), 0.0f, 0.0f) != 0) {
                    TI_F32(self, 0x2c) = 0.0f;
                    TI_U32(sub, 4) = 0x78;
                    TI_U8(self, 0xc9) = TI_U8(self, 0xc9) + 1;
                }
                break;
            case 2:
                if (TI_U32(sub, 4) == 0) {
                    TI_U8(self, 0xc8) = 3;
                    TI_U8(self, 0xc9) = 0;
                }
                break;
            }
            break;
        case 4:
            TornadoFlight_Shrink(self, sub);
            break;
        case 7:
            TornadoFlight_Shrink(self, sub);
            break;
        case 9:
            TornadoFlight_Shrink(self, sub);
            break;
        case 5:
            TornadoFlight_Shrink(self, sub);
            break;
        }
        break;
    case 3:
        slot = sub;
        for (i = 0; i < 3; i++, slot += sizeof(char *)) {
            SpriteSlot_Container_Free(TORNADO_CHILD(slot));
            TORNADO_CHILD(slot) = 0;
        }
        if (*(int *)(sub + 0x30) >= 0) {
            SoundMgr_StopSE_OrSpecial(0x82, *(int *)(sub + 0x30));
            *(int *)(sub + 0x30) = -1;
        }
        SpriteSlot_Container_Free(self);
        return;
    }

    Vec3_Add_DestFirst((float *)(self + 0xa0), (float *)(self + 0xa0), (float *)(self + 0xb8));
    if (*(int *)(sub + 0x30) < 0) {
        *(int *)(sub + 0x30) = SoundMgr_CountActiveSEInstances(0x82);
        if (*(int *)(sub + 0x30) >= 0) {
            sePos = *(TIVec3 *)(self + 0xa0);
            SoundMgr_PlaySE_Positional(0x82, &sePos, *(int *)(sub + 0x30));
        }
    } else {
        sePos2 = *(TIVec3 *)(self + 0xa0);
        SoundMgr_PlaySE_WithChannel(0x82, &sePos2, *(int *)(sub + 0x30));
    }

    TI_F32(sub, 0x1c) += 0.0055555557f;
    if (1.0f < TI_F32(sub, 0x1c)) {
        TI_F32(sub, 0x1c) -= 1.0f;
    }

    j = 0;
    p = sub;
    for (; j < 3; j++, p += sizeof(char *)) {
        if (TORNADO_CHILD(p) == 0) {
            continue;
        }
        Vec3_Copy((float *)(TORNADO_CHILD(p) + 0xa0), (float *)(self + 0xa0));
        v = *(TIVec3 *)(TORNADO_CHILD(p) + 0xa0);
        SpriteSlot_SetPositionFromVec(TORNADO_CHILD(p) + 0x14, &v);
        phase = TI_F32(sub, 0x1c);
        if (j == 2) {
            phase += 0.5f;
            if (1.0f < phase) {
                phase -= 1.0f;
            }
        }
        Vec3_Copy((float *)(TORNADO_CHILD(p) + 0xac), (float *)(self + 0xac));
        switch (j) {
        case 0:
            TI_F32(TORNADO_CHILD(p), 0xb0) = BuildOrientationFromYaw(-12.566368f * phase + TI_F32(TORNADO_CHILD(p), 0xb0));
            break;
        case 1:
            TI_F32(TORNADO_CHILD(p), 0xb0) = BuildOrientationFromYaw(25.132736f * phase + TI_F32(TORNADO_CHILD(p), 0xb0));
            break;
        case 2:
            TI_F32(TORNADO_CHILD(p), 0xb0) = BuildOrientationFromYaw(25.132736f * phase + TI_F32(TORNADO_CHILD(p), 0xb0));
            break;
        }
        v2 = *(TIVec3 *)(TORNADO_CHILD(p) + 0xac);
        SpriteSlot_SetRotationQuatFromVec(TORNADO_CHILD(p) + 0x14, &v2);
        TI_F32(TORNADO_CHILD(p), 0xc4) = TI_F32(self, 0xc4);
        scale.y = TI_F32(TORNADO_CHILD(p), 0xc4);
        scale.x = scale.z = scale.y * TI_F32(sub, 0x20);
        if (j != 0) {
            scale.y = scale.y * (0.8f * phase + 0.2f);
        }
        SpriteSlot_SetScaleXYZ(TORNADO_CHILD(p) + 0x14, scale.x, scale.y, scale.z);
        TI_F32(TORNADO_CHILD(p), 0x2c) = TI_F32(self, 0x2c);
        if (j != 0) {
            float k = (float)sin(0.017453289f * (360.0f * phase + 270.0f));
            TI_F32(TORNADO_CHILD(p), 0x2c) *= (1.0f + k) / 2.0f;
        }
    }

    if (TI_U32(sub, 4) != 0) {
        TI_U32(sub, 4) = TI_U32(sub, 4) - 1;
    }
    if (TI_U32(sub, 8) != 0) {
        TI_U32(sub, 8) = TI_U32(sub, 8) - 1;
    }
    if (TI_U32(sub, 0xc) != 0) {
        TI_U32(sub, 0xc) = TI_U32(sub, 0xc) - 1;
    }
    if (TI_U32(sub, 0x10) != 0) {
        TI_U32(sub, 0x10) = TI_U32(sub, 0x10) - 1;
    }
}
#undef TORNADO_CHILD
#pragma use_lmw_stmw reset
#pragma exceptions reset

