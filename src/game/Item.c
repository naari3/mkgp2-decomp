/* 29 TUs merged by tools/merge_tus.py, .text 0x800d8e20..0x800dca70.
 * Each section is the preprocessed original TU with its names suffixed _pN
 * (tools/extab_user_renames.json maps the symbols back). */
/* ==== game/Item_ComputeBiasedTargetPos.c (0x800d8e20) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
typedef struct Vec_p28 {
float x_p28;
float y_p28;
float z_p28;
} Vec_p28;
extern unsigned char *DrawEffect_SpawnDirect_p28(void *callback_p28);
extern void DrawEffect_Free_p28(void *e_p28);
extern void VfxSlot_BindResource_p28(void *slot_p28, int res_p28);
extern void VfxSlot_BindResourceEx_p28(void *slot_p28, unsigned int res_p28, int flags_p28);
extern void VfxSlot_SetMatrixSourceEnabled_p28(void *slot_p28, int enabled_p28);
extern void VfxSlot_SetPositionFromVec_p28(void *slot_p28, const Vec_p28 *pos_p28);
extern void VfxSlot_SetRotationZ_p28(void *slot_p28, float angle_p28);
extern void VfxSlot_SetRotationXYZFromVec_p28(void *slot_p28, const Vec_p28 *rot_p28);
extern void VfxSlot_SetRotationXYZ_p28(void *slot_p28, float x_p28, float y_p28, float z_p28);
extern float BuildOrientationFromYaw_p28(float yaw_p28);
extern void Mtx_TransposeToMtx44_p28(float dst_p28[4][4], const void *src_p28);
extern void Matrix4_Identity_p28(float m_p28[4][4]);
extern void Matrix4_PreMultiplyTranslation_p28(float dst_p28[4][4], float src_p28[4][4], float x_p28, float y_p28, float z_p28);
extern void Matrix4_Multiply_p28(float a_p28[4][4], float b_p28[4][4], float out_p28[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose_p28(void *dst_p28, float src_p28[4][4]);
extern unsigned char FinalLapCoinJump_CheckActiveForObject_p28(void *driver_p28);
extern void VfxSlot_SetScaleUniform_p28(void *slot_p28, float scale_p28);
extern void *KartDriver_GetKartRootMtx_p28(void *driver_p28);
extern void Mtx44_GetTranslation_RowMajor_p28(Vec_p28 *out_p28, void *mtx_p28);
extern void Vec3_Copy_p28(Vec_p28 *dst_p28, const Vec_p28 *src_p28);
extern void Vec3_Add_DestFirst_p28(Vec_p28 *dst_p28, const Vec_p28 *a_p28, const Vec_p28 *b_p28);
extern void Vec3_Subtract_DestFirst_p28(Vec_p28 *dst_p28, const Vec_p28 *a_p28, const Vec_p28 *b_p28);
extern float Vec3_Magnitude_Wrapper_p28(const Vec_p28 *v_p28);
extern void Vec3_Scale_p28(Vec_p28 *dst_p28, const Vec_p28 *src_p28, float scale_p28);
extern float Rand_RangeFloat_p28(float lo_p28, float hi_p28);
extern void Vec2_RotateX_p28(Vec_p28 *out_p28, const Vec_p28 *in_p28, float angle_p28);
extern void Vec2_RotateY_p28(Vec_p28 *out_p28, const Vec_p28 *in_p28, float angle_p28);
extern void Vec2_RotateZ_p28(Vec_p28 *out_p28, const Vec_p28 *in_p28, float angle_p28);
extern void GetSpawnPosition_p28(Vec_p28 *out_p28, float x_p28, float y_p28, float z_p28);
extern void *KartDriver_GetJointByIdx_p28(void *driver_p28, int idx_p28);
static inline void DrawEffect_TickTimer_p28(unsigned int *t_p28)
{
if (*t_p28 != 0) {
(*t_p28)--;
}
}
extern float Vec3_HorizontalMagnitude_p28(const Vec_p28 *v_p28);
extern void Vec3_ScaleXZ_p28(Vec_p28 *dst_p28, const Vec_p28 *src_p28, float s_p28);
void Item_ComputeBiasedTargetPos(Vec_p28 *out_p28, const Vec_p28 *target_p28, unsigned char *driver_p28)
{
Vec_p28 kartPos_p28;
Vec_p28 d_p28;
float mag_p28;
float k_p28;
Mtx44_GetTranslation_RowMajor_p28(&kartPos_p28, KartDriver_GetKartRootMtx_p28(driver_p28));
Vec3_Subtract_DestFirst_p28(&d_p28, target_p28, &kartPos_p28);
mag_p28 = Vec3_HorizontalMagnitude_p28(&d_p28);
switch (*(unsigned int *)(driver_p28 + 0x1F8)) {
case 0: k_p28 = 1.0f; break;
case 1: k_p28 = 1.0f; break;
case 2: k_p28 = 1.1f; break;
case 3: k_p28 = 1.0f; break;
case 4: k_p28 = 1.2f; break;
case 5: k_p28 = 1.0f; break;
case 6: k_p28 = 1.2f; break;
case 7: k_p28 = 1.0f; break;
case 8: k_p28 = 1.0f; break;
case 9: k_p28 = 1.0f; break;
case 10: k_p28 = 1.0f; break;
case 11: k_p28 = 1.0f; break;
case 12: k_p28 = 1.0f; break;
default: k_p28 = 1.0f; break;
}
k_p28 = 15.0f * k_p28;
if (mag_p28) {
mag_p28 = 1.0f / mag_p28;
Vec3_ScaleXZ_p28(&d_p28, &d_p28, mag_p28 * k_p28);
} else {
GetSpawnPosition_p28(&d_p28, 0.0f, d_p28.y_p28, k_p28);
}
Vec3_Add_DestFirst_p28(out_p28, &kartPos_p28, &d_p28);
}
#pragma use_lmw_stmw reset
#pragma exceptions reset
/* ==== game/Vec3_AddNormalizedXZ.c (0x800d8f6c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3f_p0 {
float x_p0;
float y_p0;
float z_p0;
} Vec3f_p0;
static inline float MathInline_sqrtf_p0(float x_p0)
{
volatile float y_p0;
if (x_p0 > 0.0f) {
double guess_p0 = __frsqrte(x_p0);
guess_p0 = 0.5 * guess_p0 * (3.0 - x_p0 * (guess_p0 * guess_p0));
guess_p0 = 0.5 * guess_p0 * (3.0 - x_p0 * (guess_p0 * guess_p0));
guess_p0 = 0.5 * guess_p0 * (3.0 - x_p0 * (guess_p0 * guess_p0));
y_p0 = (float)(x_p0 * guess_p0);
return y_p0;
}
return x_p0;
}
extern const float lbl_806D5AC8_p0;
extern float Vec3_Magnitude_Wrapper_p0(const Vec3f_p0 *);
extern void Vec3_Scale_p0(Vec3f_p0 *out_p0, const Vec3f_p0 *v_p0, float s_p0);
extern void Vec3_Add_DestFirst_p0(Vec3f_p0 *out_p0, const Vec3f_p0 *a_p0, const Vec3f_p0 *b_p0);
void Vec3_AddNormalizedXZ(void *owner_p0, Vec3f_p0 *pos_p0, const Vec3f_p0 *dir_p0)
{
Vec3f_p0 step_p0;
float mag_p0;
if (owner_p0 == 0) {
return;
}
mag_p0 = Vec3_Magnitude_Wrapper_p0(dir_p0);
if (mag_p0 == lbl_806D5AC8_p0) {
return;
}
Vec3_Scale_p0(&step_p0, dir_p0, 0.5f * (1.0f / mag_p0));
step_p0.y_p0 = lbl_806D5AC8_p0;
Vec3_Add_DestFirst_p0(pos_p0, pos_p0, &step_p0);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Item.c (0x800d8ff0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef unsigned char u8_p1;
typedef struct Vec3_p1 {
float x_p1;
float y_p1;
float z_p1;
} Vec3_p1;
typedef struct KartDriverView_p1 {
char pad0_p1[0x1F4];
int mode_p1;
char pad1F8_p1[0x40];
int finalLapJump_p1;
char pad23C_p1[0xCC];
void *itemDispatcher_p1;
} KartDriverView_p1;
typedef struct ItemView_p1 {
char pad0_p1[8];
int alias_p1;
char padC_p1[0x94];
Vec3_p1 velocity_p1;
float yaw_p1;
float pitch_p1;
char padB4_p1[4];
Vec3_p1 position_p1;
float tetherAlpha_p1;
char padC8_p1[0xC0];
KartDriverView_p1 *driver_p1;
} ItemView_p1;
extern void *KartDriver_GetKartRootMtx_p1(KartDriverView_p1 *driver_p1);
extern void Mtx44_GetTranslation_RowMajor_p1(Vec3_p1 *out_p1, void *mtx_p1);
extern void Vec3_Subtract_DestFirst_p1(Vec3_p1 *out_p1, const Vec3_p1 *a_p1, const Vec3_p1 *b_p1);
extern void Vec3_Copy_p1(Vec3_p1 *out_p1, const Vec3_p1 *in_p1);
extern void GetSpawnPosition_p1(Vec3_p1 *out_p1, float x_p1, float y_p1, float z_p1);
extern float Vec3_Magnitude_Wrapper_p1(Vec3_p1 *v_p1);
extern void Vec3_Scale_p1(Vec3_p1 *out_p1, const Vec3_p1 *in_p1, float scale_p1);
extern const float lbl_806D5AB8_p1;
extern const float lbl_806D5AC8_p1;
extern const float lbl_806D5AD0_p1;
extern u8_p1 g_finalLapCoinJumpEnabled_p1;
extern int ItemAlias_HitRemapLookup_p1(int alias_p1);
extern int ItemAlias_DestToSource_p1(int alias_p1, int zero_p1);
extern u8_p1 ItemAliasTable_LookupSlotIndex_p1(u8_p1 source_p1);
extern void *KartDriver_GetJointByIdx_p1(KartDriverView_p1 *driver_p1, int index_p1);
extern float BuildOrientationFromYaw_p1(float angle_p1);
extern const float lbl_806D5AD4_p1;
void Item_PrepareHitRebound(ItemView_p1 *item_p1, Vec3_p1 *rebound_p1, Vec3_p1 *oldPosition_p1,
int *state_p1)
{
Vec3_p1 kartPosition_p1;
int allowed_p1;
int finalLap_p1;
if (item_p1 == 0) {
return;
}
Mtx44_GetTranslation_RowMajor_p1(
&kartPosition_p1, KartDriver_GetKartRootMtx_p1(item_p1->driver_p1));
Vec3_Subtract_DestFirst_p1(&item_p1->velocity_p1, &item_p1->velocity_p1, &item_p1->position_p1);
Vec3_Subtract_DestFirst_p1(&item_p1->velocity_p1, &item_p1->velocity_p1, &item_p1->position_p1);
Vec3_Copy_p1(oldPosition_p1, &item_p1->position_p1);
GetSpawnPosition_p1(&item_p1->position_p1, lbl_806D5AC8_p1, lbl_806D5AC8_p1,
lbl_806D5AC8_p1);
Vec3_Subtract_DestFirst_p1(rebound_p1, &item_p1->velocity_p1, &kartPosition_p1);
Vec3_Scale_p1(rebound_p1, rebound_p1,
lbl_806D5AD0_p1 * (lbl_806D5AB8_p1 / Vec3_Magnitude_Wrapper_p1(rebound_p1)));
if (item_p1->driver_p1 == 0) {
allowed_p1 = 0;
} else {
switch (item_p1->driver_p1->mode_p1) {
case 0: allowed_p1 = 1; break;
case 1: allowed_p1 = 1; break;
case 2: allowed_p1 = 1; break;
case 3: allowed_p1 = 1; break;
default:
allowed_p1 = 0;
break;
}
}
if (allowed_p1 != 0) {
*state_p1 = 6;
} else {
*state_p1 = 0;
}
if (item_p1->driver_p1 == 0) {
finalLap_p1 = 0;
} else {
if (item_p1->driver_p1 == 0) {
finalLap_p1 = 0;
} else if (item_p1->driver_p1->finalLapJump_p1 != 0) {
finalLap_p1 = 1;
} else {
finalLap_p1 = 0;
}
if (finalLap_p1 != 0) {
if (g_finalLapCoinJumpEnabled_p1 != 0) {
finalLap_p1 = 1;
} else {
finalLap_p1 = 0;
}
} else {
finalLap_p1 = 0;
}
}
if ((u8_p1)finalLap_p1 != 0) {
*state_p1 = 0;
}
}

#pragma cplusplus on

class ItemDispatcher_p1 {
public:
virtual void slot0_p1();
virtual void slot1_p1();
virtual void slot2_p1();
virtual void slot3_p1();
virtual void slot4_p1();
virtual void dispatch_p1(int alias_p1, int zero_p1);
};
extern "C"{
int Item_AdvanceTetherToJoint13(ItemView_p1 *item_p1, float *progress_p1,
float tetherScale_p1, float yawStep_p1,
float pitchStep_p1)
{
Vec3_p1 jointPosition_p1;
KartDriverView_p1 *driver_p1;
int alias_p1;
void *dispatcher_p1;
if (item_p1 == 0) {
return 1;
}
if (lbl_806D5AB8_p1 == *progress_p1) {
return 1;
}
*progress_p1 += lbl_806D5AD4_p1;
if (lbl_806D5AB8_p1 < *progress_p1) {
*progress_p1 = lbl_806D5AB8_p1;
item_p1->tetherAlpha_p1 = lbl_806D5AC8_p1;
alias_p1 = ItemAlias_HitRemapLookup_p1(item_p1->alias_p1);
driver_p1 = item_p1->driver_p1;
if (driver_p1 != 0 && alias_p1 != -1) {
if (ItemAliasTable_LookupSlotIndex_p1(
(u8_p1)ItemAlias_DestToSource_p1(alias_p1, 0)) < 0x44) {
dispatcher_p1 = driver_p1->itemDispatcher_p1;
((ItemDispatcher_p1 *)dispatcher_p1)->dispatch_p1(alias_p1, 0);
}
}
return 1;
}
Mtx44_GetTranslation_RowMajor_p1(
&jointPosition_p1, KartDriver_GetJointByIdx_p1(item_p1->driver_p1, 13));
Vec3_Subtract_DestFirst_p1(&item_p1->position_p1, &jointPosition_p1, &item_p1->velocity_p1);
Vec3_Scale_p1(&item_p1->position_p1, &item_p1->position_p1, *progress_p1);
item_p1->tetherAlpha_p1 = tetherScale_p1 * (lbl_806D5AB8_p1 - *progress_p1);
item_p1->yaw_p1 = BuildOrientationFromYaw_p1(item_p1->yaw_p1 + yawStep_p1);
item_p1->pitch_p1 = BuildOrientationFromYaw_p1(item_p1->pitch_p1 + pitchStep_p1);
return 0;
}
}

#pragma cplusplus off
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Item_OrbitAnchorKart.c (0x800d9340) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec_p2 {
float x_p2;
float y_p2;
float z_p2;
} Vec_p2;
extern unsigned char *DrawEffect_SpawnDirect_p2(void *callback_p2);
extern void DrawEffect_Free_p2(void *e_p2);
extern void VfxSlot_BindResource_p2(void *slot_p2, int res_p2);
extern void VfxSlot_BindResourceEx_p2(void *slot_p2, unsigned int res_p2, int flags_p2);
extern void VfxSlot_SetMatrixSourceEnabled_p2(void *slot_p2, int enabled_p2);
extern void VfxSlot_SetPositionFromVec_p2(void *slot_p2, const Vec_p2 *pos_p2);
extern void VfxSlot_SetRotationZ_p2(void *slot_p2, float angle_p2);
extern void VfxSlot_SetRotationXYZFromVec_p2(void *slot_p2, const Vec_p2 *rot_p2);
extern void VfxSlot_SetRotationXYZ_p2(void *slot_p2, float x_p2, float y_p2, float z_p2);
extern float BuildOrientationFromYaw_p2(float yaw_p2);
extern void Mtx_TransposeToMtx44_p2(float dst_p2[4][4], const void *src_p2);
extern void Matrix4_Identity_p2(float m_p2[4][4]);
extern void Matrix4_PreMultiplyTranslation_p2(float dst_p2[4][4], float src_p2[4][4], float x_p2, float y_p2, float z_p2);
extern void Matrix4_Multiply_p2(float a_p2[4][4], float b_p2[4][4], float out_p2[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose_p2(void *dst_p2, float src_p2[4][4]);
extern unsigned char FinalLapCoinJump_CheckActiveForObject_p2(void *driver_p2);
extern void VfxSlot_SetScaleUniform_p2(void *slot_p2, float scale_p2);
extern void *KartDriver_GetKartRootMtx_p2(void *driver_p2);
extern void Mtx44_GetTranslation_RowMajor_p2(Vec_p2 *out_p2, void *mtx_p2);
extern void Vec3_Copy_p2(Vec_p2 *dst_p2, const Vec_p2 *src_p2);
extern void Vec3_Add_DestFirst_p2(Vec_p2 *dst_p2, const Vec_p2 *a_p2, const Vec_p2 *b_p2);
extern void Vec3_Subtract_DestFirst_p2(Vec_p2 *dst_p2, const Vec_p2 *a_p2, const Vec_p2 *b_p2);
extern float Vec3_Magnitude_Wrapper_p2(const Vec_p2 *v_p2);
extern void Vec3_Scale_p2(Vec_p2 *dst_p2, const Vec_p2 *src_p2, float scale_p2);
extern float Rand_RangeFloat_p2(float lo_p2, float hi_p2);
extern void Vec2_RotateX_p2(Vec_p2 *out_p2, const Vec_p2 *in_p2, float angle_p2);
extern void Vec2_RotateY_p2(Vec_p2 *out_p2, const Vec_p2 *in_p2, float angle_p2);
extern void Vec2_RotateZ_p2(Vec_p2 *out_p2, const Vec_p2 *in_p2, float angle_p2);
extern void GetSpawnPosition_p2(Vec_p2 *out_p2, float x_p2, float y_p2, float z_p2);
extern void *KartDriver_GetJointByIdx_p2(void *driver_p2, int idx_p2);
static inline void DrawEffect_TickTimer_p2(unsigned int *t_p2)
{
if (*t_p2 != 0) {
(*t_p2)--;
}
}
extern const float lbl_806D5AB8_p2;
extern const float lbl_806D5AC8_p2;
extern const float lbl_806D5ACC_p2;
extern const float lbl_806D5AD8_p2;
extern const float lbl_806D5ADC_p2;
extern const float lbl_806D5AE0_p2;
extern const float lbl_806D5AE4_p2;
extern const float lbl_806D5AE8_p2;
extern float FAbs_FloatAsDouble_p2(float x_p2);
extern float Vec3_HorizontalMagnitude_p2(const Vec_p2 *v_p2);
extern void Vec3_ScaleXZ_p2(Vec_p2 *out_p2, const Vec_p2 *in_p2, float s_p2);
int Item_OrbitAnchorKart(unsigned char *self_p2, Vec_p2 *off_p2, void *keep_p2, float dYaw_p2, float dPitch_p2)
{
unsigned char *anchor_p2;
int lost_p2;
if (self_p2 == 0) {
return;
}
anchor_p2 = (unsigned char *)(*(unsigned char **)(self_p2 + (0x9C))) ;
if (anchor_p2 == 0 || off_p2 == 0) {
lost_p2 = 1;
} else {
Vec_p2 tmp_p2;
float inner_p2;
float outer_p2;
float target_p2;
float h_p2;
float len_p2;
Vec3_Copy_p2(&tmp_p2, (Vec_p2 *)(anchor_p2 + 0xA0));
h_p2 = lbl_806D5AD8_p2 * *(float *)(anchor_p2 + 0xC4);
{
unsigned int gainOfs_p2 = 0x10C;
inner_p2 = lbl_806D5ADC_p2 * *(float *)(anchor_p2 + 0xC4) * *(float *)(anchor_p2 + gainOfs_p2);
outer_p2 = lbl_806D5AE0_p2 * *(float *)(anchor_p2 + 0xC4) * *(float *)(anchor_p2 + gainOfs_p2);
}
if (FAbs_FloatAsDouble_p2(h_p2 - off_p2->y_p2) < lbl_806D5AB8_p2) {
off_p2->y_p2 = h_p2;
} else if (off_p2->y_p2 < h_p2) {
off_p2->y_p2 += lbl_806D5AB8_p2;
} else {
off_p2->y_p2 -= lbl_806D5AB8_p2;
}
target_p2 = inner_p2 + off_p2->y_p2 * ((outer_p2 - inner_p2) / h_p2);
len_p2 = Vec3_HorizontalMagnitude_p2(off_p2);
Vec3_ScaleXZ_p2(off_p2, off_p2, lbl_806D5AB8_p2 / len_p2);
if (FAbs_FloatAsDouble_p2(target_p2 - len_p2) < lbl_806D5ACC_p2) {
if (off_p2 && off_p2 && off_p2) {
}
} else if (len_p2 < target_p2) {
target_p2 = len_p2 + lbl_806D5ACC_p2;
} else {
target_p2 = len_p2 - lbl_806D5ACC_p2;
}
Vec3_ScaleXZ_p2(off_p2, off_p2, target_p2);
Vec2_RotateY_p2(off_p2, off_p2, lbl_806D5AE4_p2);
if ((int)*(unsigned char *)(anchor_p2 + 0xC8) == 2) {
lost_p2 = 1;
} else {
lost_p2 = 0;
}
}
if (lost_p2 || keep_p2 == 0) {
(*(float *)(self_p2 + (0x2C))) -= lbl_806D5AE8_p2;
if ((*(float *)(self_p2 + (0x2C))) < 0.0f) {
(*(float *)(self_p2 + (0x2C))) = 0.0f;
return 1;
}
}
Vec3_Add_DestFirst_p2(((Vec_p2 *)(self_p2 + (0xA0))) , (Vec_p2 *)((unsigned char *)(*(unsigned char **)(self_p2 + (0x9C))) + 0xA0), off_p2);
(*(float *)(self_p2 + (0xAC))) = BuildOrientationFromYaw_p2((*(float *)(self_p2 + (0xAC))) + dYaw_p2);
(*(float *)(self_p2 + (0xB0))) = BuildOrientationFromYaw_p2((*(float *)(self_p2 + (0xB0))) + dPitch_p2);
return 0;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemMotion.c (0x800d957c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p3 {
float x_p3;
float y_p3;
float z_p3;
} Vec3_p3;
typedef struct ItemMotionView_p3 {
char pad0_p3[8];
int alias_p3;
char padC_p3[0x94];
Vec3_p3 position_p3;
char padAC_p3[0xC];
Vec3_p3 velocity_p3;
float scale_p3;
char padC8_p3[0xA0];
unsigned int wallResponseMode_p3;
char pad16C_p3[0x18];
void *voiceDriver_p3;
} ItemMotionView_p3;
extern void *WarpDashMgr_GetInstance_p3(unsigned char side_p3);
extern int WarpZone_FindContaining_p3(void *manager_p3, float x_p3, float y_p3, float z_p3);
extern int WarpZone_FindContainingOBB_p3(void *manager_p3, float x_p3, float y_p3, float z_p3);
extern signed char ItemObject_GetGroundTypeAt_p3(Vec3_p3 *position_p3, float *groundY_p3, int mode_p3);
extern void Vec3_Add_DestFirst_p3(Vec3_p3 *out_p3, const Vec3_p3 *a_p3, const Vec3_p3 *b_p3);
extern void Vec3_Subtract_DestFirst_p3(Vec3_p3 *out_p3, const Vec3_p3 *a_p3, const Vec3_p3 *b_p3);
extern float Vec3_ToPitch_p3(const Vec3_p3 *v_p3);
extern float Vec3_Magnitude_Wrapper_p3(const Vec3_p3 *v_p3);
extern void Vec3_Scale_p3(Vec3_p3 *out_p3, const Vec3_p3 *in_p3, float scale_p3);
extern const float lbl_806D5AB8_p3;
extern const float lbl_806D5AC8_p3;
extern const float lbl_806D5AEC_p3;
int Item_AdvanceProjectileGravity(ItemMotionView_p3 *item_p3, float *height_p3,
float targetHeight_p3, float heightStep_p3,
float gravity_p3)
{
Vec3_p3 nextPosition_p3;
Vec3_p3 groundPosition_p3;
float groundY_p3;
void *manager_p3;
float pitch_p3;
float speed_p3;
float inverseLength_p3;
if (item_p3 == 0) {
goto null_item_p3;
}
manager_p3 = WarpDashMgr_GetInstance_p3(0);
if (WarpZone_FindContaining_p3(manager_p3, item_p3->position_p3.x_p3, item_p3->position_p3.y_p3,
item_p3->position_p3.z_p3) != -1) {
return 0;
}
if (WarpZone_FindContainingOBB_p3(manager_p3, item_p3->position_p3.x_p3, item_p3->position_p3.y_p3,
item_p3->position_p3.z_p3) != -1) {
return 0;
}
Vec3_Add_DestFirst_p3(&nextPosition_p3, &item_p3->position_p3, &item_p3->velocity_p3);
groundPosition_p3 = nextPosition_p3;
if (ItemObject_GetGroundTypeAt_p3(&groundPosition_p3, &groundY_p3, 0) != 0) {
if (*height_p3 < targetHeight_p3) {
*height_p3 += heightStep_p3;
if (targetHeight_p3 < *height_p3) {
*height_p3 = targetHeight_p3;
}
} else {
*height_p3 -= heightStep_p3;
if (*height_p3 < targetHeight_p3) {
*height_p3 = targetHeight_p3;
}
}
nextPosition_p3.y_p3 = groundY_p3 + *height_p3;
Vec3_Subtract_DestFirst_p3(&nextPosition_p3, &nextPosition_p3, &item_p3->position_p3);
pitch_p3 = Vec3_ToPitch_p3(&nextPosition_p3);
if (Vec3_ToPitch_p3(&item_p3->velocity_p3) < pitch_p3) {
item_p3->velocity_p3.y_p3 += gravity_p3;
if (lbl_806D5AC8_p3 < item_p3->velocity_p3.y_p3) {
item_p3->velocity_p3.y_p3 *= lbl_806D5AEC_p3;
}
} else {
speed_p3 = Vec3_Magnitude_Wrapper_p3(&item_p3->velocity_p3);
inverseLength_p3 = lbl_806D5AB8_p3 / Vec3_Magnitude_Wrapper_p3(&nextPosition_p3);
Vec3_Scale_p3(&item_p3->velocity_p3, &nextPosition_p3,
inverseLength_p3 * speed_p3);
}
return 1;
}
return 0;
null_item_p3:
return (int)item_p3;
}
int Item_AdvanceFallingDrop(ItemMotionView_p3 *item_p3, int *landed_p3, float *outGroundY_p3,
float clearance_p3)
{
Vec3_p3 groundPosition_p3;
float groundY_p3;
void *manager_p3;
float minimumY_p3;
if (item_p3 == 0) {
goto null_item_p3;
}
manager_p3 = WarpDashMgr_GetInstance_p3(0);
if (WarpZone_FindContaining_p3(manager_p3, item_p3->position_p3.x_p3, item_p3->position_p3.y_p3,
item_p3->position_p3.z_p3) != -1) {
return 0;
}
if (WarpZone_FindContainingOBB_p3(manager_p3, item_p3->position_p3.x_p3, item_p3->position_p3.y_p3,
item_p3->position_p3.z_p3) != -1) {
return 0;
}
groundPosition_p3 = item_p3->position_p3;
if (ItemObject_GetGroundTypeAt_p3(&groundPosition_p3, &groundY_p3, 0) != 0) {
if (item_p3->position_p3.y_p3 + item_p3->velocity_p3.y_p3 <
(minimumY_p3 = clearance_p3 * item_p3->scale_p3 + groundY_p3)) {
item_p3->position_p3.y_p3 = minimumY_p3;
if (landed_p3 != 0) {
*landed_p3 = 1;
}
} else {
if (landed_p3 != 0) {
*landed_p3 = 0;
}
}
if (outGroundY_p3 != 0) {
*outGroundY_p3 = groundY_p3;
}
return 1;
}
return 0;
null_item_p3:
return (int)item_p3;
}
int Item_AdvanceProjectileSimple(ItemMotionView_p3 *item_p3, float *height_p3,
float targetHeight_p3, float heightStep_p3)
{
Vec3_p3 nextPosition_p3;
Vec3_p3 groundPosition_p3;
float groundY_p3;
void *manager_p3;
float speed_p3;
float inverseLength_p3;
if (item_p3 == 0) {
return 0;
}
manager_p3 = WarpDashMgr_GetInstance_p3(0);
if (WarpZone_FindContaining_p3(manager_p3, item_p3->position_p3.x_p3, item_p3->position_p3.y_p3,
item_p3->position_p3.z_p3) != -1) {
return 0;
}
if (WarpZone_FindContainingOBB_p3(manager_p3, item_p3->position_p3.x_p3, item_p3->position_p3.y_p3,
item_p3->position_p3.z_p3) != -1) {
return 0;
}
Vec3_Add_DestFirst_p3(&nextPosition_p3, &item_p3->position_p3, &item_p3->velocity_p3);
groundPosition_p3 = nextPosition_p3;
if (ItemObject_GetGroundTypeAt_p3(&groundPosition_p3, &groundY_p3, 0) != 0) {
if (*height_p3 < targetHeight_p3) {
*height_p3 += heightStep_p3;
if (targetHeight_p3 < *height_p3) {
*height_p3 = targetHeight_p3;
}
} else {
*height_p3 -= heightStep_p3;
if (*height_p3 < targetHeight_p3) {
*height_p3 = targetHeight_p3;
}
}
nextPosition_p3.y_p3 = groundY_p3 + *height_p3;
Vec3_Subtract_DestFirst_p3(&nextPosition_p3, &nextPosition_p3, &item_p3->position_p3);
speed_p3 = Vec3_Magnitude_Wrapper_p3(&item_p3->velocity_p3);
inverseLength_p3 = lbl_806D5AB8_p3 / Vec3_Magnitude_Wrapper_p3(&nextPosition_p3);
Vec3_Scale_p3(&item_p3->velocity_p3, &nextPosition_p3,
inverseLength_p3 * speed_p3);
return 1;
}
return 0;
}
extern void SoundMgr_PlaySE_Positional_p3(unsigned int sound_p3, const Vec3_p3 *position_p3,
int mode_p3);
extern void DrawEffect_TrailDot_Spawn_p3(const Vec3_p3 *position_p3, const Vec3_p3 *velocity_p3,
signed char effect_p3, const Vec3_p3 *normal_p3);
extern void Vec3_OrthoProjectThenScaleByLen_p3(Vec3_p3 *out_p3, const Vec3_p3 *velocity_p3,
const Vec3_p3 *normal_p3);
extern float Vec3_ToYaw_p3(const Vec3_p3 *v_p3);
extern float BuildOrientationFromYaw_p3(float yaw_p3);
extern double FAbs_FloatAsDouble_p3(float value_p3);
extern void Vec2_RotateY_p3(Vec3_p3 *out_p3, const Vec3_p3 *in_p3, float angle_p3);
extern unsigned char ItemObject_RaycastWallStub_p3(Vec3_p3 *from_p3, Vec3_p3 *to_p3,
Vec3_p3 *hitPosition_p3, Vec3_p3 *normal_p3);
extern void Vec3_Copy_p3(Vec3_p3 *out_p3, const Vec3_p3 *in_p3);
extern int Voice_TryEnqueueAnnouncerByPhase_p3(void *driver_p3);
extern const float lbl_806D5AF0_p3;
extern const float lbl_806D5AF4_p3;
void Item_BounceOffWall(ItemMotionView_p3 *item_p3, const Vec3_p3 *normal_p3,
unsigned int sound_p3, signed char effect_p3,
float horizontalScale_p3, float verticalVelocity_p3)
{
Vec3_p3 soundPosition_p3;
Vec3_p3 effectPosition_p3;
Vec3_p3 effectVelocity_p3;
Vec3_p3 effectNormal_p3;
Vec3_p3 incomingVelocity_p3;
Vec3_p3 wallNormal_p3;
float wallYaw_p3;
float yawDifference_p3;
if (item_p3 == 0) {
return;
}
soundPosition_p3 = item_p3->position_p3;
SoundMgr_PlaySE_Positional_p3(sound_p3, &soundPosition_p3, 0);
effectNormal_p3 = *normal_p3;
effectVelocity_p3 = item_p3->velocity_p3;
effectPosition_p3 = item_p3->position_p3;
DrawEffect_TrailDot_Spawn_p3(&effectPosition_p3, &effectVelocity_p3, effect_p3,
&effectNormal_p3);
wallNormal_p3 = *normal_p3;
incomingVelocity_p3 = item_p3->velocity_p3;
Vec3_OrthoProjectThenScaleByLen_p3(&item_p3->velocity_p3, &incomingVelocity_p3,
&wallNormal_p3);
item_p3->velocity_p3.y_p3 = verticalVelocity_p3;
item_p3->velocity_p3.x_p3 *= horizontalScale_p3;
item_p3->velocity_p3.z_p3 *= horizontalScale_p3;
wallYaw_p3 = BuildOrientationFromYaw_p3(lbl_806D5AF0_p3 + Vec3_ToYaw_p3(normal_p3));
yawDifference_p3 = BuildOrientationFromYaw_p3(Vec3_ToYaw_p3(&item_p3->velocity_p3) - wallYaw_p3);
if (lbl_806D5AF4_p3 < FAbs_FloatAsDouble_p3(yawDifference_p3)) {
if (lbl_806D5AC8_p3 < yawDifference_p3) {
yawDifference_p3 = BuildOrientationFromYaw_p3(yawDifference_p3 - lbl_806D5AF4_p3);
} else {
yawDifference_p3 = BuildOrientationFromYaw_p3(lbl_806D5AF4_p3 + yawDifference_p3);
}
Vec2_RotateY_p3(&item_p3->velocity_p3, &item_p3->velocity_p3, -yawDifference_p3);
}
}
int Item_CheckWallCollision(ItemMotionView_p3 *item_p3, Vec3_p3 *outNormal_p3,
Vec3_p3 *outHitPosition_p3)
{
Vec3_p3 nextPosition_p3;
Vec3_p3 normal_p3;
Vec3_p3 hitPosition_p3;
Vec3_p3 rayFrom_p3;
Vec3_p3 rayTo_p3;
Vec3_p3 incomingVelocity_p3;
Vec3_p3 wallNormal_p3;
if (item_p3 == 0) {
return 0;
}
Vec3_Add_DestFirst_p3(&nextPosition_p3, &item_p3->position_p3, &item_p3->velocity_p3);
rayTo_p3 = nextPosition_p3;
rayFrom_p3 = item_p3->position_p3;
if (ItemObject_RaycastWallStub_p3(&rayFrom_p3, &rayTo_p3, &hitPosition_p3, &normal_p3) != 0) {
if (item_p3->wallResponseMode_p3 != 0) {
wallNormal_p3 = normal_p3;
incomingVelocity_p3 = item_p3->velocity_p3;
Vec3_OrthoProjectThenScaleByLen_p3(&item_p3->velocity_p3, &incomingVelocity_p3,
&wallNormal_p3);
return 0;
}
if (outNormal_p3 != 0) {
Vec3_Copy_p3(outNormal_p3, &normal_p3);
}
if (outHitPosition_p3 != 0) {
Vec3_Copy_p3(outHitPosition_p3, &hitPosition_p3);
}
if (item_p3->alias_p3 != 0x3E && item_p3->alias_p3 != 0x87 && item_p3->alias_p3 != 0x2F) {
Voice_TryEnqueueAnnouncerByPhase_p3(item_p3->voiceDriver_p3);
}
return 1;
}
return 0;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Item_DecayVelocityScalar.c (0x800d9d50) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
#pragma cplusplus off
extern const float lbl_806D5AF8_p4;
extern const float lbl_806D5AFC_p4;
void Item_DecayVelocityScalar(void *item_p4, float scalar_p4)
{
if (item_p4 != 0) {
float *velocity_p4 = (float *)((char *)item_p4 + 0xC4);
*velocity_p4 = lbl_806D5AF8_p4 * *velocity_p4 + lbl_806D5AFC_p4 * scalar_p4;
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemHoming.c (0x800d9d74) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus off
typedef struct Vec3_p5 {
float x_p5;
float y_p5;
float z_p5;
} Vec3_p5;
typedef struct Float3_p5 {
float value_p5[3];
} Float3_p5;
typedef struct ItemHomingView_p5 {
char pad0_p5[0xA0];
Vec3_p5 position_p5;
char padAC_p5[0xC];
Vec3_p5 velocity_p5;
char padC4_p5[0xA4];
void *targetDriver_p5;
char pad16C_p5[0x18];
void *ownerDriver_p5;
} ItemHomingView_p5;
typedef struct RaceSlotView_p5 {
int type_p5;
char pad4_p5[0xB0];
void *driver_p5;
} RaceSlotView_p5;
extern float Vec3_ToYaw_p5(const Vec3_p5 *v_p5);
extern void *KartDriver_GetKartRootMtx_p5(void *driver_p5);
extern void Mtx44_GetTranslation_RowMajor_p5(Vec3_p5 *out_p5, const void *matrix_p5);
extern float Vec3_HorizontalYawTo_p5(const Vec3_p5 *from_p5, const Vec3_p5 *to_p5);
extern void GetSpawnPosition_p5(Vec3_p5 *out_p5, float x_p5, float y_p5, float z_p5);
extern void Vec2_RotateY_p5(Vec3_p5 *out_p5, const Vec3_p5 *in_p5, float yaw_p5);
extern void Vec3_Add_DestFirst_p5(Vec3_p5 *out_p5, const Vec3_p5 *a_p5, const Vec3_p5 *b_p5);
extern unsigned char ItemObject_RaycastWallStub_p5(Vec3_p5 *from_p5, Vec3_p5 *to_p5,
Vec3_p5 *hit_p5, Vec3_p5 *normal_p5);
extern float BuildOrientationFromYaw_p5(float yaw_p5);
extern void *GetRaceContextPtr_p5(void);
extern RaceSlotView_p5 *RaceContextSlot_GetIfAlive_p5(void *context_p5, int index_p5);
extern double FAbs_FloatAsDouble_p5(float value_p5);
extern float Vec3_HorizontalDistance_p5(const Vec3_p5 *a_p5, const Vec3_p5 *b_p5);
extern Float3_p5 Item_HomingScanAndSteer_rodata_8032DDC4_p5[];
extern Float3_p5 Item_HomingScanAndSteer_rodata_8032DDD0_p5[];
extern const float lbl_806D5AC4_p5;
extern float lbl_806D5AC8_p5;
extern const float lbl_806D5B00_p5;
extern const float lbl_806D5B04_p5;
extern const float lbl_806D5B08_p5;
extern const float lbl_806D5B0C_p5;
extern const float lbl_806D5B10_p5;
extern const float lbl_806D5B14_p5;
static inline float ItemHoming_GetTargetYaw_p5(const Vec3_p5 *origin_p5, void *driver_p5)
{
Vec3_p5 targetPosition_p5;
Mtx44_GetTranslation_RowMajor_p5(&targetPosition_p5,
KartDriver_GetKartRootMtx_p5(driver_p5));
return Vec3_HorizontalYawTo_p5(origin_p5, &targetPosition_p5);
}
static inline void *ItemHoming_FindTarget_p5(Vec3_p5 *scanOrigin_p5, void *owner_p5, float currentYaw_p5)
{
void *bestDriver_p5;
int index_p5;
void *driver_p5;
double bestAngle_p5;
double angle_p5;
Vec3_p5 candidatePosition_p5;
bestDriver_p5 = 0;
index_p5 = 0;
for (; index_p5 < 128; index_p5++) {
RaceSlotView_p5 *slot_p5 = RaceContextSlot_GetIfAlive_p5(GetRaceContextPtr_p5(), index_p5);
if (slot_p5 != 0 && ((unsigned int)slot_p5->type_p5 <= 3 || slot_p5->type_p5 == 6)) {
driver_p5 = slot_p5->driver_p5;
if (owner_p5 == 0 || owner_p5 != driver_p5) {
float distance_p5;
Mtx44_GetTranslation_RowMajor_p5(&candidatePosition_p5,
KartDriver_GetKartRootMtx_p5(driver_p5));
angle_p5 = FAbs_FloatAsDouble_p5(BuildOrientationFromYaw_p5(
Vec3_HorizontalYawTo_p5(scanOrigin_p5, &candidatePosition_p5) - currentYaw_p5));
distance_p5 = Vec3_HorizontalDistance_p5(scanOrigin_p5, &candidatePosition_p5);
if (angle_p5 < lbl_806D5B00_p5 && distance_p5 < lbl_806D5B04_p5 &&
(bestDriver_p5 == 0 || angle_p5 < bestAngle_p5)) {
bestDriver_p5 = driver_p5;
bestAngle_p5 = angle_p5;
}
}
}
}
return bestDriver_p5;
}
void Item_HomingScanAndSteer(ItemHomingView_p5 *item_p5, float *yaw_p5, int scanEnabled_p5)
{
Vec3_p5 origin_p5;
Vec3_p5 avoidTo_p5;
Vec3_p5 avoidFrom_p5;
Vec3_p5 scanOrigin_p5;
Vec3_p5 directTo_p5;
Vec3_p5 directFrom_p5;
Float3_p5 turnFactors_p5;
Float3_p5 probeDistances_p5;
Vec3_p5 avoidNormal_p5;
Vec3_p5 avoidHit_p5;
Vec3_p5 avoidProbe_p5;
Vec3_p5 directNormal_p5;
Vec3_p5 directHit_p5;
Vec3_p5 directProbe_p5;
float currentYaw_p5;
float adjustment_p5;
if (item_p5 == 0) {
return;
}
if (yaw_p5 != 0) {
currentYaw_p5 = *yaw_p5;
} else {
currentYaw_p5 = Vec3_ToYaw_p5(&item_p5->velocity_p5);
}
origin_p5 = item_p5->position_p5;
if (item_p5->targetDriver_p5 != 0) {
{
float targetYaw_p5 = ItemHoming_GetTargetYaw_p5(&origin_p5, item_p5->targetDriver_p5);
GetSpawnPosition_p5(&directProbe_p5, lbl_806D5AC8_p5, lbl_806D5AC8_p5, lbl_806D5AC4_p5);
Vec2_RotateY_p5(&directProbe_p5, &directProbe_p5, targetYaw_p5);
Vec3_Add_DestFirst_p5(&directProbe_p5, &origin_p5, &directProbe_p5);
directTo_p5 = directProbe_p5;
directFrom_p5 = origin_p5;
if (ItemObject_RaycastWallStub_p5(&directFrom_p5, &directTo_p5,
&directHit_p5, &directNormal_p5) == 0) {
adjustment_p5 = BuildOrientationFromYaw_p5(targetYaw_p5 - currentYaw_p5);
goto steer_p5;
}
}
} else if (scanEnabled_p5 != 0) {
scanOrigin_p5 = origin_p5;
item_p5->targetDriver_p5 = ItemHoming_FindTarget_p5(&scanOrigin_p5, item_p5->ownerDriver_p5, currentYaw_p5);
}
if (item_p5->targetDriver_p5 != 0) {
int index_p5;
float *probeDistance_p5;
float *turnFactor_p5;
probeDistance_p5 = probeDistances_p5.value_p5;
turnFactor_p5 = turnFactors_p5.value_p5;
for (index_p5 = 0; index_p5 < 3; index_p5++, probeDistance_p5++, turnFactor_p5++) {
probeDistances_p5 = Item_HomingScanAndSteer_rodata_8032DDC4_p5[0];
turnFactors_p5 = Item_HomingScanAndSteer_rodata_8032DDD0_p5[0];
GetSpawnPosition_p5(&avoidProbe_p5, lbl_806D5AC8_p5, lbl_806D5AC8_p5,
*probeDistance_p5);
Vec2_RotateY_p5(&avoidProbe_p5, &avoidProbe_p5, BuildOrientationFromYaw_p5(
lbl_806D5B08_p5 * (lbl_806D5B0C_p5 * *turnFactor_p5) + currentYaw_p5));
Vec3_Add_DestFirst_p5(&avoidProbe_p5, &origin_p5, &avoidProbe_p5);
avoidTo_p5 = avoidProbe_p5;
avoidFrom_p5 = origin_p5;
if (ItemObject_RaycastWallStub_p5(&avoidFrom_p5, &avoidTo_p5,
&avoidHit_p5, &avoidNormal_p5) != 0) {
float relativeYaw_p5;
currentYaw_p5 -= Vec3_ToYaw_p5(&avoidNormal_p5);
relativeYaw_p5 = BuildOrientationFromYaw_p5(currentYaw_p5);
if (lbl_806D5AC8_p5 < BuildOrientationFromYaw_p5(currentYaw_p5)) {
adjustment_p5 = BuildOrientationFromYaw_p5(lbl_806D5B10_p5 - relativeYaw_p5);
} else {
adjustment_p5 = BuildOrientationFromYaw_p5(lbl_806D5B14_p5 - relativeYaw_p5);
}
goto steer_p5;
}
}
}
adjustment_p5 = lbl_806D5AC8_p5;
steer_p5:
if (adjustment_p5 != lbl_806D5AC8_p5) {
Vec2_RotateY_p5(&item_p5->velocity_p5, &item_p5->velocity_p5, adjustment_p5);
if (yaw_p5 != 0) {
*yaw_p5 = Vec3_ToYaw_p5(&item_p5->velocity_p5);
}
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemAcceleration.c (0x800da118) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p6 {
float x_p6;
float y_p6;
float z_p6;
} Vec3_p6;
typedef struct ItemAccelerationView_p6 {
char pad0_p6[0xB0];
float yaw_p6;
char padB4_p6[4];
Vec3_p6 velocity_p6;
} ItemAccelerationView_p6;
extern float Vec3_Magnitude_Wrapper_p6(const Vec3_p6 *v_p6);
extern void Vec3_Scale_p6(Vec3_p6 *out_p6, const Vec3_p6 *in_p6, float scale_p6);
extern void GetSpawnPosition_p6(Vec3_p6 *out_p6, float x_p6, float y_p6, float z_p6);
extern void Vec2_RotateY_p6(Vec3_p6 *out_p6, const Vec3_p6 *in_p6, float yaw_p6);
extern const float lbl_806D5AB8_p6;
extern const float lbl_806D5AC8_p6;
void Item_AccelClampVelocity(ItemAccelerationView_p6 *item_p6, float maxSpeed_p6,
float increment_p6)
{
float speed_p6;
float nextSpeed_p6;
float inverseSpeed_p6;
if (item_p6 == 0) {
return;
}
speed_p6 = Vec3_Magnitude_Wrapper_p6(&item_p6->velocity_p6);
nextSpeed_p6 = speed_p6 + increment_p6;
if (maxSpeed_p6 < nextSpeed_p6) {
nextSpeed_p6 = maxSpeed_p6;
}
if (lbl_806D5AC8_p6 < nextSpeed_p6) {
if (lbl_806D5AC8_p6 < speed_p6) {
inverseSpeed_p6 = lbl_806D5AB8_p6 / speed_p6;
Vec3_Scale_p6(&item_p6->velocity_p6, &item_p6->velocity_p6,
inverseSpeed_p6 * nextSpeed_p6);
} else {
GetSpawnPosition_p6(&item_p6->velocity_p6, lbl_806D5AC8_p6, lbl_806D5AC8_p6,
nextSpeed_p6);
Vec2_RotateY_p6(&item_p6->velocity_p6, &item_p6->velocity_p6, item_p6->yaw_p6);
}
} else {
GetSpawnPosition_p6(&item_p6->velocity_p6, lbl_806D5AC8_p6, lbl_806D5AC8_p6,
lbl_806D5AC8_p6);
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemLaunch.c (0x800da1e4) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p7 {
float x_p7;
float y_p7;
float z_p7;
} Vec3_p7;
typedef struct ItemLaunchView_p7 {
unsigned char pad00_p7[0x2C];
float launchScalar_p7;
unsigned char pad30_p7[0x70];
Vec3_p7 position_p7;
unsigned char padAC_p7[4];
float yaw_p7;
unsigned char padB4_p7[4];
Vec3_p7 velocity_p7;
unsigned char padC4_p7[0xC0];
void *kart_p7;
unsigned char pad188_p7[8];
Vec3_p7 direction_p7;
} ItemLaunchView_p7;
extern const float lbl_806D5AB8_p7, lbl_806D5AC8_p7, lbl_806D5B18_p7;
extern float Vec3_ToYaw_p7(const Vec3_p7 *v_p7);
extern float Vec3_Magnitude_Wrapper_p7(const Vec3_p7 *v_p7);
extern void Vec3_Scale_p7(Vec3_p7 *out_p7, const Vec3_p7 *in_p7, float scale_p7);
extern void GetSpawnPosition_p7(Vec3_p7 *out_p7, float x_p7, float y_p7, float z_p7);
extern void Vec2_RotateY_p7(Vec3_p7 *out_p7, const Vec3_p7 *in_p7, float angle_p7);
extern void Vec2_RotateX_p7(Vec3_p7 *out_p7, const Vec3_p7 *in_p7, float angle_p7);
extern void Vec3_Subtract_DestFirst_p7(Vec3_p7 *out_p7, const Vec3_p7 *a_p7, const Vec3_p7 *b_p7);
extern void Vec3_Add_DestFirst_p7(Vec3_p7 *out_p7, const Vec3_p7 *a_p7, const Vec3_p7 *b_p7);
extern signed char ItemObject_GetGroundTypeAt_p7(Vec3_p7 position_p7, float *height_p7, int mode_p7);
extern const float *KartDriver_GetJointByIdx_p7(void *kart_p7, int index_p7);
extern const float *KartDriver_GetKartRootMtx_p7(void *kart_p7);
extern void Mtx44_GetTranslation_RowMajor_p7(Vec3_p7 *out_p7, const float *matrix_p7);
extern void Vec3_Copy_p7(Vec3_p7 *out_p7, const Vec3_p7 *in_p7);
extern void Mtx_TransposeToMtx44_p7(float *out_p7, const float *in_p7);
extern void Mtx44_Inverse_GaussJordan_p7(float *out_p7, const float *in_p7);
extern void Mtx44_TransformVec3_p7(Vec3_p7 *out_p7, const float *matrix_p7, const Vec3_p7 *in_p7);
static inline void BendLaunchVelocity_p7(Vec3_p7 *velocity_p7, Vec3_p7 position_p7,
float yaw_p7, float length_p7, float bend_p7)
{
Vec3_p7 probe_p7;
float heightA_p7, heightB_p7;
GetSpawnPosition_p7(velocity_p7, lbl_806D5AC8_p7, lbl_806D5AC8_p7, length_p7);
Vec2_RotateY_p7(velocity_p7, velocity_p7, yaw_p7);
if (ItemObject_GetGroundTypeAt_p7(position_p7, &heightA_p7, 0) != 0) {
GetSpawnPosition_p7(&probe_p7, lbl_806D5AC8_p7, lbl_806D5AC8_p7, lbl_806D5B18_p7);
Vec2_RotateY_p7(&probe_p7, &probe_p7, yaw_p7);
Vec3_Add_DestFirst_p7(&probe_p7, &position_p7, &probe_p7);
if (ItemObject_GetGroundTypeAt_p7(probe_p7, &heightB_p7, 0) != 0) {
float reciprocal_p7;
heightA_p7 = position_p7.y_p7 - heightA_p7;
probe_p7.y_p7 = heightB_p7 + heightA_p7;
Vec3_Subtract_DestFirst_p7(velocity_p7, &probe_p7, &position_p7);
reciprocal_p7 = lbl_806D5AB8_p7 / Vec3_Magnitude_Wrapper_p7(velocity_p7);
Vec3_Scale_p7(velocity_p7, velocity_p7, length_p7 * reciprocal_p7);
}
}
heightA_p7 = Vec3_ToYaw_p7(velocity_p7);
Vec2_RotateY_p7(velocity_p7, velocity_p7, -heightA_p7);
Vec2_RotateX_p7(velocity_p7, velocity_p7, bend_p7);
Vec2_RotateY_p7(velocity_p7, velocity_p7, heightA_p7);
}
static inline void ClampLaunchPosition_p7(ItemLaunchView_p7 *self_p7, void *kart_p7, Vec3_p7 position_p7,
float *matrix_p7, float *inverse_p7)
{
Vec3_p7 localPosition_p7;
Vec3_p7 transformCopy1_p7;
Vec3_p7 transformCopy2_p7;
Vec3_Copy_p7(&localPosition_p7, &position_p7);
Mtx_TransposeToMtx44_p7(matrix_p7, KartDriver_GetKartRootMtx_p7(kart_p7));
Mtx44_Inverse_GaussJordan_p7(inverse_p7, matrix_p7);
transformCopy1_p7 = localPosition_p7;
Mtx44_TransformVec3_p7(&localPosition_p7, inverse_p7, &transformCopy1_p7);
localPosition_p7.x_p7 = lbl_806D5AC8_p7;
transformCopy2_p7 = localPosition_p7;
Mtx44_TransformVec3_p7(&self_p7->position_p7, matrix_p7, &transformCopy2_p7);
}
void Item_InitLaunchFromKart(ItemLaunchView_p7 *self_p7, const Vec3_p7 *origin_p7,
float distance_p7, float bend_p7)
{
float inverse_p7[16];
float matrix_p7[16];
Vec3_p7 jointRelative_p7;
if (self_p7 != 0) {
self_p7->launchScalar_p7 = lbl_806D5AB8_p7;
self_p7->yaw_p7 = Vec3_ToYaw_p7(&self_p7->direction_p7);
if (origin_p7 != 0) {
Mtx44_GetTranslation_RowMajor_p7(&jointRelative_p7,
KartDriver_GetJointByIdx_p7(self_p7->kart_p7, 12));
Vec3_Subtract_DestFirst_p7(&jointRelative_p7, &jointRelative_p7, origin_p7);
Vec2_RotateY_p7(&jointRelative_p7, &jointRelative_p7, -self_p7->yaw_p7);
if (jointRelative_p7.z_p7 < 0.0f)
jointRelative_p7.z_p7 = 0.0f;
BendLaunchVelocity_p7(&self_p7->velocity_p7, self_p7->position_p7, self_p7->yaw_p7,
distance_p7 + jointRelative_p7.z_p7, bend_p7);
} else {
BendLaunchVelocity_p7(&self_p7->velocity_p7, self_p7->position_p7, self_p7->yaw_p7,
distance_p7, bend_p7);
}
{
void *kart_p7 = self_p7->kart_p7;
ClampLaunchPosition_p7(self_p7, kart_p7, self_p7->position_p7, matrix_p7, inverse_p7);
}
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemFlyingRender.c (0x800da63c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p8 {
float x_p8;
float y_p8;
float z_p8;
} Vec3_p8;
typedef float Matrix4_p8[4][4];
typedef float Matrix3x4_p8[3][4];
typedef struct ItemFlyingRenderView_p8 {
char pad0_p8[0x2C];
float renderBlend_p8;
char pad30_p8[0x18];
Matrix3x4_p8 renderMatrix_p8;
char pad78_p8[0x28];
Vec3_p8 position_p8;
char padAC_p8[0x18];
float scale_p8;
char padC8_p8[0xBC];
void *driver_p8;
} ItemFlyingRenderView_p8;
extern void GabyouItem_BuildOrUpdateAttachTransform_p8(Matrix4_p8 out_p8,
void *attachment_p8,
void *driver_p8);
extern void Matrix4_Identity_p8(Matrix4_p8 out_p8);
extern void Mtx44_Scale_Uniform_p8(Matrix4_p8 out_p8, const Matrix4_p8 in_p8, float scale_p8);
extern void Matrix4_PreMultiplyRotY_p8(Matrix4_p8 out_p8, const Matrix4_p8 in_p8, float yaw_p8);
extern void Matrix4_PreMultiplyTranslation_p8(Matrix4_p8 out_p8, const Matrix4_p8 in_p8,
float x_p8, float y_p8, float z_p8);
extern void Matrix4_Multiply_p8(Matrix4_p8 out_p8, const Matrix4_p8 a_p8, const Matrix4_p8 b_p8);
extern void DbgScene_CopyMatrix3x4Transpose_p8(Matrix3x4_p8 out_p8, const Matrix4_p8 in_p8);
extern void Mtx44_GetTranslation_RowMajor_p8(Vec3_p8 *out_p8, const Matrix3x4_p8 in_p8);
extern const float lbl_806D5AB8_p8;
extern const float lbl_806D5AC8_p8;
extern const float lbl_806D5AFC_p8;
void Item_RenderFlyingFromKart(ItemFlyingRenderView_p8 *item_p8, void *attachment_p8,
int mode_p8, float height_p8, float yaw_p8, float scale_p8)
{
Matrix4_p8 attachmentTransform_p8;
Matrix4_p8 localTransform_p8;
if (item_p8 == 0) {
return;
}
switch (mode_p8) {
case 0:
break;
case 1:
item_p8->renderBlend_p8 += lbl_806D5AFC_p8;
if (1.0f < item_p8->renderBlend_p8) {
item_p8->renderBlend_p8 = 1.0f;
}
break;
}
item_p8->scale_p8 = scale_p8;
GabyouItem_BuildOrUpdateAttachTransform_p8(attachmentTransform_p8, attachment_p8,
item_p8->driver_p8);
Matrix4_Identity_p8(localTransform_p8);
Mtx44_Scale_Uniform_p8(localTransform_p8, localTransform_p8, item_p8->scale_p8);
Matrix4_PreMultiplyRotY_p8(localTransform_p8, localTransform_p8, yaw_p8);
Matrix4_PreMultiplyTranslation_p8(localTransform_p8, localTransform_p8,
lbl_806D5AC8_p8, height_p8 * item_p8->scale_p8,
lbl_806D5AC8_p8);
Matrix4_Multiply_p8(attachmentTransform_p8, localTransform_p8, attachmentTransform_p8);
DbgScene_CopyMatrix3x4Transpose_p8(item_p8->renderMatrix_p8, attachmentTransform_p8);
Mtx44_GetTranslation_RowMajor_p8(&item_p8->position_p8, item_p8->renderMatrix_p8);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemCharacterRender.c (0x800da740) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
#pragma cats off
#pragma warn_notinlined off
#pragma cplusplus off
typedef struct Vec3_p9 {
float x_p9;
float y_p9;
float z_p9;
} Vec3_p9;
typedef float Matrix3x4_p9[3][4];
typedef struct KartDriverCharacterView_p9 {
char pad0_p9[0x1F8];
unsigned int characterId_p9;
} KartDriverCharacterView_p9;
typedef struct ItemRenderStateView_p9 {
char pad0_p9[0x18];
float blend_p9;
char pad1C_p9[0x18];
Matrix3x4_p9 matrix_p9;
} ItemRenderStateView_p9;
typedef struct ItemCharacterRenderView_p9 {
char pad0_p9[0x14];
ItemRenderStateView_p9 render_p9;
char pad78_p9[0x28];
Vec3_p9 position_p9;
char padAC_p9[0x18];
float scale_p9;
char padC8_p9[0xBC];
KartDriverCharacterView_p9 *driver_p9;
} ItemCharacterRenderView_p9;
extern void KartDriver_BuildJoint12EulerTransform_p9(ItemRenderStateView_p9 *render_p9,
KartDriverCharacterView_p9 *driver_p9, const Vec3_p9 *offset_p9, const Vec3_p9 *euler_p9,
float scale_p9);
extern void Mtx44_GetTranslation_RowMajor_p9(Vec3_p9 *out_p9, const Matrix3x4_p9 matrix_p9);
extern const float lbl_806D5AB8_p9;
extern const float lbl_806D5AC8_p9;
extern const float lbl_806D5AEC_p9;
extern const float lbl_806D5AFC_p9;
void Item_RenderCharacterScaledFromJoint12(ItemCharacterRenderView_p9 *item_p9,
Vec3_p9 offset_p9, Vec3_p9 euler_p9, int mode_p9, float scale_p9)
{
Vec3_p9 offsetCopy_p9;
Vec3_p9 eulerCopy_p9;
float characterScale_p9;
if (item_p9 == 0) {
return;
}
switch (mode_p9) {
case 0:
break;
case 1:
item_p9->render_p9.blend_p9 += lbl_806D5AFC_p9;
if (1.0f < item_p9->render_p9.blend_p9) {
item_p9->render_p9.blend_p9 = 1.0f;
}
break;
}
switch (item_p9->driver_p9->characterId_p9) {
case 0: characterScale_p9 = lbl_806D5AB8_p9; break;
case 1: characterScale_p9 = lbl_806D5AB8_p9; break;
case 2: characterScale_p9 = lbl_806D5AB8_p9; break;
case 3: characterScale_p9 = lbl_806D5AB8_p9; break;
case 4: characterScale_p9 = lbl_806D5AB8_p9; break;
case 5: characterScale_p9 = lbl_806D5AEC_p9; break;
case 6: characterScale_p9 = lbl_806D5AB8_p9; break;
case 7: characterScale_p9 = lbl_806D5AB8_p9; break;
case 8: characterScale_p9 = lbl_806D5AB8_p9; break;
case 9: characterScale_p9 = lbl_806D5AB8_p9; break;
case 10: characterScale_p9 = lbl_806D5AB8_p9; break;
case 11: characterScale_p9 = lbl_806D5AB8_p9; break;
case 12: characterScale_p9 = lbl_806D5AB8_p9; break;
default: characterScale_p9 = lbl_806D5AC8_p9; break;
}
item_p9->scale_p9 = scale_p9 * characterScale_p9;
eulerCopy_p9 = euler_p9;
offsetCopy_p9 = offset_p9;
KartDriver_BuildJoint12EulerTransform_p9(&item_p9->render_p9, item_p9->driver_p9,
&offsetCopy_p9, &eulerCopy_p9, item_p9->scale_p9);
Mtx44_GetTranslation_RowMajor_p9(&item_p9->position_p9, item_p9->render_p9.matrix_p9);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemHandheldRender.c (0x800da890) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p10 {
float x_p10;
float y_p10;
float z_p10;
} Vec3_p10;
typedef float Matrix4_p10[4][4];
typedef float Matrix3x4_p10[3][4];
typedef struct KartDriverCharacterView_p10 {
char pad0_p10[0x1F8];
unsigned int characterId_p10;
} KartDriverCharacterView_p10;
typedef struct ItemHandheldRenderView_p10 {
char pad0_p10[0x2C];
float blend_p10;
char pad30_p10[0x18];
Matrix3x4_p10 matrix_p10;
char pad78_p10[0x28];
Vec3_p10 position_p10;
char padAC_p10[0x18];
float scale_p10;
char padC8_p10[0xBC];
KartDriverCharacterView_p10 *driver_p10;
} ItemHandheldRenderView_p10;
extern Matrix3x4_p10 *KartDriver_GetKartRootMtx_p10(KartDriverCharacterView_p10 *);
extern Matrix3x4_p10 *KartDriver_GetJointByIdx_p10(KartDriverCharacterView_p10 *, int);
extern void Mtx_TransposeToMtx44_p10(Matrix4_p10 out_p10, const Matrix3x4_p10 in_p10);
extern void Mtx44_GetTranslation_ColMajor_p10(Vec3_p10 *, const Matrix4_p10);
extern void Mtx44_GetTranslation_RowMajor_p10(Vec3_p10 *, const Matrix3x4_p10);
extern void Matrix4_Copy_p10(Matrix4_p10 out_p10, const Matrix4_p10 in_p10);
extern void Matrix4_PreMultiplyTranslation_p10(Matrix4_p10 out_p10, const Matrix4_p10 in_p10,
float x_p10, float y_p10, float z_p10);
extern void Mtx44_Translate_p10(Matrix4_p10 out_p10, const Matrix4_p10 in_p10, const Vec3_p10 *);
extern void Matrix4_Identity_p10(Matrix4_p10);
extern void Matrix4_PreMultiplyRotX_p10(Matrix4_p10 out_p10, const Matrix4_p10 in_p10, float);
extern void Matrix4_PreMultiplyRotZ_p10(Matrix4_p10 out_p10, const Matrix4_p10 in_p10, float);
extern void Matrix4_PreMultiplyRotY_p10(Matrix4_p10 out_p10, const Matrix4_p10 in_p10, float);
extern void Matrix4_Multiply_p10(Matrix4_p10 out_p10, const Matrix4_p10 a_p10, const Matrix4_p10 b_p10);
extern void Mtx44_Scale_Uniform_p10(Matrix4_p10 out_p10, const Matrix4_p10 in_p10, float);
extern void DbgScene_CopyMatrix3x4Transpose_p10(Matrix3x4_p10 out_p10, const Matrix4_p10 in_p10);
extern const float lbl_806D5AB8_p10;
extern const float lbl_806D5AC8_p10;
extern const float lbl_806D5ACC_p10;
extern const float lbl_806D5ADC_p10;
extern const float lbl_806D5AEC_p10;
extern const float lbl_806D5AFC_p10;
extern const float lbl_806D5B1C_p10;
extern const float lbl_806D5B20_p10;
void Item_RenderHandheldByCharacter(ItemHandheldRenderView_p10 *item_p10,
const Vec3_p10 *offset_p10, const Vec3_p10 *rotation_p10,
int mode_p10, float baseScale_p10)
{
Matrix4_p10 root_p10;
Matrix4_p10 work_p10;
Matrix4_p10 local_p10;
Vec3_p10 rootPosition_p10;
Vec3_p10 jointPosition_p10;
Vec3_p10 translation_p10;
float characterScale_p10;
float height_p10;
float renderScale_p10;
float blendLimit_p10;
float blendValue_p10;
float scale_p10;
if (item_p10 == 0) return;
switch (item_p10->driver_p10->characterId_p10) {
case 0: characterScale_p10 = lbl_806D5AB8_p10; break;
case 1: characterScale_p10 = lbl_806D5AB8_p10; break;
case 2: characterScale_p10 = lbl_806D5AB8_p10; break;
case 3: characterScale_p10 = lbl_806D5AB8_p10; break;
case 4: characterScale_p10 = lbl_806D5AB8_p10; break;
case 5: characterScale_p10 = lbl_806D5AEC_p10; break;
case 6: characterScale_p10 = lbl_806D5AB8_p10; break;
case 7: characterScale_p10 = lbl_806D5AB8_p10; break;
case 8: characterScale_p10 = lbl_806D5AB8_p10; break;
case 9: characterScale_p10 = lbl_806D5AB8_p10; break;
case 10: characterScale_p10 = lbl_806D5AB8_p10; break;
case 11: characterScale_p10 = lbl_806D5AB8_p10; break;
case 12: characterScale_p10 = lbl_806D5AB8_p10; break;
default: characterScale_p10 = lbl_806D5AC8_p10; break;
}
scale_p10 = baseScale_p10 * characterScale_p10;
switch (mode_p10) {
case 0: item_p10->scale_p10 = scale_p10; break;
case 1:
blendValue_p10 = item_p10->blend_p10;
blendLimit_p10 = lbl_806D5AB8_p10;
if (lbl_806D5ACC_p10 && lbl_806D5ACC_p10 && lbl_806D5ACC_p10) {
}
item_p10->blend_p10 = blendValue_p10 + lbl_806D5AFC_p10;
if (blendLimit_p10 < item_p10->blend_p10) item_p10->blend_p10 = blendLimit_p10;
item_p10->scale_p10 = scale_p10;
break;
case 2:
item_p10->scale_p10 += scale_p10 / lbl_806D5ADC_p10;
if (scale_p10 < item_p10->scale_p10) item_p10->scale_p10 = scale_p10;
break;
}
Mtx_TransposeToMtx44_p10(root_p10, *KartDriver_GetKartRootMtx_p10(item_p10->driver_p10));
Mtx44_GetTranslation_ColMajor_p10(&rootPosition_p10, root_p10);
Mtx44_GetTranslation_RowMajor_p10(&jointPosition_p10,
*KartDriver_GetJointByIdx_p10(item_p10->driver_p10, 12));
Matrix4_Copy_p10(work_p10, root_p10);
Matrix4_PreMultiplyTranslation_p10(work_p10, work_p10,
-rootPosition_p10.x_p10, -rootPosition_p10.y_p10, -rootPosition_p10.z_p10);
translation_p10 = jointPosition_p10;
Mtx44_Translate_p10(work_p10, work_p10, &translation_p10);
Matrix4_Identity_p10(local_p10);
Matrix4_PreMultiplyRotX_p10(local_p10, local_p10, rotation_p10->x_p10);
Matrix4_PreMultiplyRotZ_p10(local_p10, local_p10, rotation_p10->z_p10);
Matrix4_PreMultiplyRotY_p10(local_p10, local_p10, rotation_p10->y_p10);
switch (item_p10->driver_p10->characterId_p10) {
case 0: height_p10 = lbl_806D5ACC_p10; break;
case 1: height_p10 = lbl_806D5ACC_p10; break;
case 2: height_p10 = lbl_806D5ACC_p10; break;
case 3: height_p10 = lbl_806D5B1C_p10; break;
case 4: height_p10 = lbl_806D5B1C_p10; break;
case 5: height_p10 = lbl_806D5B1C_p10; break;
case 6: height_p10 = lbl_806D5ACC_p10; break;
case 7: height_p10 = lbl_806D5B20_p10; break;
case 8: height_p10 = lbl_806D5ACC_p10; break;
case 9: height_p10 = lbl_806D5ACC_p10; break;
case 10: height_p10 = lbl_806D5ACC_p10; break;
case 11: height_p10 = lbl_806D5ACC_p10; break;
case 12: height_p10 = lbl_806D5ACC_p10; break;
default: height_p10 = lbl_806D5AC8_p10; break;
}
renderScale_p10 = item_p10->scale_p10;
Matrix4_PreMultiplyTranslation_p10(local_p10, local_p10,
offset_p10->x_p10 * renderScale_p10, offset_p10->y_p10 * renderScale_p10 + height_p10,
offset_p10->z_p10 * renderScale_p10);
Matrix4_Multiply_p10(work_p10, local_p10, work_p10);
Matrix4_Identity_p10(local_p10);
Mtx44_Scale_Uniform_p10(local_p10, local_p10, item_p10->scale_p10);
Matrix4_Multiply_p10(work_p10, local_p10, work_p10);
DbgScene_CopyMatrix3x4Transpose_p10(item_p10->matrix_p10, work_p10);
Mtx44_GetTranslation_RowMajor_p10(&item_p10->position_p10, item_p10->matrix_p10);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/GabyouItem.c (0x800dabbc) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p11 {
float x_p11;
float y_p11;
float z_p11;
} Vec3_p11;
typedef struct Item_p11 {
unsigned char pad0_p11[8];
int id_p11;
unsigned char padc_p11[4];
int variant_p11;
unsigned char sprite_p11[0x14];
unsigned char visible_p11;
unsigned char pad29_p11[3];
float scale_p11;
unsigned char pad30_p11[0x3C - 0x30];
unsigned char x3c_p11;
unsigned char pad3d_p11[0x48 - 0x3D];
float transform_p11[3][4];
unsigned char pad78_p11[0x8C - 0x78];
unsigned char flags8c_p11;
char tracking_p11;
char hit_p11;
unsigned char pad8f_p11;
Vec3_p11 impulse_p11;
struct Item_p11 *anchor_p11;
Vec3_p11 pos_p11;
Vec3_p11 rotation_p11;
Vec3_p11 velocity_p11;
float param_p11;
signed char phase_p11, subphase_p11, step_p11, reason_p11;
} Item_p11;
typedef struct State_p11 {
unsigned char count_p11;
unsigned char pad1_p11[3];
unsigned int timer_p11;
unsigned int x8_p11, xc_p11, x10_p11;
float height_p11;
float lift_p11;
float gravity_p11;
float wobble_p11;
unsigned char pad24_p11[0x34 - 0x24];
Vec3_p11 delta_p11;
unsigned char pad40_p11[0x7C - 0x40];
int counter_p11;
unsigned char pad80_p11[0x98 - 0x80];
void *owner_p11;
void *target_p11;
signed char action_p11;
} State_p11;
typedef struct HandDriver_p11 { unsigned char pad_p11[0x1f8]; unsigned int kind_p11; } HandDriver_p11;
typedef struct GabyouHandItem_p11 {
unsigned char pad0_p11[0x2c]; float growth_p11;
unsigned char pad30_p11[0x18]; float matrix_p11[3][4];
unsigned char pad78_p11[0x28]; Vec3_p11 position_p11;
unsigned char padac_p11[0x18]; float scale_p11;
unsigned char padc8_p11[0xbc]; HandDriver_p11 *driver_p11;
} GabyouHandItem_p11;
extern float lbl_806D5AB8_p11, lbl_806D5AC8_p11, lbl_806D5ACC_p11, lbl_806D5AEC_p11;
extern float lbl_806D5B1C_p11, lbl_806D5B20_p11;
extern void *KartDriver_GetKartRootMtx_p11(void *);
extern void *KartDriver_GetJointByIdx_p11(void *, int);
extern void Mtx_TransposeToMtx44_p11(float [4][4], void *);
extern void Mtx44_GetTranslation_ColMajor_p11(Vec3_p11 *, float [4][4]);
extern void Mtx44_GetTranslation_RowMajor_p11(Vec3_p11 *, void *);
extern void Matrix4_Copy_p11(float [4][4], float [4][4]);
extern void Matrix4_PreMultiplyTranslation_p11(float [4][4], float [4][4], float, float, float);
extern void Mtx44_Translate_p11(float [4][4], float [4][4], Vec3_p11);
extern void Matrix4_Identity_p11(float [4][4]);
extern void Matrix4_PreMultiplyRotY_p11(float [4][4], float [4][4], float);
extern void Matrix4_Multiply_p11(float [4][4], float [4][4], float [4][4]);
extern void Mtx44_Scale_Uniform_p11(float [4][4], float [4][4], float);
extern void DbgScene_CopyMatrix3x4Transpose_p11(void *, float [4][4]);
static inline void GabyouItem_Grow_p11(GabyouHandItem_p11 *item_p11, float rate_p11)
{
float maximum_p11 = 1.0f;
item_p11->growth_p11 += rate_p11;
if (maximum_p11 < item_p11->growth_p11) item_p11->growth_p11 = maximum_p11;
}

#pragma exceptions on

void GabyouItem_BuildLocalTransformFromHandJoint(GabyouHandItem_p11 *item_p11, int mode_p11, float height_p11, float yaw_p11, float scale_p11)
{
float root_p11[4][4];
float local_p11[4][4];
float adjust_p11[4][4];
Vec3_p11 rootPos_p11;
Vec3_p11 handPos_p11;
float factor_p11;
float offset_p11;
if (item_p11) {
switch (mode_p11) {
case 0: break;
case 1:
GabyouItem_Grow_p11(item_p11, 0.1f);
break;
}
switch (item_p11->driver_p11->kind_p11) {
case 0: factor_p11 = lbl_806D5AB8_p11; break;
case 1: factor_p11 = lbl_806D5AB8_p11; break;
case 2: factor_p11 = lbl_806D5AB8_p11; break;
case 3: factor_p11 = lbl_806D5AB8_p11; break;
case 4: factor_p11 = lbl_806D5AB8_p11; break;
case 5: factor_p11 = lbl_806D5AEC_p11; break;
case 6: factor_p11 = lbl_806D5AB8_p11; break;
case 7: factor_p11 = lbl_806D5AB8_p11; break;
case 8: factor_p11 = lbl_806D5AB8_p11; break;
case 9: factor_p11 = lbl_806D5AB8_p11; break;
case 10: factor_p11 = lbl_806D5AB8_p11; break;
case 11: factor_p11 = lbl_806D5AB8_p11; break;
case 12: factor_p11 = lbl_806D5AB8_p11; break;
default: factor_p11 = lbl_806D5AC8_p11; break;
}
item_p11->scale_p11 = scale_p11 * factor_p11;
Mtx_TransposeToMtx44_p11(root_p11, KartDriver_GetKartRootMtx_p11(item_p11->driver_p11));
Mtx44_GetTranslation_ColMajor_p11(&rootPos_p11, root_p11);
Mtx44_GetTranslation_RowMajor_p11(&handPos_p11, KartDriver_GetJointByIdx_p11(item_p11->driver_p11, 12));
Matrix4_Copy_p11(local_p11, root_p11);
Matrix4_PreMultiplyTranslation_p11(local_p11, local_p11, -rootPos_p11.x_p11, -rootPos_p11.y_p11, -rootPos_p11.z_p11);
Mtx44_Translate_p11(local_p11, local_p11, handPos_p11);
Matrix4_Identity_p11(adjust_p11);
switch (item_p11->driver_p11->kind_p11) {
case 0: offset_p11 = lbl_806D5ACC_p11; break;
case 1: offset_p11 = lbl_806D5ACC_p11; break;
case 2: offset_p11 = lbl_806D5ACC_p11; break;
case 3: offset_p11 = lbl_806D5B1C_p11; break;
case 4: offset_p11 = lbl_806D5B1C_p11; break;
case 5: offset_p11 = lbl_806D5B1C_p11; break;
case 6: offset_p11 = lbl_806D5ACC_p11; break;
case 7: offset_p11 = lbl_806D5B20_p11; break;
case 8: offset_p11 = lbl_806D5ACC_p11; break;
case 9: offset_p11 = lbl_806D5ACC_p11; break;
case 10: offset_p11 = lbl_806D5ACC_p11; break;
case 11: offset_p11 = lbl_806D5ACC_p11; break;
case 12: offset_p11 = lbl_806D5ACC_p11; break;
default: offset_p11 = lbl_806D5AC8_p11; break;
}
Matrix4_PreMultiplyTranslation_p11(adjust_p11, adjust_p11, lbl_806D5AC8_p11, height_p11 * item_p11->scale_p11 + offset_p11, lbl_806D5AC8_p11);
Matrix4_PreMultiplyRotY_p11(adjust_p11, adjust_p11, yaw_p11);
Matrix4_Multiply_p11(local_p11, adjust_p11, local_p11);
Matrix4_Identity_p11(adjust_p11);
Mtx44_Scale_Uniform_p11(adjust_p11, adjust_p11, item_p11->scale_p11);
Matrix4_Multiply_p11(local_p11, adjust_p11, local_p11);
DbgScene_CopyMatrix3x4Transpose_p11(item_p11->matrix_p11, local_p11);
Mtx44_GetTranslation_RowMajor_p11(&item_p11->position_p11, item_p11->matrix_p11);
}
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemObject_DecrementCategoryBudget.c (0x800dae88) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct ItemOwner_p12 {
unsigned char pad_p12[0x344];
void *categoryBudget_p12;
} ItemOwner_p12;
typedef struct ItemObject_p12 {
unsigned char pad_00_p12[8];
int category_p12;
unsigned char pad_0C_p12[0x178];
ItemOwner_p12 *owner_p12;
} ItemObject_p12;
extern void ItemCategoryBudget_Decrement_p12(void *budget_p12, int category_p12);
void ItemObject_DecrementCategoryBudget(ItemObject_p12 *item_p12) {
if (item_p12 != 0) {
ItemCategoryBudget_Decrement_p12(item_p12->owner_p12->categoryBudget_p12, item_p12->category_p12);
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemHitPropagation.c (0x800daebc) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct HitVec3_p13 {
float x_p13;
float y_p13;
float z_p13;
} HitVec3_p13;
typedef struct HitMtx44_p13 { float m_p13[16]; } HitMtx44_p13;
typedef struct HitEffectBus_p13 {
unsigned char pad_00_p13[0x10];
unsigned long long flags_p13;
} HitEffectBus_p13;
typedef struct HitDriver_p13 {
unsigned char pad_00_p13[0x304];
HitEffectBus_p13 *effects_p13;
} HitDriver_p13;
typedef struct HitKartObject_p13 {
unsigned char pad_00_p13[0x304];
HitEffectBus_p13 *effects_p13;
} HitKartObject_p13;
typedef struct HitRaceSlot_p13 {
int kind_p13;
unsigned char pad_04_p13[0xB0];
HitDriver_p13 *driver_p13;
} HitRaceSlot_p13;
typedef struct HitItem_p13 HitItem_p13;
struct HitItem_p13 {
signed char state_p13;
unsigned char pad_001_p13[0x7];
int kind_p13;
unsigned char pad_00C_p13[0x10];
unsigned char kind_01C_p13;
unsigned char pad_01D_p13[0x83];
HitVec3_p13 position_p13;
unsigned char pad_0AC_p13[0x18];
float radiusScale_p13;
};
typedef struct HitDescriptor_p13 {
unsigned char pad_00_p13[8];
float radius_p13;
unsigned char pad_0C_p13[8];
} HitDescriptor_p13;
extern void *GetRaceContextPtr_p13(void);
extern HitRaceSlot_p13 *RaceContextSlot_GetIfAlive_p13(void *context_p13, int index_p13);
extern void ItemHit_Dispatch_p13(HitItem_p13 *item_p13, signed char mode_p13,
const HitVec3_p13 *position_p13, HitDriver_p13 *driver_p13);
extern void ItemEffectBus_OrMask_p13(HitEffectBus_p13 *effects_p13, unsigned long long mask_p13);
extern const void *KartDriver_GetKartRootMtx_p13(HitDriver_p13 *driver_p13);
extern void Mtx_TransposeToMtx44_p13(HitMtx44_p13 *dest_p13, const void *source_p13);
extern void Mtx44_TransformVec3_p13(HitVec3_p13 *dest_p13, const HitMtx44_p13 *matrix_p13,
const HitVec3_p13 *source_p13);
extern float fn_800D3184_p13(const HitVec3_p13 *a_p13, const HitVec3_p13 *b_p13);
extern HitDescriptor_p13 g_itemDescriptorTable_p13[];
extern const HitVec3_p13 Item_PropagateHitToDriversInRadius_rodata_8032DDF4_p13;
extern const float lbl_806D5B24_p13;
static inline unsigned char HitEffect_HasProtected_p13(const HitEffectBus_p13 *effects_p13)
{
unsigned char result_p13;
if ((effects_p13->flags_p13 & 0x0080000000000000ULL) == 0) {
result_p13 = 0;
} else {
result_p13 = 1;
}
return result_p13;
}
static inline int HitDriver_Classify_p13(const HitKartObject_p13 *kart_p13)
{
const HitEffectBus_p13 *effects_p13 = kart_p13->effects_p13;
if (HitEffect_HasProtected_p13(effects_p13)) {
return 2;
}
if ((effects_p13->flags_p13 & 0x0100000000000000ULL) != 0) {
return 2;
}
if ((effects_p13->flags_p13 & 0x40ULL) != 0) {
return 2;
}
if ((effects_p13->flags_p13 & 0x400ULL) != 0) {
return 3;
}
if ((effects_p13->flags_p13 & 0x80ULL) != 0) {
return 5;
}
return 1;
}
void Item_PropagateHitToAllDrivers(HitItem_p13 *item_p13, HitDriver_p13 *excluded_p13)
{
int i_p13;
for (i_p13 = 0; i_p13 < 128; i_p13++) {
HitRaceSlot_p13 *slot_p13 = RaceContextSlot_GetIfAlive_p13(GetRaceContextPtr_p13(), i_p13);
HitDriver_p13 *driver_p13;
int classification_p13;
if (slot_p13 == 0) {
continue;
}
if ((unsigned int)slot_p13->kind_p13 <= 3 || slot_p13->kind_p13 == 6) {
driver_p13 = slot_p13->driver_p13;
if (excluded_p13 != 0 && excluded_p13 == driver_p13) {
continue;
}
classification_p13 = HitDriver_Classify_p13((const HitKartObject_p13 *)driver_p13);
switch (classification_p13) {
case 1:
ItemHit_Dispatch_p13(item_p13, 0, &item_p13->position_p13, driver_p13);
break;
case 2:
if (driver_p13->effects_p13 != 0) {
ItemEffectBus_OrMask_p13(driver_p13->effects_p13, 0x8000000000000000ULL);
}
break;
case 3:
break;
default:
break;
}
}
}
}
void Item_PropagateHitToDriversInRadius(HitItem_p13 *item_p13, HitDriver_p13 *excluded_p13)
{
int i_p13;
HitDriver_p13 *driver_p13;
HitMtx44_p13 matrix_p13;
HitVec3_p13 position_p13;
HitVec3_p13 origin_p13;
float radius_p13;
if (item_p13 == 0) {
return;
}
radius_p13 = item_p13->radiusScale_p13 * g_itemDescriptorTable_p13[item_p13->kind_01C_p13].radius_p13;
radius_p13 = lbl_806D5B24_p13 + radius_p13;
for (i_p13 = 0; i_p13 < 128; i_p13++) {
HitRaceSlot_p13 *slot_p13 = RaceContextSlot_GetIfAlive_p13(GetRaceContextPtr_p13(), i_p13);
int classification_p13;
if (slot_p13 == 0) {
continue;
}
if ((unsigned int)slot_p13->kind_p13 <= 3 || slot_p13->kind_p13 == 6) {
driver_p13 = slot_p13->driver_p13;
if (excluded_p13 != 0 && excluded_p13 == driver_p13) {
continue;
}
Mtx_TransposeToMtx44_p13(&matrix_p13, KartDriver_GetKartRootMtx_p13(driver_p13));
position_p13 = Item_PropagateHitToDriversInRadius_rodata_8032DDF4_p13;
origin_p13 = position_p13;
Mtx44_TransformVec3_p13(&position_p13, &matrix_p13, &origin_p13);
if (fn_800D3184_p13(&item_p13->position_p13, &position_p13) < radius_p13) {
classification_p13 = HitDriver_Classify_p13((const HitKartObject_p13 *)driver_p13);
switch (classification_p13) {
case 1:
ItemHit_Dispatch_p13(item_p13, 0, &position_p13, driver_p13);
break;
case 2:
if (driver_p13->effects_p13 != 0) {
ItemEffectBus_OrMask_p13(driver_p13->effects_p13, 0x8000000000000000ULL);
}
break;
case 3:
break;
default:
break;
}
}
}
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemObject_TargetFirstHomingMatch.c (0x800db2b0) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct HomingState_p14 {
unsigned char active_p14;
unsigned char pad_01_p14[0x9B];
void *target_p14;
} HomingState_p14;
typedef struct ItemObject_p14 {
signed char inUse_p14;
unsigned char pad_01_p14[7];
int kind_p14;
int released_p14;
unsigned char pad_10_p14[0xB8];
unsigned char homingMode_p14;
unsigned char pad_C9_p14[0x23];
HomingState_p14 homing_p14;
unsigned char pad_18C_p14[0x60];
} ItemObject_p14;
extern ItemObject_p14 g_itemObjectManager_p14[0x100];
static inline ItemObject_p14 *find_homing_p14(ItemObject_p14 *self_p14, void *target_p14) {
int i_p14;
for (i_p14 = 0; i_p14 < 0x100; i_p14++) {
ItemObject_p14 *item_p14 = &g_itemObjectManager_p14[i_p14];
if (item_p14->inUse_p14 && item_p14->released_p14 == 0 && item_p14 != self_p14) {
unsigned char kind_p14 = item_p14->kind_p14;
if ((unsigned char)(kind_p14 - 0x2E) <= 2 || kind_p14 == 0x31) {
HomingState_p14 *homing_p14 = &item_p14->homing_p14;
if ((int)item_p14->homingMode_p14 == 1 && homing_p14->target_p14 == target_p14 &&
homing_p14->active_p14 != 0) {
return item_p14;
}
}
}
}
return 0;
}
void ItemObject_TargetFirstHomingMatch(ItemObject_p14 *self_p14, void *target_p14) {
ItemObject_p14 *item_p14 = find_homing_p14(self_p14, target_p14);
if (item_p14 != 0) {
item_p14->pad_18C_p14[0] = 1;
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemGroundExplosion.c (0x800db3c0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p15 {
float x_p15;
float y_p15;
float z_p15;
} Vec3_p15;
typedef struct ItemExplosionView_p15 {
unsigned char pad00_p15[0xA0];
Vec3_p15 position_p15;
unsigned char padAC_p15[4];
float yaw_p15;
unsigned char padB4_p15[4];
Vec3_p15 direction_p15;
unsigned char padC4_p15[0xC0];
void* driver_p15;
unsigned char pad188_p15[8];
Vec3_p15 orientation_p15;
} ItemExplosionView_p15;
typedef struct ExplosionEffectView_p15 {
unsigned char pad00_p15[0x8C];
Vec3_p15 position_p15;
unsigned char pad98_p15[0xC];
Vec3_p15 velocity_p15;
unsigned char padB0_p15[0x6C];
void* driver_p15;
Vec3_p15 localPosition_p15;
unsigned char pad12C_p15[0x65];
unsigned char active_p15;
} ExplosionEffectView_p15;
extern const float lbl_806D5AB8_p15, lbl_806D5AC8_p15, lbl_806D5ADC_p15, lbl_806D5B08_p15;
extern const float lbl_806D5B18_p15, lbl_806D5B28_p15, lbl_806D5B2C_p15, lbl_806D5B30_p15;
extern float Vec3_ToYaw_p15(const Vec3_p15*);
extern void GetSpawnPosition_p15(Vec3_p15*, float, float, float);
extern void Vec2_RotateY_p15(Vec3_p15*, const Vec3_p15*, float);
extern void Vec2_RotateX_p15(Vec3_p15*, const Vec3_p15*, float);
extern signed char ItemObject_GetGroundTypeAt_p15(Vec3_p15*, float*, int);
extern void Vec3_Add_DestFirst_p15(Vec3_p15*, const Vec3_p15*, const Vec3_p15*);
extern void Vec3_Subtract_DestFirst_p15(Vec3_p15*, const Vec3_p15*, const Vec3_p15*);
extern float Vec3_Magnitude_Wrapper_p15(const Vec3_p15*);
extern void Vec3_Scale_p15(Vec3_p15*, const Vec3_p15*, float);
extern void Vec3_Copy_p15(Vec3_p15*, const Vec3_p15*);
extern float Rand_RangeFloat_p15(float, float);
extern void Effect_ExplosionPiece_Update_p15(void);
extern void Effect_KartJoint12_3Stage_Update_p15(void);
extern ExplosionEffectView_p15* DrawEffect_SpawnDirect_p15(void (*)(void));
extern const void* KartDriver_GetKartRootMtx_p15(void*);
extern void Mtx_TransposeToMtx44_p15(float [4][4], const void*);
extern void Mtx44_Inverse_GaussJordan_p15(float [4][4], const float [4][4]);
extern void Mtx44_TransformVec3_p15(Vec3_p15*, const float [4][4], const Vec3_p15*);
extern void SoundMgr_PlaySE_Positional_p15(int, const Vec3_p15*, int);
void Item_SpawnGroundExplosionAndFX(ItemExplosionView_p15* self_p15)
{
float inverseMatrix_p15[4][4];
Vec3_p15 origin_p15, transformPosition_p15, soundPosition_p15, secondPosition_p15, firstPosition_p15, probe_p15;
float secondHeight_p15, firstHeight_p15;
float yaw_p15;
ExplosionEffectView_p15* effect_p15;
int i_p15;
if (self_p15 != 0) {
self_p15->yaw_p15 = Vec3_ToYaw_p15(&self_p15->orientation_p15);
yaw_p15 = self_p15->yaw_p15;
origin_p15 = self_p15->position_p15;
GetSpawnPosition_p15(&self_p15->direction_p15, lbl_806D5AC8_p15, lbl_806D5AC8_p15, lbl_806D5ADC_p15);
Vec2_RotateY_p15(&self_p15->direction_p15, &self_p15->direction_p15, yaw_p15);
firstPosition_p15 = origin_p15;
if (ItemObject_GetGroundTypeAt_p15(&firstPosition_p15, &firstHeight_p15, 0) != 0) {
GetSpawnPosition_p15(&probe_p15, lbl_806D5AC8_p15, lbl_806D5AC8_p15, lbl_806D5B18_p15);
Vec2_RotateY_p15(&probe_p15, &probe_p15, yaw_p15);
Vec3_Add_DestFirst_p15(&probe_p15, &origin_p15, &probe_p15);
secondPosition_p15 = probe_p15;
if (ItemObject_GetGroundTypeAt_p15(&secondPosition_p15, &secondHeight_p15, 0) != 0) {
firstHeight_p15 = origin_p15.y_p15 - firstHeight_p15;
probe_p15.y_p15 = secondHeight_p15 + firstHeight_p15;
Vec3_Subtract_DestFirst_p15(&self_p15->direction_p15, &probe_p15, &origin_p15);
Vec3_Scale_p15(&self_p15->direction_p15, &self_p15->direction_p15,
lbl_806D5ADC_p15 * (lbl_806D5AB8_p15 / Vec3_Magnitude_Wrapper_p15(&self_p15->direction_p15)));
}
}
firstHeight_p15 = Vec3_ToYaw_p15(&self_p15->direction_p15);
Vec2_RotateY_p15(&self_p15->direction_p15, &self_p15->direction_p15, -firstHeight_p15);
Vec2_RotateX_p15(&self_p15->direction_p15, &self_p15->direction_p15, lbl_806D5B28_p15);
Vec2_RotateY_p15(&self_p15->direction_p15, &self_p15->direction_p15, firstHeight_p15);
for (i_p15 = 0; i_p15 < 6; ++i_p15) {
effect_p15 = DrawEffect_SpawnDirect_p15(Effect_ExplosionPiece_Update_p15);
if (effect_p15 != 0) {
Vec3_Copy_p15(&effect_p15->position_p15, &self_p15->position_p15);
GetSpawnPosition_p15(&effect_p15->velocity_p15, lbl_806D5AC8_p15, lbl_806D5AC8_p15, lbl_806D5AB8_p15);
Vec2_RotateX_p15(&effect_p15->velocity_p15, &effect_p15->velocity_p15,
lbl_806D5B08_p15 * Rand_RangeFloat_p15(lbl_806D5B2C_p15, lbl_806D5B30_p15));
Vec2_RotateY_p15(&effect_p15->velocity_p15, &effect_p15->velocity_p15,
lbl_806D5B08_p15 * Rand_RangeFloat_p15(lbl_806D5B2C_p15, lbl_806D5B30_p15));
effect_p15->active_p15 = 1;
effect_p15->driver_p15 = self_p15->driver_p15;
GetSpawnPosition_p15(&effect_p15->localPosition_p15, lbl_806D5AB8_p15, lbl_806D5AB8_p15, lbl_806D5AB8_p15);
}
}
effect_p15 = DrawEffect_SpawnDirect_p15(Effect_KartJoint12_3Stage_Update_p15);
if (effect_p15 != 0) {
Mtx_TransposeToMtx44_p15(inverseMatrix_p15, KartDriver_GetKartRootMtx_p15(self_p15->driver_p15));
Mtx44_Inverse_GaussJordan_p15(inverseMatrix_p15, inverseMatrix_p15);
transformPosition_p15 = self_p15->position_p15;
Mtx44_TransformVec3_p15(&effect_p15->localPosition_p15, inverseMatrix_p15, &transformPosition_p15);
effect_p15->driver_p15 = self_p15->driver_p15;
}
soundPosition_p15 = self_p15->position_p15;
SoundMgr_PlaySE_Positional_p15(0x62, &soundPosition_p15, 0);
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemObject_DispatchVtable1C_IfBoundedItem.cpp (0x800db6bc) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus on
class ItemBehavior_p16 {
public:
virtual void v0_p16();
virtual void v1_p16();
virtual void v2_p16();
virtual void v3_p16();
virtual int GetState_p16();
virtual void Dispatch_p16(int id_p16, int arg_p16);
};
struct Accessory_p16;
struct DriverTail_p16;
struct EffectState_p16;
struct HSD_JObj_p16;
struct ItemBehavior_p16;
struct ItemEffectBus_p16;
struct KartHelper_p16;
struct Normal3D_p16;
struct TireFX_p16;
typedef struct KartDriver_p16 KartDriver_p16;
struct KartDriver_p16 {
struct Normal3D_p16 *model_p16;
struct Normal3D_p16 *lodMid_p16;
struct Normal3D_p16 *lodFar_p16;
struct Normal3D_p16 *driver_p16;
struct Normal3D_p16 *animation_p16;
struct Normal3D_p16 *other_p16;
struct Normal3D_p16 *obj18_p16;
struct Normal3D_p16 *accessory_p16;
struct Normal3D_p16 *extra_p16;
struct Normal3D_p16 *parts_p16[49];
struct HSD_JObj_p16 *wheel_p16[4];
void *ground_p16[4];
void *joint108_p16;
void *engine_p16;
void *body_p16;
void *mufflerL_p16;
void *mufflerR_p16;
void *handNull_p16;
void *teresa_p16;
void *info_p16;
void *head_p16;
void *a12C_p16;
void *handGoo_p16;
void *handPa_p16;
void *a138_p16;
void *joint13C_p16;
void *joint140_p16;
void *joint144_p16;
void *joint148_p16;
void *joint14C_p16;
void *extraEnabled_p16;
void *joint154_p16;
void *joint158_p16;
void *joint15C_p16;
void *joint160_p16;
struct HSD_JObj_p16 *joint164_p16;
struct HSD_JObj_p16 *joint_168_p16;
struct HSD_JObj_p16 *joint16C_p16;
float baseRotZ_p16;
unsigned char showAccessory_p16;
unsigned char pad_175_p16[0x3];
int a178_p16;
void *matrixSource_p16;
unsigned char pad_180_p16[0x30];
int gapToNext_p16;
int gapToLeader_p16;
int wallHitTimer_p16;
int humanRank_p16;
unsigned char pad_1C0_p16[0x20];
float a1E0_p16;
unsigned char pad_1E4_p16[0x4];
int visible_p16;
unsigned char pad_1EC_p16[0x4];
long currentState_p16;
int slot_p16;
int chara_p16;
unsigned char pad_1FC_p16[0x8];
unsigned char flag204_p16;
unsigned char pad_205_p16[0x13];
int contextSlot_p16;
unsigned char pad_21C_p16[0x10];
int a22C_p16;
unsigned char pad_230_p16[0x8];
int visible_238_p16;
int airState_p16;
int lap_p16;
unsigned char pad_244_p16[0x4];
void *raceSlot_p16;
int a24C_p16;
unsigned char pad_250_p16[0x40];
int itemResult_p16;
unsigned char pad_294_p16[0x8];
struct Accessory_p16 *driver_29C_p16;
unsigned char pad_2A0_p16[0x10];
unsigned char a2B0_p16;
unsigned char noItems_p16;
unsigned char pad_2B2_p16[0x6];
unsigned char goalReached_p16;
unsigned char pad_2B9_p16[0x7];
long currentItemId_p16;
unsigned char pad_2C4_p16[0x8];
int coins_p16;
unsigned char forceDraw_p16;
unsigned char pad_2D1_p16[0xB];
void *seSlots_p16[10];
struct ItemEffectBus_p16 *itemBus_p16;
struct ItemBehavior_p16 *itemBehavior_p16;
struct TireFX_p16 *tireFX_p16;
unsigned char pad_310_p16[0x8];
float a318_p16;
float a31C_p16;
float a320_p16;
float a324_p16;
float a328_p16;
struct EffectState_p16 *a32C_p16;
unsigned char pad_330_p16[0x8];
float velocity_p16[3];
struct DriverTail_p16 *tail_p16;
unsigned char chargeIconPending_p16;
unsigned char pad_349_p16[0x13];
struct KartHelper_p16 *helper35C_p16;
struct KartHelper_p16 *helper360_p16;
void *itemSelect_p16;
unsigned char a368_p16;
unsigned char pad_369_p16[0xB];
int a374_p16;
struct KartHelper_p16 *helper378_p16;
unsigned char pad_37C_p16[0x4];
struct KartHelper_p16 *helper380_p16;
};
extern "C"{
int ItemAlias_DestToSource_p16(int, int);
unsigned char ItemAliasTable_LookupSlotIndex_p16(unsigned char);
void ItemObject_DispatchVtable1C_IfBoundedItem(KartDriver_p16 *kart_p16, int id_p16, int arg_p16) {
if (kart_p16 != 0 && id_p16 != -1) {
if (ItemAliasTable_LookupSlotIndex_p16(ItemAlias_DestToSource_p16(id_p16, 0)) < 0x44) {
kart_p16->itemBehavior_p16->Dispatch_p16(id_p16, arg_p16);
}
}
}
int ItemObject_DispatchVtable18_GetState(KartDriver_p16 *kart_p16) {
if (kart_p16 != 0) {
return kart_p16->itemBehavior_p16->GetState_p16();
}
return -1;
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemTrackedHoming.c (0x800db784) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p17 {
float x_p17;
float y_p17;
float z_p17;
} Vec3_p17;
extern void Vec3_Copy_p17(Vec3_p17 *out_p17, const Vec3_p17 *in_p17);
extern float Vec3_Magnitude_Wrapper_p17(const Vec3_p17 *v_p17);
extern float Vec3_ToYaw_p17(const Vec3_p17 *v_p17);
extern void *KartDriver_GetKartRootMtx_p17(void *driver_p17);
extern void Mtx44_GetTranslation_RowMajor_p17(Vec3_p17 *out_p17, const void *matrix_p17);
extern void Vec3_Subtract_DestFirst_p17(Vec3_p17 *out_p17, const Vec3_p17 *a_p17, const Vec3_p17 *b_p17);
extern float Vec3_HorizontalYawTo_p17(const Vec3_p17 *from_p17, const Vec3_p17 *to_p17);
extern float BuildOrientationFromYaw_p17(float yaw_p17);
extern void Vec2_RotateY_p17(Vec3_p17 *out_p17, const Vec3_p17 *in_p17, float yaw_p17);
extern void Vec3_Scale_p17(Vec3_p17 *out_p17, const Vec3_p17 *in_p17, float scale_p17);
extern float lbl_806D5ACC_p17;
void Item_ComputeYawRelativeApproach(Vec3_p17 *out_p17, void *kart_p17,
const Vec3_p17 *position_p17, const Vec3_p17 *direction_p17)
{
Vec3_p17 approach_p17;
Vec3_p17 kartPosition_p17;
Vec3_p17 relativePosition_p17;
float yaw_p17;
Vec3_Copy_p17(&approach_p17, direction_p17);
Vec3_Magnitude_Wrapper_p17(&approach_p17);
yaw_p17 = Vec3_ToYaw_p17(&approach_p17);
Mtx44_GetTranslation_RowMajor_p17(&kartPosition_p17, KartDriver_GetKartRootMtx_p17(kart_p17));
Vec3_Subtract_DestFirst_p17(&relativePosition_p17, position_p17, direction_p17);
Vec2_RotateY_p17(&approach_p17, &approach_p17, BuildOrientationFromYaw_p17(
-yaw_p17 + Vec3_HorizontalYawTo_p17(&kartPosition_p17, &relativePosition_p17)));
Vec3_Scale_p17(&approach_p17, &approach_p17, lbl_806D5ACC_p17);
Vec3_Copy_p17(out_p17, &approach_p17);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemTrackedHomingState.c (0x800db864) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p18 {
float x_p18;
float y_p18;
float z_p18;
} Vec3_p18;
typedef struct ItemTrackedHomingView_p18 {
char pad0_p18[0xA0];
Vec3_p18 position_p18;
char padAC_p18[0x18];
float scale_p18;
signed char state_p18;
char padC9_p18[0x43];
float gain_p18;
} ItemTrackedHomingView_p18;
static inline float ItemTrackedHoming_GetGain_p18(ItemTrackedHomingView_p18 *item_p18) { return item_p18->gain_p18; }
extern void Vec3_Copy_p18(Vec3_p18 *out_p18, const Vec3_p18 *in_p18);
extern double FAbs_FloatAsDouble_p18(float value_p18);
extern float Vec3_HorizontalMagnitude_p18(const Vec3_p18 *v_p18);
extern void Vec3_ScaleXZ_p18(Vec3_p18 *out_p18, const Vec3_p18 *in_p18, float scale_p18);
extern void Vec2_RotateY_p18(Vec3_p18 *out_p18, const Vec3_p18 *in_p18, float yaw_p18);
extern float lbl_806D5AB8_p18;
extern float lbl_806D5ACC_p18;
extern float lbl_806D5AD8_p18;
extern float lbl_806D5ADC_p18;
extern float lbl_806D5AE0_p18;
extern float lbl_806D5B08_p18;
extern float lbl_806D5B34_p18;
int Item_AdvanceTrackedHomingState(ItemTrackedHomingView_p18 *item_p18, Vec3_p18 *velocity_p18,
float step_p18)
{
Vec3_p18 position_p18;
float lowSpeed_p18;
float targetY_p18;
float lowProduct_p18;
float highSpeed_p18;
float desiredSpeed_p18;
float currentSpeed_p18;
float nextSpeed_p18;
if (item_p18 == 0 || velocity_p18 == 0) {
return 1;
}
Vec3_Copy_p18(&position_p18, &item_p18->position_p18);
targetY_p18 = lbl_806D5AD8_p18 * item_p18->scale_p18;
lowProduct_p18 = ItemTrackedHoming_GetGain_p18(item_p18) * (lbl_806D5ADC_p18 * item_p18->scale_p18);
lowSpeed_p18 = lowProduct_p18;
highSpeed_p18 = ItemTrackedHoming_GetGain_p18(item_p18) * (lbl_806D5AE0_p18 * item_p18->scale_p18);
if (FAbs_FloatAsDouble_p18(targetY_p18 - velocity_p18->y_p18) < step_p18) {
velocity_p18->y_p18 = targetY_p18;
} else if (velocity_p18->y_p18 < targetY_p18) {
velocity_p18->y_p18 += step_p18;
} else {
velocity_p18->y_p18 -= step_p18;
}
desiredSpeed_p18 = velocity_p18->y_p18 * ((highSpeed_p18 - lowSpeed_p18) / targetY_p18) + lowSpeed_p18;
currentSpeed_p18 = Vec3_HorizontalMagnitude_p18(velocity_p18);
Vec3_ScaleXZ_p18(velocity_p18, velocity_p18, lbl_806D5AB8_p18 / currentSpeed_p18);
if (FAbs_FloatAsDouble_p18(desiredSpeed_p18 - currentSpeed_p18) < lbl_806D5ACC_p18 * step_p18) {
nextSpeed_p18 = desiredSpeed_p18;
} else if (currentSpeed_p18 < desiredSpeed_p18) {
nextSpeed_p18 = currentSpeed_p18 + lbl_806D5ACC_p18 * step_p18;
} else {
nextSpeed_p18 = currentSpeed_p18 - lbl_806D5ACC_p18 * step_p18;
}
Vec3_ScaleXZ_p18(velocity_p18, velocity_p18, nextSpeed_p18);
Vec2_RotateY_p18(velocity_p18, velocity_p18, lbl_806D5B08_p18 * (lbl_806D5B34_p18 * step_p18));
return item_p18->state_p18 == 2;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemGroundProbes.c (0x800dba00) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p19 {
float x_p19;
float y_p19;
float z_p19;
} Vec3_p19;
extern void GetSpawnPosition_p19(Vec3_p19 *out_p19, float x_p19, float y_p19, float z_p19);
extern void Vec2_RotateY_p19(Vec3_p19 *out_p19, const Vec3_p19 *in_p19, float yaw_p19);
extern void Vec3_Add_DestFirst_p19(Vec3_p19 *out_p19, const Vec3_p19 *a_p19, const Vec3_p19 *b_p19);
extern void Vec3_Subtract_DestFirst_p19(Vec3_p19 *out_p19, const Vec3_p19 *a_p19, const Vec3_p19 *b_p19);
extern signed char ItemObject_GetGroundTypeAt_p19(Vec3_p19 *position_p19, float *groundY_p19, int mode_p19);
extern float Vec3_ToPitch_p19(const Vec3_p19 *v_p19);
extern float lbl_806D5AC8_p19;
float Item_ProbeLateralGroundPitch(const Vec3_p19 *origin_p19, float yaw_p19,
float distance_p19, float heightAdjustment_p19)
{
Vec3_p19 probe_p19;
Vec3_p19 firstPosition_p19;
Vec3_p19 secondPosition_p19;
float pitch_p19 = 0.0f;
GetSpawnPosition_p19(&probe_p19, -distance_p19, pitch_p19, pitch_p19);
Vec2_RotateY_p19(&probe_p19, &probe_p19, yaw_p19);
Vec3_Add_DestFirst_p19(&probe_p19, &probe_p19, origin_p19);
firstPosition_p19 = probe_p19;
if (ItemObject_GetGroundTypeAt_p19(&firstPosition_p19, &probe_p19.y_p19, 0) != 0) {
probe_p19.y_p19 += heightAdjustment_p19;
Vec3_Subtract_DestFirst_p19(&probe_p19, &probe_p19, origin_p19);
pitch_p19 = Vec3_ToPitch_p19(&probe_p19);
} else {
GetSpawnPosition_p19(&probe_p19, distance_p19, lbl_806D5AC8_p19, lbl_806D5AC8_p19);
Vec2_RotateY_p19(&probe_p19, &probe_p19, yaw_p19);
Vec3_Add_DestFirst_p19(&probe_p19, &probe_p19, origin_p19);
secondPosition_p19 = probe_p19;
if (ItemObject_GetGroundTypeAt_p19(&secondPosition_p19, &probe_p19.y_p19, 0) != 0) {
probe_p19.y_p19 += heightAdjustment_p19;
Vec3_Subtract_DestFirst_p19(&probe_p19, origin_p19, &probe_p19);
pitch_p19 = Vec3_ToPitch_p19(&probe_p19);
}
}
return pitch_p19;
}
float Item_ProbeForwardGroundPitch(const Vec3_p19 *origin_p19, float yaw_p19,
float distance_p19, float heightAdjustment_p19)
{
Vec3_p19 probe_p19;
Vec3_p19 firstPosition_p19;
Vec3_p19 secondPosition_p19;
float pitch_p19 = 0.0f;
GetSpawnPosition_p19(&probe_p19, pitch_p19, pitch_p19, distance_p19);
Vec2_RotateY_p19(&probe_p19, &probe_p19, yaw_p19);
Vec3_Add_DestFirst_p19(&probe_p19, &probe_p19, origin_p19);
firstPosition_p19 = probe_p19;
if (ItemObject_GetGroundTypeAt_p19(&firstPosition_p19, &probe_p19.y_p19, 0) != 0) {
probe_p19.y_p19 += heightAdjustment_p19;
Vec3_Subtract_DestFirst_p19(&probe_p19, &probe_p19, origin_p19);
pitch_p19 = Vec3_ToPitch_p19(&probe_p19);
} else {
GetSpawnPosition_p19(&probe_p19, lbl_806D5AC8_p19, lbl_806D5AC8_p19, -distance_p19);
Vec2_RotateY_p19(&probe_p19, &probe_p19, yaw_p19);
Vec3_Add_DestFirst_p19(&probe_p19, &probe_p19, origin_p19);
secondPosition_p19 = probe_p19;
if (ItemObject_GetGroundTypeAt_p19(&secondPosition_p19, &probe_p19.y_p19, 0) != 0) {
probe_p19.y_p19 += heightAdjustment_p19;
Vec3_Subtract_DestFirst_p19(&probe_p19, origin_p19, &probe_p19);
pitch_p19 = Vec3_ToPitch_p19(&probe_p19);
}
}
return pitch_p19;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Item_BendVelocityByGroundProbe.c (0x800dbd48) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p20 {
float x_p20;
float y_p20;
float z_p20;
} Vec3_p20;
extern void GetSpawnPosition_p20(Vec3_p20 *out_p20, float x_p20, float y_p20, float z_p20);
extern void Vec2_RotateY_p20(Vec3_p20 *out_p20, const Vec3_p20 *in_p20, float angle_p20);
extern void Vec2_RotateX_p20(Vec3_p20 *out_p20, const Vec3_p20 *in_p20, float angle_p20);
extern signed char ItemObject_GetGroundTypeAt_p20(Vec3_p20 pos_p20, float *outGroundY_p20, int mode_p20);
extern void Vec3_Add_DestFirst_p20(Vec3_p20 *dst_p20, const Vec3_p20 *a_p20, const Vec3_p20 *b_p20);
extern void Vec3_Subtract_DestFirst_p20(Vec3_p20 *dst_p20, const Vec3_p20 *a_p20, const Vec3_p20 *b_p20);
extern float Vec3_Magnitude_Wrapper_p20(const Vec3_p20 *v_p20);
extern void Vec3_Scale_p20(Vec3_p20 *dst_p20, const Vec3_p20 *src_p20, float scale_p20);
extern float Vec3_ToYaw_p20(const Vec3_p20 *v_p20);
static inline void BendInYawFrame_p20(Vec3_p20 *vel_p20, float pitch_p20, float *yaw_p20)
{
*yaw_p20 = Vec3_ToYaw_p20(vel_p20);
Vec2_RotateY_p20(vel_p20, vel_p20, -*yaw_p20);
Vec2_RotateX_p20(vel_p20, vel_p20, pitch_p20);
Vec2_RotateY_p20(vel_p20, vel_p20, *yaw_p20);
}
void Item_BendVelocityByGroundProbe(Vec3_p20 *vel_p20, const Vec3_p20 *pos_p20, float yaw_p20, float speed_p20, float pitch_p20)
{
Vec3_p20 probe_p20;
float groundY_p20;
float probeY_p20;
GetSpawnPosition_p20(vel_p20, 0.0f, 0.0f, speed_p20);
Vec2_RotateY_p20(vel_p20, vel_p20, yaw_p20);
if (ItemObject_GetGroundTypeAt_p20(*pos_p20, &groundY_p20, 0)) {
GetSpawnPosition_p20(&probe_p20, 0.0f, 0.0f, 20.0f);
Vec2_RotateY_p20(&probe_p20, &probe_p20, yaw_p20);
Vec3_Add_DestFirst_p20(&probe_p20, pos_p20, &probe_p20);
if (ItemObject_GetGroundTypeAt_p20(probe_p20, &probeY_p20, 0)) {
groundY_p20 = pos_p20->y_p20 - groundY_p20;
probe_p20.y_p20 = probeY_p20 + groundY_p20;
Vec3_Subtract_DestFirst_p20(vel_p20, &probe_p20, pos_p20);
Vec3_Scale_p20(vel_p20, vel_p20, speed_p20 * (1.0f / Vec3_Magnitude_Wrapper_p20(vel_p20)));
}
}
BendInYawFrame_p20(vel_p20, pitch_p20, &groundY_p20);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/GabyouItem_BuildOrUpdateAttachTransform.c (0x800dbef8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec_p21 {
float x_p21;
float y_p21;
float z_p21;
} Vec_p21;
typedef struct SpriteSlot_p21 SpriteSlot_p21;
struct SpriteSlot_p21 {
unsigned char flags_p21;
unsigned char pad_001_p21[0x3];
void *object_p21;
unsigned char cls_p21;
signed char anim_p21;
signed char state_p21;
unsigned char pad_00B_p21[0x1];
float frame_p21;
float speed_p21;
signed char animated_p21;
unsigned char pad_015_p21[0x3];
float alpha_p21;
float r_p21;
float g_p21;
float b_p21;
signed char castShadow_p21;
unsigned char pad_029_p21[0x3];
float translate_dx_p21;
float translate_dy_p21;
float matrix_p21[12];
};
typedef struct ItemObject_p21 ItemObject_p21;
struct ItemObject_p21 {
signed char inUse_p21;
unsigned char pad_001_p21[0x3];
void (*tick_p21)(ItemObject_p21 *self_p21);
int kind_p21;
int released_p21;
int variant_p21;
SpriteSlot_p21 sprite_p21;
void (*draw_p21)(void *arg_p21);
void *drawArg_p21;
unsigned char pad_080_p21[0xC];
signed char hitPriority_p21;
unsigned char hitState_p21;
unsigned char hitSource_p21;
unsigned char pad_08F_p21[0x1];
Vec_p21 hitImpulse_p21;
ItemObject_p21 *hitBy_p21;
Vec_p21 position_p21;
Vec_p21 rotation_p21;
Vec_p21 velocity_p21;
float scale_p21;
signed char state_p21;
signed char step_p21;
signed char subStep_p21;
signed char mode_p21;
Vec_p21 center_p21;
float radius_p21;
signed char visible_p21;
unsigned char pad_0DD_p21[0x7];
ItemObject_p21 *parent_p21;
unsigned char pad_0E8_p21[0x4];
unsigned char work_p21[0x100];
};
struct Accessory_p21;
struct DriverTail_p21;
struct EffectState_p21;
struct HSD_JObj_p21;
struct ItemBehavior_p21;
struct ItemEffectBus_p21;
struct KartHelper_p21;
struct Normal3D_p21;
struct TireFX_p21;
typedef struct KartDriver_p21 KartDriver_p21;
struct KartDriver_p21 {
struct Normal3D_p21 *model_p21;
struct Normal3D_p21 *lodMid_p21;
struct Normal3D_p21 *lodFar_p21;
struct Normal3D_p21 *driver_p21;
struct Normal3D_p21 *animation_p21;
struct Normal3D_p21 *other_p21;
struct Normal3D_p21 *obj18_p21;
struct Normal3D_p21 *accessory_p21;
struct Normal3D_p21 *extra_p21;
struct Normal3D_p21 *parts_p21[49];
struct HSD_JObj_p21 *wheel_p21[4];
void *ground_p21[4];
void *joint108_p21;
void *engine_p21;
void *body_p21;
void *mufflerL_p21;
void *mufflerR_p21;
void *handNull_p21;
void *teresa_p21;
void *info_p21;
void *head_p21;
void *a12C_p21;
void *handGoo_p21;
void *handPa_p21;
void *a138_p21;
void *joint13C_p21;
void *joint140_p21;
void *joint144_p21;
void *joint148_p21;
void *joint14C_p21;
void *extraEnabled_p21;
void *joint154_p21;
void *joint158_p21;
void *joint15C_p21;
void *joint160_p21;
struct HSD_JObj_p21 *joint164_p21;
struct HSD_JObj_p21 *joint_168_p21;
struct HSD_JObj_p21 *joint16C_p21;
float baseRotZ_p21;
unsigned char showAccessory_p21;
unsigned char pad_175_p21[0x3];
int a178_p21;
void *matrixSource_p21;
unsigned char pad_180_p21[0x30];
int gapToNext_p21;
int gapToLeader_p21;
int wallHitTimer_p21;
int humanRank_p21;
unsigned char pad_1C0_p21[0x20];
float a1E0_p21;
unsigned char pad_1E4_p21[0x4];
int visible_p21;
unsigned char pad_1EC_p21[0x4];
long currentState_p21;
int slot_p21;
int chara_p21;
unsigned char pad_1FC_p21[0x8];
unsigned char flag204_p21;
unsigned char pad_205_p21[0x13];
int contextSlot_p21;
unsigned char pad_21C_p21[0x10];
int a22C_p21;
unsigned char pad_230_p21[0x8];
int visible_238_p21;
int airState_p21;
int lap_p21;
unsigned char pad_244_p21[0x4];
void *raceSlot_p21;
int a24C_p21;
unsigned char pad_250_p21[0x40];
int itemResult_p21;
unsigned char pad_294_p21[0x8];
struct Accessory_p21 *driver_29C_p21;
unsigned char pad_2A0_p21[0x10];
unsigned char a2B0_p21;
unsigned char noItems_p21;
unsigned char pad_2B2_p21[0x6];
unsigned char goalReached_p21;
unsigned char pad_2B9_p21[0x7];
long currentItemId_p21;
unsigned char pad_2C4_p21[0x8];
int coins_p21;
unsigned char forceDraw_p21;
unsigned char pad_2D1_p21[0xB];
void *seSlots_p21[10];
struct ItemEffectBus_p21 *itemBus_p21;
struct ItemBehavior_p21 *itemBehavior_p21;
struct TireFX_p21 *tireFX_p21;
unsigned char pad_310_p21[0x8];
float a318_p21;
float a31C_p21;
float a320_p21;
float a324_p21;
float a328_p21;
struct EffectState_p21 *a32C_p21;
unsigned char pad_330_p21[0x8];
float velocity_p21[3];
struct DriverTail_p21 *tail_p21;
unsigned char chargeIconPending_p21;
unsigned char pad_349_p21[0x13];
struct KartHelper_p21 *helper35C_p21;
struct KartHelper_p21 *helper360_p21;
void *itemSelect_p21;
unsigned char a368_p21;
unsigned char pad_369_p21[0xB];
int a374_p21;
struct KartHelper_p21 *helper378_p21;
unsigned char pad_37C_p21[0x4];
struct KartHelper_p21 *helper380_p21;
};
typedef struct ItemWorkCommon_p21 ItemWorkCommon_p21;
struct ItemWorkCommon_p21 {
union {
unsigned char directHit_p21;
unsigned char count_p21;
unsigned char pattern_p21;
unsigned char kind_p21;
} u00_p21;
unsigned char directHit_p21;
unsigned char bounces_p21;
unsigned char pad_003_p21;
unsigned int timers_p21[4];
union {
float f_p21;
float groundY_p21;
float tether_p21;
float t_p21;
float angle_p21;
float spin_p21;
} u14_p21;
union {
float f_p21;
float tetherScale_p21;
float tether_p21;
float angle_p21;
} u18_p21;
union {
float f_p21;
float tetherScale_p21;
float scaleRatio_p21;
float speed_p21;
} u1C_p21;
unsigned char pad_020_p21[0x4];
int seCh_p21;
unsigned char pad_028_p21[0x8];
int rollSeCh_p21;
Vec_p21 anchor_p21;
Vec_p21 vel_p21;
unsigned char *fx_p21;
unsigned char pad_050_p21[0xC];
unsigned char *child_p21;
unsigned char pad_060_p21[0x1C];
KartDriver_p21 *homing_p21;
unsigned char pad_080_p21[0x4];
int contactSlot_p21;
signed char contactState_p21;
unsigned char pad_089_p21[0x3];
unsigned int hitCooldown_p21;
signed char active_p21;
unsigned char pad_091_p21[0x3];
void *owner_p21;
KartDriver_p21 *driver_p21;
KartDriver_p21 *target_p21;
signed char launch_p21;
unsigned char pad_0A1_p21[0x3];
Vec_p21 dir_p21;
float mtx_p21[4][4];
signed char aliased_p21;
unsigned char pad_0F1_p21[0x3];
int aliasKind_p21;
};
extern unsigned char GabyouItem_BuildOrUpdateAttachTransform_rodata_8032D9C8_p21[];
extern void *KartDriver_GetJointByIdx_p21(void *kart_p21, int idx_p21);
extern void *KartDriver_GetKartRootMtx_p21(void *kart_p21);
extern void Mtx44_GetTranslation_RowMajor_p21(Vec_p21 *dst_p21, void *mtx_p21);
extern void Mtx44_GetTranslation_ColMajor_p21(Vec_p21 *out_p21, float m_p21[4][4]);
extern float Mtx44_GetYawOfPosZ_Padded_p21(void *mtx_p21);
extern void Matrix4_Identity_p21(float m_p21[4][4]);
extern void Mtx44_Scale_Uniform_p21(float dst_p21[4][4], float src_p21[4][4], float s_p21);
extern void Matrix4_PreMultiplyRotY_p21(float dst_p21[4][4], float src_p21[4][4], float a_p21);
extern void Mtx44_Translate_p21(float dst_p21[4][4], float src_p21[4][4], Vec_p21 v_p21);
extern void Matrix4_Copy_p21(float dst_p21[4][4], float src_p21[4][4]);
extern void Mtx_TransposeToMtx44_p21(float dst_p21[4][4], const void *src_p21);
extern void Matrix4_PreMultiplyTranslation_p21(float dst_p21[4][4], float src_p21[4][4], float x_p21, float y_p21, float z_p21);
extern void Matrix4_Multiply_p21(float dst_p21[4][4], float a_p21[4][4], float b_p21[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose_p21(void *dst_p21, float src_p21[4][4]);
extern void Vec3_Copy_p21(void *dst_p21, const void *src_p21);
extern float FAbs_FloatAsDouble_p21(float x_p21);
extern void SpriteSlot_SetAnimFrameAndApplyScale_p21(void *slot_p21, int frame_p21, float scale_p21);
extern void SpriteSlot_SetScale_p21(void *slot_p21, float scale_p21);
extern void SpriteSlot_TickAnim_p21(void *slot_p21);
extern void JointByName_GetMatrix4x4Transposed_p21(float dst_p21[4][4], void *slot_p21, const unsigned char *name_p21);
static inline float Gabyou_HandHeight_p21(KartDriver_p21 *kart_p21)
{
switch ((unsigned int)kart_p21->chara_p21) {
case 0:
return 0.5f;
case 1:
return 0.5f;
case 2:
return 0.5f;
case 3:
return 0.3f;
case 4:
return 0.3f;
case 5:
return 0.3f;
case 6:
return 0.5f;
case 7:
return 0.2f;
case 8:
return 0.5f;
case 9:
return 0.5f;
case 10:
return 0.5f;
case 11:
return 0.5f;
case 12:
return 0.5f;
}
return 0.0f;
}
static inline float Gabyou_ClassScale_p21(KartDriver_p21 *kart_p21)
{
switch ((unsigned int)kart_p21->chara_p21) {
case 0:
return 1.0f;
case 1:
return 1.0f;
case 2:
return 1.0f;
case 3:
return 1.0f;
case 4:
return 1.0f;
case 5:
return 0.8f;
case 6:
return 1.0f;
case 7:
return 1.0f;
case 8:
return 1.0f;
case 9:
return 1.0f;
case 10:
return 1.0f;
case 11:
return 1.0f;
case 12:
return 1.0f;
}
return 0.0f;
}
void GabyouItem_BuildOrUpdateAttachTransform(float dst_p21[4][4], ItemObject_p21 *item_p21, KartDriver_p21 *kart_p21)
{
unsigned char *base_p21 = GabyouItem_BuildOrUpdateAttachTransform_rodata_8032D9C8_p21;
float m_p21[4][4];
float root_p21[4][4];
float mtx_p21[4][4];
float sm_p21[4][4];
Vec_p21 pos_p21;
Vec_p21 rot_p21;
Vec_p21 rootPos_p21;
Vec_p21 handPos_p21;
float scale_p21;
float frame_p21;
float a_p21;
float b_p21;
float t_p21;
float x_p21;
pos_p21 = *(Vec_p21 *)(base_p21 + 0x414);
if (kart_p21 != 0) {
Mtx44_GetTranslation_RowMajor_p21(&pos_p21, KartDriver_GetJointByIdx_p21(kart_p21, 0xC));
pos_p21.y_p21 += Gabyou_HandHeight_p21(kart_p21);
}
rot_p21 = *(Vec_p21 *)(base_p21 + 0x420);
if (kart_p21 != 0) {
rot_p21.y_p21 = Mtx44_GetYawOfPosZ_Padded_p21(KartDriver_GetKartRootMtx_p21(kart_p21));
}
scale_p21 = 1.0f;
if (kart_p21 != 0) {
scale_p21 = Gabyou_ClassScale_p21(kart_p21);
}
if (item_p21 == 0) {
Matrix4_Identity_p21(m_p21);
Mtx44_Scale_Uniform_p21(m_p21, m_p21, scale_p21);
Matrix4_PreMultiplyRotY_p21(m_p21, m_p21, rot_p21.y_p21);
Mtx44_Translate_p21(m_p21, m_p21, pos_p21);
Matrix4_Copy_p21(dst_p21, m_p21);
return;
}
item_p21->scale_p21 = scale_p21;
pos_p21.y_p21 += -1.5f * item_p21->scale_p21;
Vec3_Copy_p21(&item_p21->position_p21, &pos_p21);
Vec3_Copy_p21(&item_p21->rotation_p21, &rot_p21);
Mtx_TransposeToMtx44_p21(root_p21, KartDriver_GetKartRootMtx_p21(kart_p21));
Mtx44_GetTranslation_ColMajor_p21(&rootPos_p21, root_p21);
Mtx44_GetTranslation_RowMajor_p21(&handPos_p21, KartDriver_GetJointByIdx_p21(kart_p21, 0xC));
Matrix4_Copy_p21(mtx_p21, root_p21);
Matrix4_PreMultiplyTranslation_p21(mtx_p21, mtx_p21, -rootPos_p21.x_p21, -rootPos_p21.y_p21, -rootPos_p21.z_p21);
Mtx44_Translate_p21(mtx_p21, mtx_p21, handPos_p21);
Matrix4_Identity_p21(sm_p21);
Mtx44_Scale_Uniform_p21(sm_p21, sm_p21, item_p21->scale_p21);
Matrix4_PreMultiplyTranslation_p21(sm_p21, sm_p21, 0.0f, Gabyou_HandHeight_p21(kart_p21), 0.0f);
Matrix4_Multiply_p21(mtx_p21, sm_p21, mtx_p21);
DbgScene_CopyMatrix3x4Transpose_p21(item_p21->sprite_p21.matrix_p21, mtx_p21);
if (kart_p21 != 0) {
frame_p21 = kart_p21->a1E0_p21;
a_p21 = 78.0f * (frame_p21 / 60.0f);
x_p21 = item_p21->sprite_p21.frame_p21;
b_p21 = a_p21;
t_p21 = x_p21;
if (39.0f < a_p21) {
b_p21 = a_p21 - 39.0f;
}
if (39.0f < x_p21) {
t_p21 -= 39.0f;
}
if (FAbs_FloatAsDouble_p21(10.0f - t_p21) < 1.3000001f) {
if (FAbs_FloatAsDouble_p21(b_p21 - (1.3000001f + t_p21)) < 1.3000001f) {
SpriteSlot_SetAnimFrameAndApplyScale_p21(&item_p21->sprite_p21, (unsigned char)item_p21->sprite_p21.anim_p21, a_p21);
SpriteSlot_SetScale_p21(&item_p21->sprite_p21, 0.0f);
} else {
SpriteSlot_SetAnimFrameAndApplyScale_p21(&item_p21->sprite_p21, (unsigned char)item_p21->sprite_p21.anim_p21, 10.0f);
SpriteSlot_SetScale_p21(&item_p21->sprite_p21, 0.0f);
}
} else {
SpriteSlot_SetScale_p21(&item_p21->sprite_p21, 1.3000001f);
}
((ItemWorkCommon_p21 *)item_p21->work_p21)->u14_p21.f_p21 = frame_p21;
}
item_p21->sprite_p21.animated_p21 = 1;
SpriteSlot_TickAnim_p21(&item_p21->sprite_p21);
item_p21->sprite_p21.animated_p21 = 0;
JointByName_GetMatrix4x4Transposed_p21(dst_p21, &item_p21->sprite_p21, base_p21 + 0x678);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemObject_AllocGabyou.c (0x800dc418) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct GabyouSprite_p22 {
unsigned char pad000_p22[0x10];
int variant_p22;
unsigned char slotMode_p22;
unsigned char slot_p22[0x13];
unsigned char visible_p22;
unsigned char pad029_p22[0xC8 - 0x29];
unsigned char state_p22;
unsigned char pad0c9_p22[0x100 - 0xC9];
float field100_p22;
} GabyouSprite_p22;
extern GabyouSprite_p22 *ItemObject_AllocFromPool_p22(void (*update_p22)(void));
extern void fn_800D748C_p22(void);
extern void SpriteSlot_InitNonLoop_p22(void *slot_p22, int model_p22);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed_p22(void *slot_p22, int enabled_p22);
extern void SpriteSlot_SetAnimFrameAndApplyScale_p22(void *slot_p22, int frame_p22, float t_p22);
extern void SpriteSlot_SetScale_p22(void *slot_p22, float scale_p22);
GabyouSprite_p22 *ItemObject_AllocGabyou(void)
{
GabyouSprite_p22 *e_p22 = ItemObject_AllocFromPool_p22(fn_800D748C_p22);
if (e_p22 != 0) {
SpriteSlot_InitNonLoop_p22(&e_p22->slotMode_p22, 0x9C);
e_p22->slotMode_p22 = 4;
SpriteSlot_SetMatrixSourceEnabled_WithReseed_p22(&e_p22->slotMode_p22, 1);
if (e_p22->variant_p22 == 0) {
SpriteSlot_SetAnimFrameAndApplyScale_p22(&e_p22->slotMode_p22, 1, 0.0f);
} else {
SpriteSlot_SetAnimFrameAndApplyScale_p22(&e_p22->slotMode_p22, 0, 0.0f);
}
SpriteSlot_SetScale_p22(&e_p22->slotMode_p22, 1.3000001f);
e_p22->visible_p22 = 0;
e_p22->field100_p22 = 0.0f;
e_p22->state_p22 = 1;
}
return e_p22;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/FindNearestDriverWithinConeAndRadius.c (0x800dc4c8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus off
typedef struct Vec3_p23 {
float x_p23;
float y_p23;
float z_p23;
} Vec3_p23;
typedef struct RaceContextSlot_p23 {
unsigned int kind_p23;
unsigned char pad04_p23[0xB4 - 0x04];
void *driver_p23;
} RaceContextSlot_p23;
extern void *GetRaceContextPtr_p23(void);
extern RaceContextSlot_p23 *RaceContextSlot_GetIfAlive_p23(void *ctx_p23, int idx_p23);
extern void *KartDriver_GetKartRootMtx_p23(void *driver_p23);
extern void Mtx44_GetTranslation_RowMajor_p23(Vec3_p23 *out_p23, void *mtx_p23);
extern float Vec3_HorizontalYawTo_p23(const Vec3_p23 *from_p23, const Vec3_p23 *to_p23);
extern float BuildOrientationFromYaw_p23(float yaw_p23);
extern float FAbs_FloatAsDouble_p23(float x_p23);
extern float Vec3_HorizontalDistance_p23(const Vec3_p23 *a_p23, const Vec3_p23 *b_p23);
void *FindNearestDriverWithinConeAndRadius(const Vec3_p23 *pos_p23, void *exclude_p23, int byDistance_p23,
float yaw_p23, float cone_p23, float radius_p23)
{
void *best_p23 = 0;
float bestAngle_p23;
float bestDist_p23;
Vec3_p23 p_p23;
int i_p23;
for (i_p23 = 0; i_p23 < 0x80; i_p23++) {
RaceContextSlot_p23 *slot_p23 = RaceContextSlot_GetIfAlive_p23(GetRaceContextPtr_p23(), i_p23);
if (slot_p23 != 0 && (slot_p23->kind_p23 <= 3 || (int)slot_p23->kind_p23 == 6)) {
void *driver_p23 = slot_p23->driver_p23;
float angle_p23;
float dist_p23;
if (exclude_p23 != 0 && exclude_p23 == driver_p23) {
continue;
}
Mtx44_GetTranslation_RowMajor_p23(&p_p23, KartDriver_GetKartRootMtx_p23(driver_p23));
angle_p23 = FAbs_FloatAsDouble_p23(BuildOrientationFromYaw_p23(Vec3_HorizontalYawTo_p23(pos_p23, &p_p23) - yaw_p23));
dist_p23 = Vec3_HorizontalDistance_p23(pos_p23, &p_p23);
if (angle_p23 < cone_p23 && dist_p23 < radius_p23) {
if (best_p23 == 0 || (byDistance_p23 == 0 && angle_p23 < bestAngle_p23) ||
(byDistance_p23 != 0 && dist_p23 < bestDist_p23)) {
bestAngle_p23 = angle_p23;
best_p23 = driver_p23;
bestDist_p23 = dist_p23;
}
}
}
}
return best_p23;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/FinalLapCoinJump_CheckActiveForObject.c (0x800dc638) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
#pragma cplusplus off
struct Accessory_p24;
struct DriverTail_p24;
struct EffectState_p24;
struct HSD_JObj_p24;
struct ItemBehavior_p24;
struct ItemEffectBus_p24;
struct KartHelper_p24;
struct Normal3D_p24;
struct TireFX_p24;
typedef struct KartDriver_p24 KartDriver_p24;
struct KartDriver_p24 {
struct Normal3D_p24 *model_p24;
struct Normal3D_p24 *lodMid_p24;
struct Normal3D_p24 *lodFar_p24;
struct Normal3D_p24 *driver_p24;
struct Normal3D_p24 *animation_p24;
struct Normal3D_p24 *other_p24;
struct Normal3D_p24 *obj18_p24;
struct Normal3D_p24 *accessory_p24;
struct Normal3D_p24 *extra_p24;
struct Normal3D_p24 *parts_p24[49];
struct HSD_JObj_p24 *wheel_p24[4];
void *ground_p24[4];
void *joint108_p24;
void *engine_p24;
void *body_p24;
void *mufflerL_p24;
void *mufflerR_p24;
void *handNull_p24;
void *teresa_p24;
void *info_p24;
void *head_p24;
void *a12C_p24;
void *handGoo_p24;
void *handPa_p24;
void *a138_p24;
void *joint13C_p24;
void *joint140_p24;
void *joint144_p24;
void *joint148_p24;
void *joint14C_p24;
void *extraEnabled_p24;
void *joint154_p24;
void *joint158_p24;
void *joint15C_p24;
void *joint160_p24;
struct HSD_JObj_p24 *joint164_p24;
struct HSD_JObj_p24 *joint_168_p24;
struct HSD_JObj_p24 *joint16C_p24;
float baseRotZ_p24;
unsigned char showAccessory_p24;
unsigned char pad_175_p24[0x3];
int a178_p24;
void *matrixSource_p24;
unsigned char pad_180_p24[0x30];
int gapToNext_p24;
int gapToLeader_p24;
int wallHitTimer_p24;
int humanRank_p24;
unsigned char pad_1C0_p24[0x20];
float a1E0_p24;
unsigned char pad_1E4_p24[0x4];
int visible_p24;
unsigned char pad_1EC_p24[0x4];
long currentState_p24;
int slot_p24;
int chara_p24;
unsigned char pad_1FC_p24[0x8];
unsigned char flag204_p24;
unsigned char pad_205_p24[0x13];
int contextSlot_p24;
unsigned char pad_21C_p24[0x10];
int a22C_p24;
unsigned char pad_230_p24[0x8];
int visible_238_p24;
int airState_p24;
int lap_p24;
unsigned char pad_244_p24[0x4];
void *raceSlot_p24;
int a24C_p24;
unsigned char pad_250_p24[0x40];
int itemResult_p24;
unsigned char pad_294_p24[0x8];
struct Accessory_p24 *driver_29C_p24;
unsigned char pad_2A0_p24[0x10];
unsigned char a2B0_p24;
unsigned char noItems_p24;
unsigned char pad_2B2_p24[0x6];
unsigned char goalReached_p24;
unsigned char pad_2B9_p24[0x7];
long currentItemId_p24;
unsigned char pad_2C4_p24[0x8];
int coins_p24;
unsigned char forceDraw_p24;
unsigned char pad_2D1_p24[0xB];
void *seSlots_p24[10];
struct ItemEffectBus_p24 *itemBus_p24;
struct ItemBehavior_p24 *itemBehavior_p24;
struct TireFX_p24 *tireFX_p24;
unsigned char pad_310_p24[0x8];
float a318_p24;
float a31C_p24;
float a320_p24;
float a324_p24;
float a328_p24;
struct EffectState_p24 *a32C_p24;
unsigned char pad_330_p24[0x8];
float velocity_p24[3];
struct DriverTail_p24 *tail_p24;
unsigned char chargeIconPending_p24;
unsigned char pad_349_p24[0x13];
struct KartHelper_p24 *helper35C_p24;
struct KartHelper_p24 *helper360_p24;
void *itemSelect_p24;
unsigned char a368_p24;
unsigned char pad_369_p24[0xB];
int a374_p24;
struct KartHelper_p24 *helper378_p24;
unsigned char pad_37C_p24[0x4];
struct KartHelper_p24 *helper380_p24;
};
extern unsigned char g_finalLapCoinJumpEnabled_p24;
int FinalLapCoinJump_CheckActiveForObject(KartDriver_p24 *object_p24)
{
int active_p24;
if (object_p24 == 0) {
return 0;
}
if (object_p24 == 0) {
active_p24 = 0;
} else if (object_p24->visible_238_p24 != 0) {
active_p24 = 1;
} else {
active_p24 = 0;
}
if (active_p24) {
return g_finalLapCoinJumpEnabled_p24 != 0;
}
return 0;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/KartDriver_GetJoint13_WorldPos.c (0x800dc690) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern void *KartDriver_GetJointByIdx_p25(void *driver_p25, int idx_p25);
extern void Mtx44_GetTranslation_RowMajor_p25(float *out_p25, void *mtx_p25);
void KartDriver_GetJoint13_WorldPos(float *out_p25, void *driver_p25)
{
Mtx44_GetTranslation_RowMajor_p25(out_p25, KartDriver_GetJointByIdx_p25(driver_p25, 0xd));
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/KartDriver_TransformWorldToLocalY0.c (0x800dc6d0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p26 {
float x_p26;
float y_p26;
float z_p26;
} Vec3_p26;
extern float *KartDriver_GetKartRootMtx_p26(void *kart_p26);
extern void Mtx44_Inverse_GaussJordan_p26(float inv_p26[4][4], float m_p26[4][4]);
extern void Mtx44_TransformVec3_p26(Vec3_p26 *out_p26, float m_p26[4][4], Vec3_p26 v_p26);
extern void Mtx_TransposeToMtx44_p26(float out_p26[4][4], float *m_p26);
extern void Vec3_Copy_p26(Vec3_p26 *dst_p26, const Vec3_p26 *src_p26);
extern const float lbl_806D5AC8_p26;
void KartDriver_TransformWorldToLocalY0(Vec3_p26 *out_p26, const Vec3_p26 *world_p26, void *kart_p26)
{
float m_p26[4][4];
float inv_p26[4][4];
Vec3_p26 v_p26;
Vec3_Copy_p26(&v_p26, world_p26);
Mtx_TransposeToMtx44_p26(m_p26, KartDriver_GetKartRootMtx_p26(kart_p26));
Mtx44_Inverse_GaussJordan_p26(inv_p26, m_p26);
Mtx44_TransformVec3_p26(&v_p26, inv_p26, v_p26);
v_p26.x_p26 = lbl_806D5AC8_p26;
Mtx44_TransformVec3_p26(out_p26, m_p26, v_p26);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/KartCharacterParam.c (0x800dc784) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct KartCharacterView_p27 {
unsigned char pad00_p27[0x1F8];
unsigned int characterId_p27;
} KartCharacterView_p27;
extern const float lbl_806D5AB8_p27;
extern const float lbl_806D5ABC_p27;
extern const float lbl_806D5AC0_p27;
extern const float lbl_806D5AC8_p27;
extern const float lbl_806D5ACC_p27;
extern const float lbl_806D5AEC_p27;
extern const float lbl_806D5AF8_p27;
extern const float lbl_806D5B1C_p27;
extern const float lbl_806D5B20_p27;
extern const float lbl_806D5B4C_p27;
extern const float lbl_806D5B50_p27;
extern const float lbl_806D5B54_p27;
extern const float lbl_806D5B58_p27;
float KartCharacterParam_GetBoostFxSizeFactor(const KartCharacterView_p27* self_p27)
{
switch (self_p27->characterId_p27) {
case 0: return lbl_806D5AB8_p27;
case 1: return lbl_806D5AB8_p27;
case 2: return lbl_806D5ABC_p27;
case 3: return lbl_806D5AB8_p27;
case 4: return lbl_806D5AC0_p27;
case 5: return lbl_806D5AB8_p27;
case 6: return lbl_806D5AC0_p27;
case 7: return lbl_806D5AB8_p27;
case 8: return lbl_806D5AB8_p27;
case 9: return lbl_806D5AB8_p27;
case 10: return lbl_806D5AB8_p27;
case 11: return lbl_806D5AB8_p27;
case 12: return lbl_806D5AB8_p27;
default: return lbl_806D5AB8_p27;
}
}
float KartFxParam_GetConst1p5(void)
{
return lbl_806D5B4C_p27;
}
float KartCharacterParam_GetFxSizeFactor(const KartCharacterView_p27* self_p27)
{
switch (self_p27->characterId_p27) {
case 0: return lbl_806D5AB8_p27;
case 1: return lbl_806D5B50_p27;
case 2: return lbl_806D5ABC_p27;
case 3: return lbl_806D5AB8_p27;
case 4: return lbl_806D5B54_p27;
case 5: return lbl_806D5B58_p27;
case 6: return lbl_806D5B54_p27;
case 7: return lbl_806D5B50_p27;
case 8: return lbl_806D5AF8_p27;
case 9: return lbl_806D5AF8_p27;
case 10: return lbl_806D5AF8_p27;
case 11: return lbl_806D5B50_p27;
case 12: return lbl_806D5AF8_p27;
default: return lbl_806D5AB8_p27;
}
}
float KartCharacterParam_GetVfxBindHeightOffset(const KartCharacterView_p27* self_p27)
{
switch (self_p27->characterId_p27) {
case 0: return lbl_806D5ACC_p27;
case 1: return lbl_806D5ACC_p27;
case 2: return lbl_806D5ACC_p27;
case 3: return lbl_806D5B1C_p27;
case 4: return lbl_806D5B1C_p27;
case 5: return lbl_806D5B1C_p27;
case 6: return lbl_806D5ACC_p27;
case 7: return lbl_806D5B20_p27;
case 8: return lbl_806D5ACC_p27;
case 9: return lbl_806D5ACC_p27;
case 10: return lbl_806D5ACC_p27;
case 11: return lbl_806D5ACC_p27;
case 12: return lbl_806D5ACC_p27;
default: return lbl_806D5AC8_p27;
}
}
float KartCharacterParam_GetKinopioBoostBonus(const KartCharacterView_p27* self_p27)
{
switch (self_p27->characterId_p27) {
case 0: return lbl_806D5AB8_p27;
case 1: return lbl_806D5AB8_p27;
case 2: return lbl_806D5AB8_p27;
case 3: return lbl_806D5AB8_p27;
case 4: return lbl_806D5AB8_p27;
case 5: return lbl_806D5AEC_p27;
case 6: return lbl_806D5AB8_p27;
case 7: return lbl_806D5AB8_p27;
case 8: return lbl_806D5AB8_p27;
case 9: return lbl_806D5AB8_p27;
case 10: return lbl_806D5AB8_p27;
case 11: return lbl_806D5AB8_p27;
case 12: return lbl_806D5AB8_p27;
default: return lbl_806D5AC8_p27;
}
}
int KartCharacterParam_GetIdentityIndex(const KartCharacterView_p27* self_p27)
{
switch (self_p27->characterId_p27) {
case 0: return 0;
case 1: return 1;
case 2: return 2;
case 3: return 3;
case 4: return 4;
case 5: return 5;
case 6: return 6;
case 7: return 7;
case 8: return 8;
case 9: return 9;
case 10: return 10;
case 11: return 11;
case 12: return 12;
default: return 0;
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

