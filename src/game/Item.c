/* 29 TUs merged by tools/merge_tus.py, .text 0x800d8e20..0x800dca70.
 * Each section is the preprocessed original TU. Names keep a _pN suffix only
 * where the parts declare them differently (types defined in several parts,
 * callees with differing prototypes); tools/extab_user_renames.json maps those
 * symbols back. */
/* ==== game/Item_ComputeBiasedTargetPos.c (0x800d8e20) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
typedef struct Vec_p28 {
float x;
float y;
float z;
} Vec_p28;
extern unsigned char *DrawEffect_SpawnDirect_p28(void *callback);
extern void DrawEffect_Free(void *e);
extern void VfxSlot_BindResource(void *slot, int res);
extern void VfxSlot_BindResourceEx(void *slot, unsigned int res, int flags);
extern void VfxSlot_SetMatrixSourceEnabled(void *slot, int enabled);
extern void VfxSlot_SetPositionFromVec_p28(void *slot, const Vec_p28 *pos);
extern void VfxSlot_SetRotationZ(void *slot, float angle);
extern void VfxSlot_SetRotationXYZFromVec_p28(void *slot, const Vec_p28 *rot);
extern void VfxSlot_SetRotationXYZ(void *slot, float x, float y, float z);
extern float BuildOrientationFromYaw(float yaw);
extern void Mtx_TransposeToMtx44_p28(float dst[4][4], const void *src);
extern void Matrix4_Identity(float m[4][4]);
extern void Matrix4_PreMultiplyTranslation_p28(float dst[4][4], float src[4][4], float x, float y, float z);
extern void Matrix4_Multiply_p28(float a[4][4], float b[4][4], float out[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose_p28(void *dst, float src[4][4]);
extern unsigned char FinalLapCoinJump_CheckActiveForObject_p28(void *driver);
extern void VfxSlot_SetScaleUniform(void *slot, float scale);
extern void *KartDriver_GetKartRootMtx_p28(void *driver);
extern void Mtx44_GetTranslation_RowMajor_p28(Vec_p28 *out, void *mtx);
extern void Vec3_Copy_p28(Vec_p28 *dst, const Vec_p28 *src);
extern void Vec3_Add_DestFirst_p28(Vec_p28 *dst, const Vec_p28 *a, const Vec_p28 *b);
extern void Vec3_Subtract_DestFirst_p28(Vec_p28 *dst, const Vec_p28 *a, const Vec_p28 *b);
extern float Vec3_Magnitude_Wrapper_p28(const Vec_p28 *v);
extern void Vec3_Scale_p28(Vec_p28 *dst, const Vec_p28 *src, float scale);
extern float Rand_RangeFloat(float lo, float hi);
extern void Vec2_RotateX_p28(Vec_p28 *out, const Vec_p28 *in, float angle);
extern void Vec2_RotateY_p28(Vec_p28 *out, const Vec_p28 *in, float angle);
extern void Vec2_RotateZ_p28(Vec_p28 *out, const Vec_p28 *in, float angle);
extern void GetSpawnPosition_p28(Vec_p28 *out, float x, float y, float z);
extern void *KartDriver_GetJointByIdx_p28(void *driver, int idx);
static inline void DrawEffect_TickTimer_p28(unsigned int *t)
{
if (*t != 0) {
(*t)--;
}
}
extern float Vec3_HorizontalMagnitude_p28(const Vec_p28 *v);
extern void Vec3_ScaleXZ_p28(Vec_p28 *dst, const Vec_p28 *src, float s);
void Item_ComputeBiasedTargetPos(Vec_p28 *out, const Vec_p28 *target, unsigned char *driver)
{
Vec_p28 kartPos;
Vec_p28 d;
float mag;
float k;
Mtx44_GetTranslation_RowMajor_p28(&kartPos, KartDriver_GetKartRootMtx_p28(driver));
Vec3_Subtract_DestFirst_p28(&d, target, &kartPos);
mag = Vec3_HorizontalMagnitude_p28(&d);
switch (*(unsigned int *)(driver + 0x1F8)) {
case 0: k = 1.0f; break;
case 1: k = 1.0f; break;
case 2: k = 1.1f; break;
case 3: k = 1.0f; break;
case 4: k = 1.2f; break;
case 5: k = 1.0f; break;
case 6: k = 1.2f; break;
case 7: k = 1.0f; break;
case 8: k = 1.0f; break;
case 9: k = 1.0f; break;
case 10: k = 1.0f; break;
case 11: k = 1.0f; break;
case 12: k = 1.0f; break;
default: k = 1.0f; break;
}
k = 15.0f * k;
if (mag) {
mag = 1.0f / mag;
Vec3_ScaleXZ_p28(&d, &d, mag * k);
} else {
GetSpawnPosition_p28(&d, 0.0f, d.y, k);
}
Vec3_Add_DestFirst_p28(out, &kartPos, &d);
}
#pragma use_lmw_stmw reset
#pragma exceptions reset
/* ==== game/Vec3_AddNormalizedXZ.c (0x800d8f6c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3f {
float x;
float y;
float z;
} Vec3f;
static inline float MathInline_sqrtf(float x)
{
volatile float y;
if (x > 0.0f) {
double guess = __frsqrte(x);
guess = 0.5 * guess * (3.0 - x * (guess * guess));
guess = 0.5 * guess * (3.0 - x * (guess * guess));
guess = 0.5 * guess * (3.0 - x * (guess * guess));
y = (float)(x * guess);
return y;
}
return x;
}
extern float Vec3_Magnitude_Wrapper_p0(const Vec3f *);
extern void Vec3_Scale_p0(Vec3f *out, const Vec3f *v, float s);
extern void Vec3_Add_DestFirst_p0(Vec3f *out, const Vec3f *a, const Vec3f *b);
void Vec3_AddNormalizedXZ(void *owner, Vec3f *pos, const Vec3f *dir)
{
Vec3f step;
float mag;
if (owner == 0) {
return;
}
mag = Vec3_Magnitude_Wrapper_p0(dir);
if (!mag) {
return;
}
Vec3_Scale_p0(&step, dir, 0.5f * (1.0f / mag));
step.y = (0.0f);
Vec3_Add_DestFirst_p0(pos, pos, &step);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Item.c (0x800d8ff0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef unsigned char u8;
typedef struct Vec3_p1 {
float x;
float y;
float z;
} Vec3_p1;
typedef struct KartDriverView {
char pad0[0x1F4];
int mode;
char pad1F8[0x40];
int finalLapJump;
char pad23C[0xCC];
void *itemDispatcher;
} KartDriverView;
typedef struct ItemView {
char pad0[8];
int alias;
char padC[0x94];
Vec3_p1 velocity;
float yaw;
float pitch;
char padB4[4];
Vec3_p1 position;
float tetherAlpha;
char padC8[0xC0];
KartDriverView *driver;
} ItemView;
extern void *KartDriver_GetKartRootMtx_p1(KartDriverView *driver);
extern void Mtx44_GetTranslation_RowMajor_p1(Vec3_p1 *out, void *mtx);
extern void Vec3_Subtract_DestFirst_p1(Vec3_p1 *out, const Vec3_p1 *a, const Vec3_p1 *b);
extern void Vec3_Copy_p1(Vec3_p1 *out, const Vec3_p1 *in);
extern void GetSpawnPosition_p1(Vec3_p1 *out, float x, float y, float z);
extern float Vec3_Magnitude_Wrapper_p1(Vec3_p1 *v);
extern void Vec3_Scale_p1(Vec3_p1 *out, const Vec3_p1 *in, float scale);
extern u8 g_finalLapCoinJumpEnabled;
extern int ItemAlias_HitRemapLookup(int alias);
extern int ItemAlias_DestToSource(int alias, int zero);
extern u8 ItemAliasTable_LookupSlotIndex(u8 source);
extern void *KartDriver_GetJointByIdx_p1(KartDriverView *driver, int index);
extern float BuildOrientationFromYaw(float angle);
void Item_PrepareHitRebound(ItemView *item, Vec3_p1 *rebound, Vec3_p1 *oldPosition,
int *state)
{
Vec3_p1 kartPosition;
int allowed;
int finalLap;
if (item == 0) {
return;
}
Mtx44_GetTranslation_RowMajor_p1(
&kartPosition, KartDriver_GetKartRootMtx_p1(item->driver));
Vec3_Subtract_DestFirst_p1(&item->velocity, &item->velocity, &item->position);
Vec3_Subtract_DestFirst_p1(&item->velocity, &item->velocity, &item->position);
Vec3_Copy_p1(oldPosition, &item->position);
GetSpawnPosition_p1(&item->position, (0.0f), (0.0f),
(0.0f));
Vec3_Subtract_DestFirst_p1(rebound, &item->velocity, &kartPosition);
Vec3_Scale_p1(rebound, rebound,
(13.0f) * ((1.0f) / Vec3_Magnitude_Wrapper_p1(rebound)));
if (item->driver == 0) {
allowed = 0;
} else {
switch (item->driver->mode) {
case 0: allowed = 1; break;
case 1: allowed = 1; break;
case 2: allowed = 1; break;
case 3: allowed = 1; break;
default:
allowed = 0;
break;
}
}
if (allowed != 0) {
*state = 6;
} else {
*state = 0;
}
if (item->driver == 0) {
finalLap = 0;
} else {
if (item->driver == 0) {
finalLap = 0;
} else if (item->driver->finalLapJump != 0) {
finalLap = 1;
} else {
finalLap = 0;
}
if (finalLap != 0) {
if (g_finalLapCoinJumpEnabled != 0) {
finalLap = 1;
} else {
finalLap = 0;
}
} else {
finalLap = 0;
}
}
if ((u8)finalLap != 0) {
*state = 0;
}
}

#pragma cplusplus on

class ItemDispatcher {
public:
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void dispatch(int alias, int zero);
};
extern "C"{
int Item_AdvanceTetherToJoint13(ItemView *item, float *progress,
float tetherScale, float yawStep,
float pitchStep)
{
Vec3_p1 jointPosition;
KartDriverView *driver;
int alias;
void *dispatcher;
if (item == 0) {
return 1;
}
if ((1.0f) == *progress) {
return 1;
}
*progress += (0.02f);
if ((1.0f) < *progress) {
*progress = (1.0f);
item->tetherAlpha = (0.0f);
alias = ItemAlias_HitRemapLookup(item->alias);
driver = item->driver;
if (driver != 0 && alias != -1) {
if (ItemAliasTable_LookupSlotIndex(
(u8)ItemAlias_DestToSource(alias, 0)) < 0x44) {
dispatcher = driver->itemDispatcher;
((ItemDispatcher *)dispatcher)->dispatch(alias, 0);
}
}
return 1;
}
Mtx44_GetTranslation_RowMajor_p1(
&jointPosition, KartDriver_GetJointByIdx_p1(item->driver, 13));
Vec3_Subtract_DestFirst_p1(&item->position, &jointPosition, &item->velocity);
Vec3_Scale_p1(&item->position, &item->position, *progress);
item->tetherAlpha = tetherScale * ((1.0f) - *progress);
item->yaw = BuildOrientationFromYaw(item->yaw + yawStep);
item->pitch = BuildOrientationFromYaw(item->pitch + pitchStep);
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
float x;
float y;
float z;
} Vec_p2;
extern unsigned char *DrawEffect_SpawnDirect_p2(void *callback);
extern void DrawEffect_Free(void *e);
extern void VfxSlot_BindResource(void *slot, int res);
extern void VfxSlot_BindResourceEx(void *slot, unsigned int res, int flags);
extern void VfxSlot_SetMatrixSourceEnabled(void *slot, int enabled);
extern void VfxSlot_SetPositionFromVec_p2(void *slot, const Vec_p2 *pos);
extern void VfxSlot_SetRotationZ(void *slot, float angle);
extern void VfxSlot_SetRotationXYZFromVec_p2(void *slot, const Vec_p2 *rot);
extern void VfxSlot_SetRotationXYZ(void *slot, float x, float y, float z);
extern float BuildOrientationFromYaw(float yaw);
extern void Mtx_TransposeToMtx44_p2(float dst[4][4], const void *src);
extern void Matrix4_Identity(float m[4][4]);
extern void Matrix4_PreMultiplyTranslation_p2(float dst[4][4], float src[4][4], float x, float y, float z);
extern void Matrix4_Multiply_p2(float a[4][4], float b[4][4], float out[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose_p2(void *dst, float src[4][4]);
extern unsigned char FinalLapCoinJump_CheckActiveForObject_p2(void *driver);
extern void VfxSlot_SetScaleUniform(void *slot, float scale);
extern void *KartDriver_GetKartRootMtx_p2(void *driver);
extern void Mtx44_GetTranslation_RowMajor_p2(Vec_p2 *out, void *mtx);
extern void Vec3_Copy_p2(Vec_p2 *dst, const Vec_p2 *src);
extern void Vec3_Add_DestFirst_p2(Vec_p2 *dst, const Vec_p2 *a, const Vec_p2 *b);
extern void Vec3_Subtract_DestFirst_p2(Vec_p2 *dst, const Vec_p2 *a, const Vec_p2 *b);
extern float Vec3_Magnitude_Wrapper_p2(const Vec_p2 *v);
extern void Vec3_Scale_p2(Vec_p2 *dst, const Vec_p2 *src, float scale);
extern float Rand_RangeFloat(float lo, float hi);
extern void Vec2_RotateX_p2(Vec_p2 *out, const Vec_p2 *in, float angle);
extern void Vec2_RotateY_p2(Vec_p2 *out, const Vec_p2 *in, float angle);
extern void Vec2_RotateZ_p2(Vec_p2 *out, const Vec_p2 *in, float angle);
extern void GetSpawnPosition_p2(Vec_p2 *out, float x, float y, float z);
extern void *KartDriver_GetJointByIdx_p2(void *driver, int idx);
static inline void DrawEffect_TickTimer_p2(unsigned int *t)
{
if (*t != 0) {
(*t)--;
}
}
extern float FAbs_FloatAsDouble_p2(float x);
extern float Vec3_HorizontalMagnitude_p2(const Vec_p2 *v);
extern void Vec3_ScaleXZ_p2(Vec_p2 *out, const Vec_p2 *in, float s);
int Item_OrbitAnchorKart(unsigned char *self, Vec_p2 *off, void *keep, float dYaw, float dPitch)
{
unsigned char *anchor;
int lost;
if (self == 0) {
return;
}
anchor = (unsigned char *)(*(unsigned char **)(self + (0x9C))) ;
if (anchor == 0 || off == 0) {
lost = 1;
} else {
Vec_p2 tmp;
float inner;
float outer;
float target;
float h;
float len;
Vec3_Copy_p2(&tmp, (Vec_p2 *)(anchor + 0xA0));
h = (5e+01f) * *(float *)(anchor + 0xC4);
{

inner = (1e+01f) * *(float *)(anchor + 0xC4) * *(float *)(anchor + 0x10C);
outer = (4e+01f) * *(float *)(anchor + 0xC4) * *(float *)(anchor + 0x10C);
}
if (FAbs_FloatAsDouble_p2(h - off->y) < (1.0f)) {
off->y = h;
} else if (off->y < h) {
off->y += (1.0f);
} else {
off->y -= (1.0f);
}
target = inner + off->y * ((outer - inner) / h);
len = Vec3_HorizontalMagnitude_p2(off);
Vec3_ScaleXZ_p2(off, off, (1.0f) / len);
if (FAbs_FloatAsDouble_p2(target - len) < (0.5f)) {
if (off && off && off) {
}
} else if (len < target) {
target = len;
target += (0.5f);
} else {
target = len;
target -= (0.5f);
}
Vec3_ScaleXZ_p2(off, off, target);
Vec2_RotateY_p2(off, off, (0.31415918f));
if ((int)*(unsigned char *)(anchor + 0xC8) == 2) {
lost = 1;
} else {
lost = 0;
}
}
if (lost || keep == 0) {
(*(float *)(self + (0x2C))) -= (0.05f);
if ((*(float *)(self + (0x2C))) < 0.0f) {
(*(float *)(self + (0x2C))) = 0.0f;
return 1;
}
}
Vec3_Add_DestFirst_p2(((Vec_p2 *)(self + (0xA0))) , (Vec_p2 *)((unsigned char *)(*(unsigned char **)(self + (0x9C))) + 0xA0), off);
(*(float *)(self + (0xAC))) = BuildOrientationFromYaw((*(float *)(self + (0xAC))) + dYaw);
(*(float *)(self + (0xB0))) = BuildOrientationFromYaw((*(float *)(self + (0xB0))) + dPitch);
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
float x;
float y;
float z;
} Vec3_p3;
typedef struct ItemMotionView {
char pad0[8];
int alias;
char padC[0x94];
Vec3_p3 position;
char padAC[0xC];
Vec3_p3 velocity;
float scale;
char padC8[0xA0];
unsigned int wallResponseMode;
char pad16C[0x18];
void *voiceDriver;
} ItemMotionView;
extern void *WarpDashMgr_GetInstance(unsigned char side);
extern int WarpZone_FindContaining(void *manager, float x, float y, float z);
extern int WarpZone_FindContainingOBB(void *manager, float x, float y, float z);
extern signed char ItemObject_GetGroundTypeAt_p3(Vec3_p3 *position, float *groundY, int mode);
extern void Vec3_Add_DestFirst_p3(Vec3_p3 *out, const Vec3_p3 *a, const Vec3_p3 *b);
extern void Vec3_Subtract_DestFirst_p3(Vec3_p3 *out, const Vec3_p3 *a, const Vec3_p3 *b);
extern float Vec3_ToPitch_p3(const Vec3_p3 *v);
extern float Vec3_Magnitude_Wrapper_p3(const Vec3_p3 *v);
extern void Vec3_Scale_p3(Vec3_p3 *out, const Vec3_p3 *in, float scale);
int Item_AdvanceProjectileGravity(ItemMotionView *item, float *height,
float targetHeight, float heightStep,
float gravity)
{
Vec3_p3 nextPosition;
Vec3_p3 groundPosition;
float groundY;
void *manager;
float pitch;
float speed;
float inverseLength;
if (item == 0) {
goto null_item;
}
manager = WarpDashMgr_GetInstance(0);
if (WarpZone_FindContaining(manager, item->position.x, item->position.y,
item->position.z) != -1) {
return 0;
}
if (WarpZone_FindContainingOBB(manager, item->position.x, item->position.y,
item->position.z) != -1) {
return 0;
}
Vec3_Add_DestFirst_p3(&nextPosition, &item->position, &item->velocity);
groundPosition = nextPosition;
if (ItemObject_GetGroundTypeAt_p3(&groundPosition, &groundY, 0) != 0) {
if (*height < targetHeight) {
*height += heightStep;
if (targetHeight < *height) {
*height = targetHeight;
}
} else {
*height -= heightStep;
if (*height < targetHeight) {
*height = targetHeight;
}
}
nextPosition.y = groundY + *height;
Vec3_Subtract_DestFirst_p3(&nextPosition, &nextPosition, &item->position);
pitch = Vec3_ToPitch_p3(&nextPosition);
if (Vec3_ToPitch_p3(&item->velocity) < pitch) {
item->velocity.y += gravity;
if ((0.0f) < item->velocity.y) {
item->velocity.y *= (0.8f);
}
} else {
speed = Vec3_Magnitude_Wrapper_p3(&item->velocity);
inverseLength = (1.0f) / Vec3_Magnitude_Wrapper_p3(&nextPosition);
Vec3_Scale_p3(&item->velocity, &nextPosition,
inverseLength * speed);
}
return 1;
}
return 0;
null_item:
return (int)item;
}
int Item_AdvanceFallingDrop(ItemMotionView *item, int *landed, float *outGroundY,
float clearance)
{
Vec3_p3 groundPosition;
float groundY;
void *manager;
float minimumY;
if (item == 0) {
goto null_item;
}
manager = WarpDashMgr_GetInstance(0);
if (WarpZone_FindContaining(manager, item->position.x, item->position.y,
item->position.z) != -1) {
return 0;
}
if (WarpZone_FindContainingOBB(manager, item->position.x, item->position.y,
item->position.z) != -1) {
return 0;
}
groundPosition = item->position;
if (ItemObject_GetGroundTypeAt_p3(&groundPosition, &groundY, 0) != 0) {
if (item->position.y + item->velocity.y <
(minimumY = clearance * item->scale + groundY)) {
item->position.y = minimumY;
if (landed != 0) {
*landed = 1;
}
} else {
if (landed != 0) {
*landed = 0;
}
}
if (outGroundY != 0) {
*outGroundY = groundY;
}
return 1;
}
return 0;
null_item:
return (int)item;
}
int Item_AdvanceProjectileSimple(ItemMotionView *item, float *height,
float targetHeight, float heightStep)
{
Vec3_p3 nextPosition;
Vec3_p3 groundPosition;
float groundY;
void *manager;
float speed;
float inverseLength;
if (item == 0) {
return 0;
}
manager = WarpDashMgr_GetInstance(0);
if (WarpZone_FindContaining(manager, item->position.x, item->position.y,
item->position.z) != -1) {
return 0;
}
if (WarpZone_FindContainingOBB(manager, item->position.x, item->position.y,
item->position.z) != -1) {
return 0;
}
Vec3_Add_DestFirst_p3(&nextPosition, &item->position, &item->velocity);
groundPosition = nextPosition;
if (ItemObject_GetGroundTypeAt_p3(&groundPosition, &groundY, 0) != 0) {
if (*height < targetHeight) {
*height += heightStep;
if (targetHeight < *height) {
*height = targetHeight;
}
} else {
*height -= heightStep;
if (*height < targetHeight) {
*height = targetHeight;
}
}
nextPosition.y = groundY + *height;
Vec3_Subtract_DestFirst_p3(&nextPosition, &nextPosition, &item->position);
speed = Vec3_Magnitude_Wrapper_p3(&item->velocity);
inverseLength = (1.0f) / Vec3_Magnitude_Wrapper_p3(&nextPosition);
Vec3_Scale_p3(&item->velocity, &nextPosition,
inverseLength * speed);
return 1;
}
return 0;
}
extern void SoundMgr_PlaySE_Positional_p3(unsigned int sound, const Vec3_p3 *position,
int mode);
extern void DrawEffect_TrailDot_Spawn(const Vec3_p3 *position, const Vec3_p3 *velocity,
signed char effect, const Vec3_p3 *normal);
extern void Vec3_OrthoProjectThenScaleByLen(Vec3_p3 *out, const Vec3_p3 *velocity,
const Vec3_p3 *normal);
extern float Vec3_ToYaw_p3(const Vec3_p3 *v);
extern float BuildOrientationFromYaw(float yaw);
extern float FAbs_FloatAsDouble_p3(float value);
extern void Vec2_RotateY_p3(Vec3_p3 *out, const Vec3_p3 *in, float angle);
extern unsigned char ItemObject_RaycastWallStub_p3(Vec3_p3 *from, Vec3_p3 *to,
Vec3_p3 *hitPosition, Vec3_p3 *normal);
extern void Vec3_Copy_p3(Vec3_p3 *out, const Vec3_p3 *in);
extern int Voice_TryEnqueueAnnouncerByPhase(void *driver);
void Item_BounceOffWall(ItemMotionView *item, const Vec3_p3 *normal,
unsigned int sound, signed char effect,
float horizontalScale, float verticalVelocity)
{
Vec3_p3 soundPosition;
Vec3_p3 effectPosition;
Vec3_p3 effectVelocity;
Vec3_p3 effectNormal;
Vec3_p3 incomingVelocity;
Vec3_p3 wallNormal;
float wallYaw;
float yawDifference;
if (item == 0) {
return;
}
soundPosition = item->position;
SoundMgr_PlaySE_Positional_p3(sound, &soundPosition, 0);
effectNormal = *normal;
effectVelocity = item->velocity;
effectPosition = item->position;
DrawEffect_TrailDot_Spawn(&effectPosition, &effectVelocity, effect,
&effectNormal);
wallNormal = *normal;
incomingVelocity = item->velocity;
Vec3_OrthoProjectThenScaleByLen(&item->velocity, &incomingVelocity,
&wallNormal);
item->velocity.y = verticalVelocity;
item->velocity.x *= horizontalScale;
item->velocity.z *= horizontalScale;
wallYaw = BuildOrientationFromYaw((3.141592f) + Vec3_ToYaw_p3(normal));
yawDifference = BuildOrientationFromYaw(Vec3_ToYaw_p3(&item->velocity) - wallYaw);
if ((1.0471973f) < FAbs_FloatAsDouble_p3(yawDifference)) {
if ((0.0f) < yawDifference) {
yawDifference = BuildOrientationFromYaw(yawDifference - (1.0471973f));
} else {
yawDifference = BuildOrientationFromYaw((1.0471973f) + yawDifference);
}
Vec2_RotateY_p3(&item->velocity, &item->velocity, -yawDifference);
}
}
int Item_CheckWallCollision(ItemMotionView *item, Vec3_p3 *outNormal,
Vec3_p3 *outHitPosition)
{
Vec3_p3 nextPosition;
Vec3_p3 normal;
Vec3_p3 hitPosition;
Vec3_p3 rayFrom;
Vec3_p3 rayTo;
Vec3_p3 incomingVelocity;
Vec3_p3 wallNormal;
if (item == 0) {
return 0;
}
Vec3_Add_DestFirst_p3(&nextPosition, &item->position, &item->velocity);
rayTo = nextPosition;
rayFrom = item->position;
if (ItemObject_RaycastWallStub_p3(&rayFrom, &rayTo, &hitPosition, &normal) != 0) {
if (item->wallResponseMode != 0) {
wallNormal = normal;
incomingVelocity = item->velocity;
Vec3_OrthoProjectThenScaleByLen(&item->velocity, &incomingVelocity,
&wallNormal);
return 0;
}
if (outNormal != 0) {
Vec3_Copy_p3(outNormal, &normal);
}
if (outHitPosition != 0) {
Vec3_Copy_p3(outHitPosition, &hitPosition);
}
if (item->alias != 0x3E && item->alias != 0x87 && item->alias != 0x2F) {
Voice_TryEnqueueAnnouncerByPhase(item->voiceDriver);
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
void Item_DecayVelocityScalar(void *item, float scalar)
{
if (item != 0) {
float *velocity = (float *)((char *)item + 0xC4);
*velocity = (0.9f) * *velocity + (0.1f) * scalar;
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
float x;
float y;
float z;
} Vec3_p5;
typedef struct Float3 {
float value[3];
} Float3;
typedef struct ItemHomingView {
char pad0[0xA0];
Vec3_p5 position;
char padAC[0xC];
Vec3_p5 velocity;
char padC4[0xA4];
void *targetDriver;
char pad16C[0x18];
void *ownerDriver;
} ItemHomingView;
typedef struct RaceSlotView {
int type;
char pad4[0xB0];
void *driver;
} RaceSlotView;
extern float Vec3_ToYaw_p5(const Vec3_p5 *v);
extern void *KartDriver_GetKartRootMtx_p5(void *driver);
extern void Mtx44_GetTranslation_RowMajor_p5(Vec3_p5 *out, const void *matrix);
extern float Vec3_HorizontalYawTo_p5(const Vec3_p5 *from, const Vec3_p5 *to);
extern void GetSpawnPosition_p5(Vec3_p5 *out, float x, float y, float z);
extern void Vec2_RotateY_p5(Vec3_p5 *out, const Vec3_p5 *in, float yaw);
extern void Vec3_Add_DestFirst_p5(Vec3_p5 *out, const Vec3_p5 *a, const Vec3_p5 *b);
extern unsigned char ItemObject_RaycastWallStub_p5(Vec3_p5 *from, Vec3_p5 *to,
Vec3_p5 *hit, Vec3_p5 *normal);
extern float BuildOrientationFromYaw(float yaw);
extern void *GetRaceContextPtr(void);
extern RaceSlotView *RaceContextSlot_GetIfAlive_p5(void *context, int index);
extern float FAbs_FloatAsDouble_p5(float value);
extern float Vec3_HorizontalDistance_p5(const Vec3_p5 *a, const Vec3_p5 *b);
extern Float3 Item_HomingScanAndSteer_rodata_8032DDC4[];
extern Float3 Item_HomingScanAndSteer_rodata_8032DDD0[];
static inline float ItemHoming_GetTargetYaw(const Vec3_p5 *origin, void *driver)
{
Vec3_p5 targetPosition;
Mtx44_GetTranslation_RowMajor_p5(&targetPosition,
KartDriver_GetKartRootMtx_p5(driver));
return Vec3_HorizontalYawTo_p5(origin, &targetPosition);
}
static inline void *ItemHoming_FindTarget(Vec3_p5 *scanOrigin, void *owner, float currentYaw)
{
void *bestDriver;
int index;
void *driver;
float bestAngle;
float angle;
Vec3_p5 candidatePosition;
bestDriver = 0;
index = 0;
for (; index < 128; index++) {
RaceSlotView *slot = RaceContextSlot_GetIfAlive_p5(GetRaceContextPtr(), index);
if (slot != 0 && ((unsigned int)slot->type <= 3 || slot->type == 6)) {
driver = slot->driver;
if (owner == 0 || owner != driver) {
float distance;
Mtx44_GetTranslation_RowMajor_p5(&candidatePosition,
KartDriver_GetKartRootMtx_p5(driver));
angle = FAbs_FloatAsDouble_p5(BuildOrientationFromYaw(
Vec3_HorizontalYawTo_p5(scanOrigin, &candidatePosition) - currentYaw));
distance = Vec3_HorizontalDistance_p5(scanOrigin, &candidatePosition);
if (angle < (0.785398f) && distance < (3e+02f) &&
(bestDriver == 0 || angle < bestAngle)) {
bestDriver = driver;
bestAngle = angle;
}
}
}
}
return bestDriver;
}
void Item_HomingScanAndSteer(ItemHomingView *item, float *yaw, int scanEnabled)
{
Vec3_p5 origin;
Vec3_p5 avoidTo;
Vec3_p5 avoidFrom;
Vec3_p5 scanOrigin;
Vec3_p5 directTo;
Vec3_p5 directFrom;
Float3 turnFactors;
Float3 probeDistances;
Vec3_p5 avoidNormal;
Vec3_p5 avoidHit;
Vec3_p5 avoidProbe;
Vec3_p5 directNormal;
Vec3_p5 directHit;
Vec3_p5 directProbe;
float currentYaw;
float adjustment;
if (item == 0) {
return;
}
if (yaw != 0) {
currentYaw = *yaw;
} else {
currentYaw = Vec3_ToYaw_p5(&item->velocity);
}
origin = item->position;
if (item->targetDriver != 0) {
{
float targetYaw = ItemHoming_GetTargetYaw(&origin, item->targetDriver);
GetSpawnPosition_p5(&directProbe, (0.0f), (0.0f), (15.0f));
Vec2_RotateY_p5(&directProbe, &directProbe, targetYaw);
Vec3_Add_DestFirst_p5(&directProbe, &origin, &directProbe);
directTo = directProbe;
directFrom = origin;
if (ItemObject_RaycastWallStub_p5(&directFrom, &directTo,
&directHit, &directNormal) == 0) {
adjustment = BuildOrientationFromYaw(targetYaw - currentYaw);
goto steer;
}
}
} else if (scanEnabled != 0) {
scanOrigin = origin;
item->targetDriver = ItemHoming_FindTarget(&scanOrigin, item->ownerDriver, currentYaw);
}
if (item->targetDriver != 0) {
int index;
float *probeDistance;
float *turnFactor;
probeDistance = probeDistances.value;
turnFactor = turnFactors.value;
for (index = 0; index < 3; index++, probeDistance++, turnFactor++) {
probeDistances = Item_HomingScanAndSteer_rodata_8032DDC4[0];
turnFactors = Item_HomingScanAndSteer_rodata_8032DDD0[0];
GetSpawnPosition_p5(&avoidProbe, (0.0f), (0.0f),
*probeDistance);
Vec2_RotateY_p5(&avoidProbe, &avoidProbe, BuildOrientationFromYaw(
(0.017453289f) * ((45.0f) * *turnFactor) + currentYaw));
Vec3_Add_DestFirst_p5(&avoidProbe, &origin, &avoidProbe);
avoidTo = avoidProbe;
avoidFrom = origin;
if (ItemObject_RaycastWallStub_p5(&avoidFrom, &avoidTo,
&avoidHit, &avoidNormal) != 0) {
float relativeYaw;
currentYaw -= Vec3_ToYaw_p5(&avoidNormal);
relativeYaw = BuildOrientationFromYaw(currentYaw);
if ((0.0f) < BuildOrientationFromYaw(currentYaw)) {
adjustment = BuildOrientationFromYaw((1.570796f) - relativeYaw);
} else {
adjustment = BuildOrientationFromYaw((-1.570796f) - relativeYaw);
}
goto steer;
}
}
}
adjustment = (0.0f);
steer:
if (adjustment) {
Vec2_RotateY_p5(&item->velocity, &item->velocity, adjustment);
if (yaw != 0) {
*yaw = Vec3_ToYaw_p5(&item->velocity);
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
float x;
float y;
float z;
} Vec3_p6;
typedef struct ItemAccelerationView {
char pad0[0xB0];
float yaw;
char padB4[4];
Vec3_p6 velocity;
} ItemAccelerationView;
extern float Vec3_Magnitude_Wrapper_p6(const Vec3_p6 *v);
extern void Vec3_Scale_p6(Vec3_p6 *out, const Vec3_p6 *in, float scale);
extern void GetSpawnPosition_p6(Vec3_p6 *out, float x, float y, float z);
extern void Vec2_RotateY_p6(Vec3_p6 *out, const Vec3_p6 *in, float yaw);
void Item_AccelClampVelocity(ItemAccelerationView *item, float maxSpeed,
float increment)
{
float speed;
float nextSpeed;
float inverseSpeed;
if (item == 0) {
return;
}
speed = Vec3_Magnitude_Wrapper_p6(&item->velocity);
nextSpeed = speed + increment;
if (maxSpeed < nextSpeed) {
nextSpeed = maxSpeed;
}
if ((0.0f) < nextSpeed) {
if ((0.0f) < speed) {
inverseSpeed = (1.0f) / speed;
Vec3_Scale_p6(&item->velocity, &item->velocity,
inverseSpeed * nextSpeed);
} else {
GetSpawnPosition_p6(&item->velocity, (0.0f), (0.0f),
nextSpeed);
Vec2_RotateY_p6(&item->velocity, &item->velocity, item->yaw);
}
} else {
GetSpawnPosition_p6(&item->velocity, (0.0f), (0.0f),
(0.0f));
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
float x;
float y;
float z;
} Vec3_p7;
typedef struct ItemLaunchView {
unsigned char pad00[0x2C];
float launchScalar;
unsigned char pad30[0x70];
Vec3_p7 position;
unsigned char padAC[4];
float yaw;
unsigned char padB4[4];
Vec3_p7 velocity;
unsigned char padC4[0xC0];
void *kart;
unsigned char pad188[8];
Vec3_p7 direction;
} ItemLaunchView;
extern float Vec3_ToYaw_p7(const Vec3_p7 *v);
extern float Vec3_Magnitude_Wrapper_p7(const Vec3_p7 *v);
extern void Vec3_Scale_p7(Vec3_p7 *out, const Vec3_p7 *in, float scale);
extern void GetSpawnPosition_p7(Vec3_p7 *out, float x, float y, float z);
extern void Vec2_RotateY_p7(Vec3_p7 *out, const Vec3_p7 *in, float angle);
extern void Vec2_RotateX_p7(Vec3_p7 *out, const Vec3_p7 *in, float angle);
extern void Vec3_Subtract_DestFirst_p7(Vec3_p7 *out, const Vec3_p7 *a, const Vec3_p7 *b);
extern void Vec3_Add_DestFirst_p7(Vec3_p7 *out, const Vec3_p7 *a, const Vec3_p7 *b);
extern signed char ItemObject_GetGroundTypeAt_p7(Vec3_p7 position, float *height, int mode);
extern const float *KartDriver_GetJointByIdx_p7(void *kart, int index);
extern const float *KartDriver_GetKartRootMtx_p7(void *kart);
extern void Mtx44_GetTranslation_RowMajor_p7(Vec3_p7 *out, const float *matrix);
extern void Vec3_Copy_p7(Vec3_p7 *out, const Vec3_p7 *in);
extern void Mtx_TransposeToMtx44_p7(float *out, const float *in);
extern void Mtx44_Inverse_GaussJordan_p7(float *out, const float *in);
extern void Mtx44_TransformVec3_p7(Vec3_p7 *out, const float *matrix, const Vec3_p7 *in);
static inline void BendLaunchVelocity(Vec3_p7 *velocity, Vec3_p7 position,
float yaw, float length, float bend)
{
Vec3_p7 probe;
float heightA, heightB;
GetSpawnPosition_p7(velocity, (0.0f), (0.0f), length);
Vec2_RotateY_p7(velocity, velocity, yaw);
if (ItemObject_GetGroundTypeAt_p7(position, &heightA, 0) != 0) {
GetSpawnPosition_p7(&probe, (0.0f), (0.0f), (2e+01f));
Vec2_RotateY_p7(&probe, &probe, yaw);
Vec3_Add_DestFirst_p7(&probe, &position, &probe);
if (ItemObject_GetGroundTypeAt_p7(probe, &heightB, 0) != 0) {
float reciprocal;
heightA = position.y - heightA;
probe.y = heightB + heightA;
Vec3_Subtract_DestFirst_p7(velocity, &probe, &position);
reciprocal = (1.0f) / Vec3_Magnitude_Wrapper_p7(velocity);
Vec3_Scale_p7(velocity, velocity, length * reciprocal);
}
}
heightA = Vec3_ToYaw_p7(velocity);
Vec2_RotateY_p7(velocity, velocity, -heightA);
Vec2_RotateX_p7(velocity, velocity, bend);
Vec2_RotateY_p7(velocity, velocity, heightA);
}
static inline void ClampLaunchPosition(ItemLaunchView *self, void *kart, Vec3_p7 position,
float *matrix, float *inverse)
{
Vec3_p7 localPosition;
Vec3_p7 transformCopy1;
Vec3_p7 transformCopy2;
Vec3_Copy_p7(&localPosition, &position);
Mtx_TransposeToMtx44_p7(matrix, KartDriver_GetKartRootMtx_p7(kart));
Mtx44_Inverse_GaussJordan_p7(inverse, matrix);
transformCopy1 = localPosition;
Mtx44_TransformVec3_p7(&localPosition, inverse, &transformCopy1);
localPosition.x = (0.0f);
transformCopy2 = localPosition;
Mtx44_TransformVec3_p7(&self->position, matrix, &transformCopy2);
}
void Item_InitLaunchFromKart(ItemLaunchView *self, const Vec3_p7 *origin,
float distance, float bend)
{
float inverse[16];
float matrix[16];
Vec3_p7 jointRelative;
if (self != 0) {
self->launchScalar = (1.0f);
self->yaw = Vec3_ToYaw_p7(&self->direction);
if (origin != 0) {
Mtx44_GetTranslation_RowMajor_p7(&jointRelative,
KartDriver_GetJointByIdx_p7(self->kart, 12));
Vec3_Subtract_DestFirst_p7(&jointRelative, &jointRelative, origin);
Vec2_RotateY_p7(&jointRelative, &jointRelative, -self->yaw);
if (jointRelative.z < 0.0f)
jointRelative.z = 0.0f;
BendLaunchVelocity(&self->velocity, self->position, self->yaw,
distance + jointRelative.z, bend);
} else {
BendLaunchVelocity(&self->velocity, self->position, self->yaw,
distance, bend);
}
{
void *kart = self->kart;
ClampLaunchPosition(self, kart, self->position, matrix, inverse);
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
float x;
float y;
float z;
} Vec3_p8;
typedef float Matrix4[4][4];
typedef float Matrix3x4[3][4];
typedef struct ItemFlyingRenderView {
char pad0[0x2C];
float renderBlend;
char pad30[0x18];
Matrix3x4 renderMatrix;
char pad78[0x28];
Vec3_p8 position;
char padAC[0x18];
float scale;
char padC8[0xBC];
void *driver;
} ItemFlyingRenderView;
extern void GabyouItem_BuildOrUpdateAttachTransform_p8(Matrix4 out,
void *attachment,
void *driver);
extern void Matrix4_Identity(Matrix4 out);
extern void Mtx44_Scale_Uniform_p8(Matrix4 out, const Matrix4 in, float scale);
extern void Matrix4_PreMultiplyRotY_p8(Matrix4 out, const Matrix4 in, float yaw);
extern void Matrix4_PreMultiplyTranslation_p8(Matrix4 out, const Matrix4 in,
float x, float y, float z);
extern void Matrix4_Multiply_p8(Matrix4 out, const Matrix4 a, const Matrix4 b);
extern void DbgScene_CopyMatrix3x4Transpose_p8(Matrix3x4 out, const Matrix4 in);
extern void Mtx44_GetTranslation_RowMajor_p8(Vec3_p8 *out, const Matrix3x4 in);
void Item_RenderFlyingFromKart(ItemFlyingRenderView *item, void *attachment,
int mode, float height, float yaw, float scale)
{
Matrix4 attachmentTransform;
Matrix4 localTransform;
if (item == 0) {
return;
}
switch (mode) {
case 0:
break;
case 1:
item->renderBlend += (0.1f);
if (1.0f < item->renderBlend) {
item->renderBlend = 1.0f;
}
break;
}
item->scale = scale;
GabyouItem_BuildOrUpdateAttachTransform_p8(attachmentTransform, attachment,
item->driver);
Matrix4_Identity(localTransform);
Mtx44_Scale_Uniform_p8(localTransform, localTransform, item->scale);
Matrix4_PreMultiplyRotY_p8(localTransform, localTransform, yaw);
Matrix4_PreMultiplyTranslation_p8(localTransform, localTransform,
(0.0f), height * item->scale,
(0.0f));
Matrix4_Multiply_p8(attachmentTransform, localTransform, attachmentTransform);
DbgScene_CopyMatrix3x4Transpose_p8(item->renderMatrix, attachmentTransform);
Mtx44_GetTranslation_RowMajor_p8(&item->position, item->renderMatrix);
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
float x;
float y;
float z;
} Vec3_p9;
typedef float Matrix3x4[3][4];
typedef struct KartDriverCharacterView_p9 {
char pad0[0x1F8];
unsigned int characterId;
} KartDriverCharacterView_p9;
typedef struct ItemRenderStateView {
char pad0[0x18];
float blend;
char pad1C[0x18];
Matrix3x4 matrix;
} ItemRenderStateView;
typedef struct ItemCharacterRenderView {
char pad0[0x14];
ItemRenderStateView render;
char pad78[0x28];
Vec3_p9 position;
char padAC[0x18];
float scale;
char padC8[0xBC];
KartDriverCharacterView_p9 *driver;
} ItemCharacterRenderView;
extern void KartDriver_BuildJoint12EulerTransform(ItemRenderStateView *render,
KartDriverCharacterView_p9 *driver, const Vec3_p9 *offset, const Vec3_p9 *euler,
float scale);
extern void Mtx44_GetTranslation_RowMajor_p9(Vec3_p9 *out, const Matrix3x4 matrix);
void Item_RenderCharacterScaledFromJoint12(ItemCharacterRenderView *item,
Vec3_p9 offset, Vec3_p9 euler, int mode, float scale)
{
Vec3_p9 offsetCopy;
Vec3_p9 eulerCopy;
float characterScale;
if (item == 0) {
return;
}
switch (mode) {
case 0:
break;
case 1:
item->render.blend += (0.1f);
if (1.0f < item->render.blend) {
item->render.blend = 1.0f;
}
break;
}
switch (item->driver->characterId) {
case 0: characterScale = (1.0f); break;
case 1: characterScale = (1.0f); break;
case 2: characterScale = (1.0f); break;
case 3: characterScale = (1.0f); break;
case 4: characterScale = (1.0f); break;
case 5: characterScale = (0.8f); break;
case 6: characterScale = (1.0f); break;
case 7: characterScale = (1.0f); break;
case 8: characterScale = (1.0f); break;
case 9: characterScale = (1.0f); break;
case 10: characterScale = (1.0f); break;
case 11: characterScale = (1.0f); break;
case 12: characterScale = (1.0f); break;
default: characterScale = (0.0f); break;
}
item->scale = scale * characterScale;
eulerCopy = euler;
offsetCopy = offset;
KartDriver_BuildJoint12EulerTransform(&item->render, item->driver,
&offsetCopy, &eulerCopy, item->scale);
Mtx44_GetTranslation_RowMajor_p9(&item->position, item->render.matrix);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemHandheldRender.c (0x800da890) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p10 {
float x;
float y;
float z;
} Vec3_p10;
typedef float Matrix4[4][4];
typedef float Matrix3x4[3][4];
typedef struct KartDriverCharacterView_p10 {
char pad0[0x1F8];
unsigned int characterId;
} KartDriverCharacterView_p10;
typedef struct ItemHandheldRenderView {
char pad0[0x2C];
float blend;
char pad30[0x18];
Matrix3x4 matrix;
char pad78[0x28];
Vec3_p10 position;
char padAC[0x18];
float scale;
char padC8[0xBC];
KartDriverCharacterView_p10 *driver;
} ItemHandheldRenderView;
extern Matrix3x4 *KartDriver_GetKartRootMtx_p10(KartDriverCharacterView_p10 *);
extern Matrix3x4 *KartDriver_GetJointByIdx_p10(KartDriverCharacterView_p10 *, int);
extern void Mtx_TransposeToMtx44_p10(Matrix4 out, const Matrix3x4 in);
extern void Mtx44_GetTranslation_ColMajor_p10(Vec3_p10 *, const Matrix4);
extern void Mtx44_GetTranslation_RowMajor_p10(Vec3_p10 *, const Matrix3x4);
extern void Matrix4_Copy_p10(Matrix4 out, const Matrix4 in);
extern void Matrix4_PreMultiplyTranslation_p10(Matrix4 out, const Matrix4 in,
float x, float y, float z);
extern void Mtx44_Translate_p10(Matrix4 out, const Matrix4 in, const Vec3_p10 *);
extern void Matrix4_Identity(Matrix4);
extern void Matrix4_PreMultiplyRotX(Matrix4 out, const Matrix4 in, float);
extern void Matrix4_PreMultiplyRotZ(Matrix4 out, const Matrix4 in, float);
extern void Matrix4_PreMultiplyRotY_p10(Matrix4 out, const Matrix4 in, float);
extern void Matrix4_Multiply_p10(Matrix4 out, const Matrix4 a, const Matrix4 b);
extern void Mtx44_Scale_Uniform_p10(Matrix4 out, const Matrix4 in, float);
extern void DbgScene_CopyMatrix3x4Transpose_p10(Matrix3x4 out, const Matrix4 in);
void Item_RenderHandheldByCharacter(ItemHandheldRenderView *item,
const Vec3_p10 *offset, const Vec3_p10 *rotation,
int mode, float baseScale)
{
Matrix4 root;
Matrix4 work;
Matrix4 local;
Vec3_p10 rootPosition;
Vec3_p10 jointPosition;
Vec3_p10 translation;
float characterScale;
float height;
float renderScale;

float scale;
if (item == 0) return;
switch (item->driver->characterId) {
case 0: characterScale = (1.0f); break;
case 1: characterScale = (1.0f); break;
case 2: characterScale = (1.0f); break;
case 3: characterScale = (1.0f); break;
case 4: characterScale = (1.0f); break;
case 5: characterScale = (0.8f); break;
case 6: characterScale = (1.0f); break;
case 7: characterScale = (1.0f); break;
case 8: characterScale = (1.0f); break;
case 9: characterScale = (1.0f); break;
case 10: characterScale = (1.0f); break;
case 11: characterScale = (1.0f); break;
case 12: characterScale = (1.0f); break;
default: characterScale = (0.0f); break;
}
scale = baseScale * characterScale;
switch (mode) {
case 0: item->scale = scale; break;
case 1:
item->blend += (0.1f);
if ((1.0f) < item->blend) item->blend = (1.0f);
item->scale = scale;
break;
case 2:
item->scale += scale / (1e+01f);
if (scale < item->scale) item->scale = scale;
break;
}
Mtx_TransposeToMtx44_p10(root, *KartDriver_GetKartRootMtx_p10(item->driver));
Mtx44_GetTranslation_ColMajor_p10(&rootPosition, root);
Mtx44_GetTranslation_RowMajor_p10(&jointPosition,
*KartDriver_GetJointByIdx_p10(item->driver, 12));
Matrix4_Copy_p10(work, root);
Matrix4_PreMultiplyTranslation_p10(work, work,
-rootPosition.x, -rootPosition.y, -rootPosition.z);
translation = jointPosition;
Mtx44_Translate_p10(work, work, &translation);
Matrix4_Identity(local);
Matrix4_PreMultiplyRotX(local, local, rotation->x);
Matrix4_PreMultiplyRotZ(local, local, rotation->z);
Matrix4_PreMultiplyRotY_p10(local, local, rotation->y);
switch (item->driver->characterId) {
case 0: height = (0.5f); break;
case 1: height = (0.5f); break;
case 2: height = (0.5f); break;
case 3: height = (0.3f); break;
case 4: height = (0.3f); break;
case 5: height = (0.3f); break;
case 6: height = (0.5f); break;
case 7: height = (0.2f); break;
case 8: height = (0.5f); break;
case 9: height = (0.5f); break;
case 10: height = (0.5f); break;
case 11: height = (0.5f); break;
case 12: height = (0.5f); break;
default: height = (0.0f); break;
}
renderScale = item->scale;
Matrix4_PreMultiplyTranslation_p10(local, local,
offset->x * renderScale, offset->y * renderScale + height,
offset->z * renderScale);
Matrix4_Multiply_p10(work, local, work);
Matrix4_Identity(local);
Mtx44_Scale_Uniform_p10(local, local, item->scale);
Matrix4_Multiply_p10(work, local, work);
DbgScene_CopyMatrix3x4Transpose_p10(item->matrix, work);
Mtx44_GetTranslation_RowMajor_p10(&item->position, item->matrix);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/GabyouItem.c (0x800dabbc) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p11 {
float x;
float y;
float z;
} Vec3_p11;
typedef struct Item {
unsigned char pad0[8];
int id;
unsigned char padc[4];
int variant;
unsigned char sprite[0x14];
unsigned char visible;
unsigned char pad29[3];
float scale;
unsigned char pad30[0x3C - 0x30];
unsigned char x3c;
unsigned char pad3d[0x48 - 0x3D];
float transform[3][4];
unsigned char pad78[0x8C - 0x78];
unsigned char flags8c;
char tracking;
char hit;
unsigned char pad8f;
Vec3_p11 impulse;
struct Item *anchor;
Vec3_p11 pos;
Vec3_p11 rotation;
Vec3_p11 velocity;
float param;
signed char phase, subphase, step, reason;
} Item;
typedef struct State {
unsigned char count;
unsigned char pad1[3];
unsigned int timer;
unsigned int x8, xc, x10;
float height;
float lift;
float gravity;
float wobble;
unsigned char pad24[0x34 - 0x24];
Vec3_p11 delta;
unsigned char pad40[0x7C - 0x40];
int counter;
unsigned char pad80[0x98 - 0x80];
void *owner;
void *target;
signed char action;
} State;
typedef struct HandDriver { unsigned char pad[0x1f8]; unsigned int kind; } HandDriver;
typedef struct GabyouHandItem {
unsigned char pad0[0x2c]; float growth;
unsigned char pad30[0x18]; float matrix[3][4];
unsigned char pad78[0x28]; Vec3_p11 position;
unsigned char padac[0x18]; float scale;
unsigned char padc8[0xbc]; HandDriver *driver;
} GabyouHandItem;
extern void *KartDriver_GetKartRootMtx_p11(void *);
extern void *KartDriver_GetJointByIdx_p11(void *, int);
extern void Mtx_TransposeToMtx44_p11(float [4][4], void *);
extern void Mtx44_GetTranslation_ColMajor_p11(Vec3_p11 *, float [4][4]);
extern void Mtx44_GetTranslation_RowMajor_p11(Vec3_p11 *, void *);
extern void Matrix4_Copy_p11(float [4][4], float [4][4]);
extern void Matrix4_PreMultiplyTranslation_p11(float [4][4], float [4][4], float, float, float);
extern void Mtx44_Translate_p11(float [4][4], float [4][4], Vec3_p11);
extern void Matrix4_Identity(float [4][4]);
extern void Matrix4_PreMultiplyRotY_p11(float [4][4], float [4][4], float);
extern void Matrix4_Multiply_p11(float [4][4], float [4][4], float [4][4]);
extern void Mtx44_Scale_Uniform_p11(float [4][4], float [4][4], float);
extern void DbgScene_CopyMatrix3x4Transpose_p11(void *, float [4][4]);
static inline void GabyouItem_Grow(GabyouHandItem *item, float rate)
{
float maximum = 1.0f;
item->growth += rate;
if (maximum < item->growth) item->growth = maximum;
}

#pragma exceptions on

void GabyouItem_BuildLocalTransformFromHandJoint(GabyouHandItem *item, int mode, float height, float yaw, float scale)
{
float root[4][4];
float local[4][4];
float adjust[4][4];
Vec3_p11 rootPos;
Vec3_p11 handPos;
float factor;
float offset;
if (item) {
switch (mode) {
case 0: break;
case 1:
GabyouItem_Grow(item, 0.1f);
break;
}
switch (item->driver->kind) {
case 0: factor = (1.0f); break;
case 1: factor = (1.0f); break;
case 2: factor = (1.0f); break;
case 3: factor = (1.0f); break;
case 4: factor = (1.0f); break;
case 5: factor = (0.8f); break;
case 6: factor = (1.0f); break;
case 7: factor = (1.0f); break;
case 8: factor = (1.0f); break;
case 9: factor = (1.0f); break;
case 10: factor = (1.0f); break;
case 11: factor = (1.0f); break;
case 12: factor = (1.0f); break;
default: factor = (0.0f); break;
}
item->scale = scale * factor;
Mtx_TransposeToMtx44_p11(root, KartDriver_GetKartRootMtx_p11(item->driver));
Mtx44_GetTranslation_ColMajor_p11(&rootPos, root);
Mtx44_GetTranslation_RowMajor_p11(&handPos, KartDriver_GetJointByIdx_p11(item->driver, 12));
Matrix4_Copy_p11(local, root);
Matrix4_PreMultiplyTranslation_p11(local, local, -rootPos.x, -rootPos.y, -rootPos.z);
Mtx44_Translate_p11(local, local, handPos);
Matrix4_Identity(adjust);
switch (item->driver->kind) {
case 0: offset = (0.5f); break;
case 1: offset = (0.5f); break;
case 2: offset = (0.5f); break;
case 3: offset = (0.3f); break;
case 4: offset = (0.3f); break;
case 5: offset = (0.3f); break;
case 6: offset = (0.5f); break;
case 7: offset = (0.2f); break;
case 8: offset = (0.5f); break;
case 9: offset = (0.5f); break;
case 10: offset = (0.5f); break;
case 11: offset = (0.5f); break;
case 12: offset = (0.5f); break;
default: offset = (0.0f); break;
}
Matrix4_PreMultiplyTranslation_p11(adjust, adjust, (0.0f), height * item->scale + offset, (0.0f));
Matrix4_PreMultiplyRotY_p11(adjust, adjust, yaw);
Matrix4_Multiply_p11(local, adjust, local);
Matrix4_Identity(adjust);
Mtx44_Scale_Uniform_p11(adjust, adjust, item->scale);
Matrix4_Multiply_p11(local, adjust, local);
DbgScene_CopyMatrix3x4Transpose_p11(item->matrix, local);
Mtx44_GetTranslation_RowMajor_p11(&item->position, item->matrix);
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
typedef struct ItemOwner {
unsigned char pad[0x344];
void *categoryBudget;
} ItemOwner;
typedef struct ItemObject_p12 {
unsigned char pad_00[8];
int category;
unsigned char pad_0C[0x178];
ItemOwner *owner;
} ItemObject_p12;
extern void ItemCategoryBudget_Decrement(void *budget, int category);
void ItemObject_DecrementCategoryBudget(ItemObject_p12 *item) {
if (item != 0) {
ItemCategoryBudget_Decrement(item->owner->categoryBudget, item->category);
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemHitPropagation.c (0x800daebc) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct HitVec3 {
float x;
float y;
float z;
} HitVec3;
typedef struct HitMtx44 { float m[16]; } HitMtx44;
typedef struct HitEffectBus {
unsigned char pad_00[0x10];
unsigned long long flags;
} HitEffectBus;
typedef struct HitDriver {
unsigned char pad_00[0x304];
HitEffectBus *effects;
} HitDriver;
typedef struct HitKartObject {
unsigned char pad_00[0x304];
HitEffectBus *effects;
} HitKartObject;
typedef struct HitRaceSlot {
int kind;
unsigned char pad_04[0xB0];
HitDriver *driver;
} HitRaceSlot;
typedef struct HitItem HitItem;
struct HitItem {
signed char state;
unsigned char pad_001[0x7];
int kind;
unsigned char pad_00C[0x10];
unsigned char kind_01C;
unsigned char pad_01D[0x83];
HitVec3 position;
unsigned char pad_0AC[0x18];
float radiusScale;
};
typedef struct HitDescriptor {
unsigned char pad_00[8];
float radius;
unsigned char pad_0C[8];
} HitDescriptor;
extern void *GetRaceContextPtr(void);
extern HitRaceSlot *RaceContextSlot_GetIfAlive_p13(void *context, int index);
extern void ItemHit_Dispatch(HitItem *item, signed char mode,
const HitVec3 *position, HitDriver *driver);
extern void ItemEffectBus_OrMask(HitEffectBus *effects, unsigned long long mask);
extern const void *KartDriver_GetKartRootMtx_p13(HitDriver *driver);
extern void Mtx_TransposeToMtx44_p13(HitMtx44 *dest, const void *source);
extern void Mtx44_TransformVec3_p13(HitVec3 *dest, const HitMtx44 *matrix,
const HitVec3 *source);
extern float fn_800D3184(const HitVec3 *a, const HitVec3 *b);
extern HitDescriptor g_itemDescriptorTable[];
extern const HitVec3 Item_PropagateHitToDriversInRadius_rodata_8032DDF4;
static inline unsigned char HitEffect_HasProtected(const HitEffectBus *effects)
{
unsigned char result;
if ((effects->flags & 0x0080000000000000ULL) == 0) {
result = 0;
} else {
result = 1;
}
return result;
}
static inline int HitDriver_Classify(const HitKartObject *kart)
{
const HitEffectBus *effects = kart->effects;
if (HitEffect_HasProtected(effects)) {
return 2;
}
if ((effects->flags & 0x0100000000000000ULL) != 0) {
return 2;
}
if ((effects->flags & 0x40ULL) != 0) {
return 2;
}
if ((effects->flags & 0x400ULL) != 0) {
return 3;
}
if ((effects->flags & 0x80ULL) != 0) {
return 5;
}
return 1;
}
void Item_PropagateHitToAllDrivers(HitItem *item, HitDriver *excluded)
{
int i;
for (i = 0; i < 128; i++) {
HitRaceSlot *slot = RaceContextSlot_GetIfAlive_p13(GetRaceContextPtr(), i);
HitDriver *driver;
int classification;
if (slot == 0) {
continue;
}
if ((unsigned int)slot->kind <= 3 || slot->kind == 6) {
driver = slot->driver;
if (excluded != 0 && excluded == driver) {
continue;
}
classification = HitDriver_Classify((const HitKartObject *)driver);
switch (classification) {
case 1:
ItemHit_Dispatch(item, 0, &item->position, driver);
break;
case 2:
if (driver->effects != 0) {
ItemEffectBus_OrMask(driver->effects, 0x8000000000000000ULL);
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
void Item_PropagateHitToDriversInRadius(HitItem *item, HitDriver *excluded)
{
int i;
HitDriver *driver;
HitMtx44 matrix;
HitVec3 position;
HitVec3 origin;
float radius;
if (item == 0) {
return;
}
radius = item->radiusScale * g_itemDescriptorTable[item->kind_01C].radius;
radius = (5.0f) + radius;
for (i = 0; i < 128; i++) {
HitRaceSlot *slot = RaceContextSlot_GetIfAlive_p13(GetRaceContextPtr(), i);
int classification;
if (slot == 0) {
continue;
}
if ((unsigned int)slot->kind <= 3 || slot->kind == 6) {
driver = slot->driver;
if (excluded != 0 && excluded == driver) {
continue;
}
Mtx_TransposeToMtx44_p13(&matrix, KartDriver_GetKartRootMtx_p13(driver));
position = Item_PropagateHitToDriversInRadius_rodata_8032DDF4;
origin = position;
Mtx44_TransformVec3_p13(&position, &matrix, &origin);
if (fn_800D3184(&item->position, &position) < radius) {
classification = HitDriver_Classify((const HitKartObject *)driver);
switch (classification) {
case 1:
ItemHit_Dispatch(item, 0, &position, driver);
break;
case 2:
if (driver->effects != 0) {
ItemEffectBus_OrMask(driver->effects, 0x8000000000000000ULL);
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
typedef struct HomingState {
unsigned char active;
unsigned char pad_01[0x9B];
void *target;
} HomingState;
typedef struct ItemObject_p14 {
signed char inUse;
unsigned char pad_01[7];
int kind;
int released;
unsigned char pad_10[0xB8];
unsigned char homingMode;
unsigned char pad_C9[0x23];
HomingState homing;
unsigned char pad_18C[0x60];
} ItemObject_p14;
extern ItemObject_p14 g_itemObjectManager[0x100];
static inline ItemObject_p14 *find_homing(ItemObject_p14 *self, void *target) {
int i;
for (i = 0; i < 0x100; i++) {
ItemObject_p14 *item = &g_itemObjectManager[i];
if (item->inUse && item->released == 0 && item != self) {
unsigned char kind = item->kind;
if ((unsigned char)(kind - 0x2E) <= 2 || kind == 0x31) {
HomingState *homing = &item->homing;
if ((int)item->homingMode == 1 && homing->target == target &&
homing->active != 0) {
return item;
}
}
}
}
return 0;
}
void ItemObject_TargetFirstHomingMatch(ItemObject_p14 *self, void *target) {
ItemObject_p14 *item = find_homing(self, target);
if (item != 0) {
item->pad_18C[0] = 1;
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
float x;
float y;
float z;
} Vec3_p15;
typedef struct ItemExplosionView {
unsigned char pad00[0xA0];
Vec3_p15 position;
unsigned char padAC[4];
float yaw;
unsigned char padB4[4];
Vec3_p15 direction;
unsigned char padC4[0xC0];
void* driver;
unsigned char pad188[8];
Vec3_p15 orientation;
} ItemExplosionView;
typedef struct ExplosionEffectView {
unsigned char pad00[0x8C];
Vec3_p15 position;
unsigned char pad98[0xC];
Vec3_p15 velocity;
unsigned char padB0[0x6C];
void* driver;
Vec3_p15 localPosition;
unsigned char pad12C[0x65];
unsigned char active;
} ExplosionEffectView;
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
extern float Rand_RangeFloat(float, float);
extern void Effect_ExplosionPiece_Update(void);
extern void Effect_KartJoint12_3Stage_Update(void);
extern ExplosionEffectView* DrawEffect_SpawnDirect_p15(void (*)(void));
extern const void* KartDriver_GetKartRootMtx_p15(void*);
extern void Mtx_TransposeToMtx44_p15(float [4][4], const void*);
extern void Mtx44_Inverse_GaussJordan_p15(float [4][4], const float [4][4]);
extern void Mtx44_TransformVec3_p15(Vec3_p15*, const float [4][4], const Vec3_p15*);
extern void SoundMgr_PlaySE_Positional_p15(int, const Vec3_p15*, int);
void Item_SpawnGroundExplosionAndFX(ItemExplosionView* self)
{
float inverseMatrix[4][4];
Vec3_p15 origin, transformPosition, soundPosition, secondPosition, firstPosition, probe;
float secondHeight, firstHeight;
float yaw;
ExplosionEffectView* effect;
int i;
if (self != 0) {
self->yaw = Vec3_ToYaw_p15(&self->orientation);
yaw = self->yaw;
origin = self->position;
GetSpawnPosition_p15(&self->direction, (0.0f), (0.0f), (1e+01f));
Vec2_RotateY_p15(&self->direction, &self->direction, yaw);
firstPosition = origin;
if (ItemObject_GetGroundTypeAt_p15(&firstPosition, &firstHeight, 0) != 0) {
GetSpawnPosition_p15(&probe, (0.0f), (0.0f), (2e+01f));
Vec2_RotateY_p15(&probe, &probe, yaw);
Vec3_Add_DestFirst_p15(&probe, &origin, &probe);
secondPosition = probe;
if (ItemObject_GetGroundTypeAt_p15(&secondPosition, &secondHeight, 0) != 0) {
firstHeight = origin.y - firstHeight;
probe.y = secondHeight + firstHeight;
Vec3_Subtract_DestFirst_p15(&self->direction, &probe, &origin);
Vec3_Scale_p15(&self->direction, &self->direction,
(1e+01f) * ((1.0f) / Vec3_Magnitude_Wrapper_p15(&self->direction)));
}
}
firstHeight = Vec3_ToYaw_p15(&self->direction);
Vec2_RotateY_p15(&self->direction, &self->direction, -firstHeight);
Vec2_RotateX_p15(&self->direction, &self->direction, (-0.26179934f));
Vec2_RotateY_p15(&self->direction, &self->direction, firstHeight);
for (i = 0; i < 6; ++i) {
effect = DrawEffect_SpawnDirect_p15(Effect_ExplosionPiece_Update);
if (effect != 0) {
Vec3_Copy_p15(&effect->position, &self->position);
GetSpawnPosition_p15(&effect->velocity, (0.0f), (0.0f), (1.0f));
Vec2_RotateX_p15(&effect->velocity, &effect->velocity,
(0.017453289f) * Rand_RangeFloat((-1.8e+02f), (1.8e+02f)));
Vec2_RotateY_p15(&effect->velocity, &effect->velocity,
(0.017453289f) * Rand_RangeFloat((-1.8e+02f), (1.8e+02f)));
effect->active = 1;
effect->driver = self->driver;
GetSpawnPosition_p15(&effect->localPosition, (1.0f), (1.0f), (1.0f));
}
}
effect = DrawEffect_SpawnDirect_p15(Effect_KartJoint12_3Stage_Update);
if (effect != 0) {
Mtx_TransposeToMtx44_p15(inverseMatrix, KartDriver_GetKartRootMtx_p15(self->driver));
Mtx44_Inverse_GaussJordan_p15(inverseMatrix, inverseMatrix);
transformPosition = self->position;
Mtx44_TransformVec3_p15(&effect->localPosition, inverseMatrix, &transformPosition);
effect->driver = self->driver;
}
soundPosition = self->position;
SoundMgr_PlaySE_Positional_p15(0x62, &soundPosition, 0);
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemObject_DispatchVtable1C_IfBoundedItem.cpp (0x800db6bc) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus on
class ItemBehavior {
public:
virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual int GetState();
virtual void Dispatch(int id, int arg);
};
struct Accessory;
struct DriverTail;
struct EffectState;
struct HSD_JObj;
struct ItemBehavior;
struct ItemEffectBus;
struct KartHelper;
struct Normal3D;
struct TireFX;
typedef struct KartDriver_p16 KartDriver_p16;
struct KartDriver_p16 {
struct Normal3D *model;
struct Normal3D *lodMid;
struct Normal3D *lodFar;
struct Normal3D *driver;
struct Normal3D *animation;
struct Normal3D *other;
struct Normal3D *obj18;
struct Normal3D *accessory;
struct Normal3D *extra;
struct Normal3D *parts[49];
struct HSD_JObj *wheel[4];
void *ground[4];
void *joint108;
void *engine;
void *body;
void *mufflerL;
void *mufflerR;
void *handNull;
void *teresa;
void *info;
void *head;
void *a12C;
void *handGoo;
void *handPa;
void *a138;
void *joint13C;
void *joint140;
void *joint144;
void *joint148;
void *joint14C;
void *extraEnabled;
void *joint154;
void *joint158;
void *joint15C;
void *joint160;
struct HSD_JObj *joint164;
struct HSD_JObj *joint_168;
struct HSD_JObj *joint16C;
float baseRotZ;
unsigned char showAccessory;
unsigned char pad_175[0x3];
int a178;
void *matrixSource;
unsigned char pad_180[0x30];
int gapToNext;
int gapToLeader;
int wallHitTimer;
int humanRank;
unsigned char pad_1C0[0x20];
float a1E0;
unsigned char pad_1E4[0x4];
int visible;
unsigned char pad_1EC[0x4];
long currentState;
int slot;
int chara;
unsigned char pad_1FC[0x8];
unsigned char flag204;
unsigned char pad_205[0x13];
int contextSlot;
unsigned char pad_21C[0x10];
int a22C;
unsigned char pad_230[0x8];
int visible_238;
int airState;
int lap;
unsigned char pad_244[0x4];
void *raceSlot;
int a24C;
unsigned char pad_250[0x40];
int itemResult;
unsigned char pad_294[0x8];
struct Accessory *driver_29C;
unsigned char pad_2A0[0x10];
unsigned char a2B0;
unsigned char noItems;
unsigned char pad_2B2[0x6];
unsigned char goalReached;
unsigned char pad_2B9[0x7];
long currentItemId;
unsigned char pad_2C4[0x8];
int coins;
unsigned char forceDraw;
unsigned char pad_2D1[0xB];
void *seSlots[10];
struct ItemEffectBus *itemBus;
struct ItemBehavior *itemBehavior;
struct TireFX *tireFX;
unsigned char pad_310[0x8];
float a318;
float a31C;
float a320;
float a324;
float a328;
struct EffectState *a32C;
unsigned char pad_330[0x8];
float velocity[3];
struct DriverTail *tail;
unsigned char chargeIconPending;
unsigned char pad_349[0x13];
struct KartHelper *helper35C;
struct KartHelper *helper360;
void *itemSelect;
unsigned char a368;
unsigned char pad_369[0xB];
int a374;
struct KartHelper *helper378;
unsigned char pad_37C[0x4];
struct KartHelper *helper380;
};
extern "C"{
int ItemAlias_DestToSource(int, int);
unsigned char ItemAliasTable_LookupSlotIndex(unsigned char);
void ItemObject_DispatchVtable1C_IfBoundedItem(KartDriver_p16 *kart, int id, int arg) {
if (kart != 0 && id != -1) {
if (ItemAliasTable_LookupSlotIndex(ItemAlias_DestToSource(id, 0)) < 0x44) {
kart->itemBehavior->Dispatch(id, arg);
}
}
}
int ItemObject_DispatchVtable18_GetState(KartDriver_p16 *kart) {
if (kart != 0) {
return kart->itemBehavior->GetState();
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
float x;
float y;
float z;
} Vec3_p17;
extern void Vec3_Copy_p17(Vec3_p17 *out, const Vec3_p17 *in);
extern float Vec3_Magnitude_Wrapper_p17(const Vec3_p17 *v);
extern float Vec3_ToYaw_p17(const Vec3_p17 *v);
extern void *KartDriver_GetKartRootMtx_p17(void *driver);
extern void Mtx44_GetTranslation_RowMajor_p17(Vec3_p17 *out, const void *matrix);
extern void Vec3_Subtract_DestFirst_p17(Vec3_p17 *out, const Vec3_p17 *a, const Vec3_p17 *b);
extern float Vec3_HorizontalYawTo_p17(const Vec3_p17 *from, const Vec3_p17 *to);
extern float BuildOrientationFromYaw(float yaw);
extern void Vec2_RotateY_p17(Vec3_p17 *out, const Vec3_p17 *in, float yaw);
extern void Vec3_Scale_p17(Vec3_p17 *out, const Vec3_p17 *in, float scale);
void Item_ComputeYawRelativeApproach(Vec3_p17 *out, void *kart,
const Vec3_p17 *position, const Vec3_p17 *direction)
{
Vec3_p17 approach;
Vec3_p17 kartPosition;
Vec3_p17 relativePosition;
float yaw;
Vec3_Copy_p17(&approach, direction);
Vec3_Magnitude_Wrapper_p17(&approach);
yaw = Vec3_ToYaw_p17(&approach);
Mtx44_GetTranslation_RowMajor_p17(&kartPosition, KartDriver_GetKartRootMtx_p17(kart));
Vec3_Subtract_DestFirst_p17(&relativePosition, position, direction);
Vec2_RotateY_p17(&approach, &approach, BuildOrientationFromYaw(
-yaw + Vec3_HorizontalYawTo_p17(&kartPosition, &relativePosition)));
Vec3_Scale_p17(&approach, &approach, (0.5f));
Vec3_Copy_p17(out, &approach);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemTrackedHomingState.c (0x800db864) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p18 {
float x;
float y;
float z;
} Vec3_p18;
typedef struct ItemTrackedHomingView {
char pad0[0xA0];
Vec3_p18 position;
char padAC[0x18];
float scale;
signed char state;
char padC9[0x43];
float gain;
} ItemTrackedHomingView;
static inline float ItemTrackedHoming_GetGain(ItemTrackedHomingView *item) { return item->gain; }
extern void Vec3_Copy_p18(Vec3_p18 *out, const Vec3_p18 *in);
extern double FAbs_FloatAsDouble_p18(float value);
extern float Vec3_HorizontalMagnitude_p18(const Vec3_p18 *v);
extern void Vec3_ScaleXZ_p18(Vec3_p18 *out, const Vec3_p18 *in, float scale);
extern void Vec2_RotateY_p18(Vec3_p18 *out, const Vec3_p18 *in, float yaw);
int Item_AdvanceTrackedHomingState(ItemTrackedHomingView *item, Vec3_p18 *velocity,
float step)
{
Vec3_p18 position;
float lowSpeed;
float targetY;
float lowProduct;
float highSpeed;
float desiredSpeed;
float currentSpeed;
float nextSpeed;
if (item == 0 || velocity == 0) {
return 1;
}
Vec3_Copy_p18(&position, &item->position);
targetY = (5e+01f) * item->scale;
lowProduct = ItemTrackedHoming_GetGain(item) * ((1e+01f) * item->scale);
lowSpeed = lowProduct;
highSpeed = ItemTrackedHoming_GetGain(item) * ((4e+01f) * item->scale);
if (FAbs_FloatAsDouble_p18(targetY - velocity->y) < step) {
velocity->y = targetY;
} else if (velocity->y < targetY) {
velocity->y += step;
} else {
velocity->y -= step;
}
desiredSpeed = velocity->y * ((highSpeed - lowSpeed) / targetY) + lowSpeed;
currentSpeed = Vec3_HorizontalMagnitude_p18(velocity);
Vec3_ScaleXZ_p18(velocity, velocity, (1.0f) / currentSpeed);
if (FAbs_FloatAsDouble_p18(desiredSpeed - currentSpeed) < (0.5f) * step) {
nextSpeed = desiredSpeed;
} else if (currentSpeed < desiredSpeed) {
nextSpeed = currentSpeed + (0.5f) * step;
} else {
nextSpeed = currentSpeed - (0.5f) * step;
}
Vec3_ScaleXZ_p18(velocity, velocity, nextSpeed);
Vec2_RotateY_p18(velocity, velocity, (0.017453289f) * ((18.0f) * step));
return item->state == 2;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemGroundProbes.c (0x800dba00) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p19 {
float x;
float y;
float z;
} Vec3_p19;
extern void GetSpawnPosition_p19(Vec3_p19 *out, float x, float y, float z);
extern void Vec2_RotateY_p19(Vec3_p19 *out, const Vec3_p19 *in, float yaw);
extern void Vec3_Add_DestFirst_p19(Vec3_p19 *out, const Vec3_p19 *a, const Vec3_p19 *b);
extern void Vec3_Subtract_DestFirst_p19(Vec3_p19 *out, const Vec3_p19 *a, const Vec3_p19 *b);
extern signed char ItemObject_GetGroundTypeAt_p19(Vec3_p19 *position, float *groundY, int mode);
extern float Vec3_ToPitch_p19(const Vec3_p19 *v);
float Item_ProbeLateralGroundPitch(const Vec3_p19 *origin, float yaw,
float distance, float heightAdjustment)
{
Vec3_p19 probe;
Vec3_p19 firstPosition;
Vec3_p19 secondPosition;
float pitch = 0.0f;
GetSpawnPosition_p19(&probe, -distance, pitch, pitch);
Vec2_RotateY_p19(&probe, &probe, yaw);
Vec3_Add_DestFirst_p19(&probe, &probe, origin);
firstPosition = probe;
if (ItemObject_GetGroundTypeAt_p19(&firstPosition, &probe.y, 0) != 0) {
probe.y += heightAdjustment;
Vec3_Subtract_DestFirst_p19(&probe, &probe, origin);
pitch = Vec3_ToPitch_p19(&probe);
} else {
GetSpawnPosition_p19(&probe, distance, (0.0f), (0.0f));
Vec2_RotateY_p19(&probe, &probe, yaw);
Vec3_Add_DestFirst_p19(&probe, &probe, origin);
secondPosition = probe;
if (ItemObject_GetGroundTypeAt_p19(&secondPosition, &probe.y, 0) != 0) {
probe.y += heightAdjustment;
Vec3_Subtract_DestFirst_p19(&probe, origin, &probe);
pitch = Vec3_ToPitch_p19(&probe);
}
}
return pitch;
}
float Item_ProbeForwardGroundPitch(const Vec3_p19 *origin, float yaw,
float distance, float heightAdjustment)
{
Vec3_p19 probe;
Vec3_p19 firstPosition;
Vec3_p19 secondPosition;
float pitch = 0.0f;
GetSpawnPosition_p19(&probe, pitch, pitch, distance);
Vec2_RotateY_p19(&probe, &probe, yaw);
Vec3_Add_DestFirst_p19(&probe, &probe, origin);
firstPosition = probe;
if (ItemObject_GetGroundTypeAt_p19(&firstPosition, &probe.y, 0) != 0) {
probe.y += heightAdjustment;
Vec3_Subtract_DestFirst_p19(&probe, &probe, origin);
pitch = Vec3_ToPitch_p19(&probe);
} else {
GetSpawnPosition_p19(&probe, (0.0f), (0.0f), -distance);
Vec2_RotateY_p19(&probe, &probe, yaw);
Vec3_Add_DestFirst_p19(&probe, &probe, origin);
secondPosition = probe;
if (ItemObject_GetGroundTypeAt_p19(&secondPosition, &probe.y, 0) != 0) {
probe.y += heightAdjustment;
Vec3_Subtract_DestFirst_p19(&probe, origin, &probe);
pitch = Vec3_ToPitch_p19(&probe);
}
}
return pitch;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Item_BendVelocityByGroundProbe.c (0x800dbd48) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p20 {
float x;
float y;
float z;
} Vec3_p20;
extern void GetSpawnPosition_p20(Vec3_p20 *out, float x, float y, float z);
extern void Vec2_RotateY_p20(Vec3_p20 *out, const Vec3_p20 *in, float angle);
extern void Vec2_RotateX_p20(Vec3_p20 *out, const Vec3_p20 *in, float angle);
extern signed char ItemObject_GetGroundTypeAt_p20(Vec3_p20 pos, float *outGroundY, int mode);
extern void Vec3_Add_DestFirst_p20(Vec3_p20 *dst, const Vec3_p20 *a, const Vec3_p20 *b);
extern void Vec3_Subtract_DestFirst_p20(Vec3_p20 *dst, const Vec3_p20 *a, const Vec3_p20 *b);
extern float Vec3_Magnitude_Wrapper_p20(const Vec3_p20 *v);
extern void Vec3_Scale_p20(Vec3_p20 *dst, const Vec3_p20 *src, float scale);
extern float Vec3_ToYaw_p20(const Vec3_p20 *v);
static inline void BendInYawFrame(Vec3_p20 *vel, float pitch, float *yaw)
{
*yaw = Vec3_ToYaw_p20(vel);
Vec2_RotateY_p20(vel, vel, -*yaw);
Vec2_RotateX_p20(vel, vel, pitch);
Vec2_RotateY_p20(vel, vel, *yaw);
}
void Item_BendVelocityByGroundProbe(Vec3_p20 *vel, const Vec3_p20 *pos, float yaw, float speed, float pitch)
{
Vec3_p20 probe;
float groundY;
float probeY;
GetSpawnPosition_p20(vel, 0.0f, 0.0f, speed);
Vec2_RotateY_p20(vel, vel, yaw);
if (ItemObject_GetGroundTypeAt_p20(*pos, &groundY, 0)) {
GetSpawnPosition_p20(&probe, 0.0f, 0.0f, 20.0f);
Vec2_RotateY_p20(&probe, &probe, yaw);
Vec3_Add_DestFirst_p20(&probe, pos, &probe);
if (ItemObject_GetGroundTypeAt_p20(probe, &probeY, 0)) {
groundY = pos->y - groundY;
probe.y = probeY + groundY;
Vec3_Subtract_DestFirst_p20(vel, &probe, pos);
Vec3_Scale_p20(vel, vel, speed * (1.0f / Vec3_Magnitude_Wrapper_p20(vel)));
}
}
BendInYawFrame(vel, pitch, &groundY);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/GabyouItem_BuildOrUpdateAttachTransform.c (0x800dbef8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec_p21 {
float x;
float y;
float z;
} Vec_p21;
typedef struct SpriteSlot SpriteSlot;
struct SpriteSlot {
unsigned char flags;
unsigned char pad_001[0x3];
void *object;
unsigned char cls;
signed char anim;
signed char state;
unsigned char pad_00B[0x1];
float frame;
float speed;
signed char animated;
unsigned char pad_015[0x3];
float alpha;
float r;
float g;
float b;
signed char castShadow;
unsigned char pad_029[0x3];
float translate_dx;
float translate_dy;
float matrix[12];
};
typedef struct ItemObject_p21 ItemObject_p21;
struct ItemObject_p21 {
signed char inUse;
unsigned char pad_001[0x3];
void (*tick)(ItemObject_p21 *self);
int kind;
int released;
int variant;
SpriteSlot sprite;
void (*draw)(void *arg);
void *drawArg;
unsigned char pad_080[0xC];
signed char hitPriority;
unsigned char hitState;
unsigned char hitSource;
unsigned char pad_08F[0x1];
Vec_p21 hitImpulse;
ItemObject_p21 *hitBy;
Vec_p21 position;
Vec_p21 rotation;
Vec_p21 velocity;
float scale;
signed char state;
signed char step;
signed char subStep;
signed char mode;
Vec_p21 center;
float radius;
signed char visible;
unsigned char pad_0DD[0x7];
ItemObject_p21 *parent;
unsigned char pad_0E8[0x4];
unsigned char work[0x100];
};
struct Accessory;
struct DriverTail;
struct EffectState;
struct HSD_JObj;
struct ItemBehavior;
struct ItemEffectBus;
struct KartHelper;
struct Normal3D;
struct TireFX;
typedef struct KartDriver_p21 KartDriver_p21;
struct KartDriver_p21 {
struct Normal3D *model;
struct Normal3D *lodMid;
struct Normal3D *lodFar;
struct Normal3D *driver;
struct Normal3D *animation;
struct Normal3D *other;
struct Normal3D *obj18;
struct Normal3D *accessory;
struct Normal3D *extra;
struct Normal3D *parts[49];
struct HSD_JObj *wheel[4];
void *ground[4];
void *joint108;
void *engine;
void *body;
void *mufflerL;
void *mufflerR;
void *handNull;
void *teresa;
void *info;
void *head;
void *a12C;
void *handGoo;
void *handPa;
void *a138;
void *joint13C;
void *joint140;
void *joint144;
void *joint148;
void *joint14C;
void *extraEnabled;
void *joint154;
void *joint158;
void *joint15C;
void *joint160;
struct HSD_JObj *joint164;
struct HSD_JObj *joint_168;
struct HSD_JObj *joint16C;
float baseRotZ;
unsigned char showAccessory;
unsigned char pad_175[0x3];
int a178;
void *matrixSource;
unsigned char pad_180[0x30];
int gapToNext;
int gapToLeader;
int wallHitTimer;
int humanRank;
unsigned char pad_1C0[0x20];
float a1E0;
unsigned char pad_1E4[0x4];
int visible;
unsigned char pad_1EC[0x4];
long currentState;
int slot;
int chara;
unsigned char pad_1FC[0x8];
unsigned char flag204;
unsigned char pad_205[0x13];
int contextSlot;
unsigned char pad_21C[0x10];
int a22C;
unsigned char pad_230[0x8];
int visible_238;
int airState;
int lap;
unsigned char pad_244[0x4];
void *raceSlot;
int a24C;
unsigned char pad_250[0x40];
int itemResult;
unsigned char pad_294[0x8];
struct Accessory *driver_29C;
unsigned char pad_2A0[0x10];
unsigned char a2B0;
unsigned char noItems;
unsigned char pad_2B2[0x6];
unsigned char goalReached;
unsigned char pad_2B9[0x7];
long currentItemId;
unsigned char pad_2C4[0x8];
int coins;
unsigned char forceDraw;
unsigned char pad_2D1[0xB];
void *seSlots[10];
struct ItemEffectBus *itemBus;
struct ItemBehavior *itemBehavior;
struct TireFX *tireFX;
unsigned char pad_310[0x8];
float a318;
float a31C;
float a320;
float a324;
float a328;
struct EffectState *a32C;
unsigned char pad_330[0x8];
float velocity[3];
struct DriverTail *tail;
unsigned char chargeIconPending;
unsigned char pad_349[0x13];
struct KartHelper *helper35C;
struct KartHelper *helper360;
void *itemSelect;
unsigned char a368;
unsigned char pad_369[0xB];
int a374;
struct KartHelper *helper378;
unsigned char pad_37C[0x4];
struct KartHelper *helper380;
};
typedef struct ItemWorkCommon ItemWorkCommon;
struct ItemWorkCommon {
union {
unsigned char directHit;
unsigned char count;
unsigned char pattern;
unsigned char kind;
} u00;
unsigned char directHit;
unsigned char bounces;
unsigned char pad_003;
unsigned int timers[4];
union {
float f;
float groundY;
float tether;
float t;
float angle;
float spin;
} u14;
union {
float f;
float tetherScale;
float tether;
float angle;
} u18;
union {
float f;
float tetherScale;
float scaleRatio;
float speed;
} u1C;
unsigned char pad_020[0x4];
int seCh;
unsigned char pad_028[0x8];
int rollSeCh;
Vec_p21 anchor;
Vec_p21 vel;
unsigned char *fx;
unsigned char pad_050[0xC];
unsigned char *child;
unsigned char pad_060[0x1C];
KartDriver_p21 *homing;
unsigned char pad_080[0x4];
int contactSlot;
signed char contactState;
unsigned char pad_089[0x3];
unsigned int hitCooldown;
signed char active;
unsigned char pad_091[0x3];
void *owner;
KartDriver_p21 *driver;
KartDriver_p21 *target;
signed char launch;
unsigned char pad_0A1[0x3];
Vec_p21 dir;
float mtx[4][4];
signed char aliased;
unsigned char pad_0F1[0x3];
int aliasKind;
};
extern unsigned char GabyouItem_BuildOrUpdateAttachTransform_rodata_8032D9C8[];
extern void *KartDriver_GetJointByIdx_p21(void *kart, int idx);
extern void *KartDriver_GetKartRootMtx_p21(void *kart);
extern void Mtx44_GetTranslation_RowMajor_p21(Vec_p21 *dst, void *mtx);
extern void Mtx44_GetTranslation_ColMajor_p21(Vec_p21 *out, float m[4][4]);
extern float Mtx44_GetYawOfPosZ_Padded(void *mtx);
extern void Matrix4_Identity(float m[4][4]);
extern void Mtx44_Scale_Uniform_p21(float dst[4][4], float src[4][4], float s);
extern void Matrix4_PreMultiplyRotY_p21(float dst[4][4], float src[4][4], float a);
extern void Mtx44_Translate_p21(float dst[4][4], float src[4][4], Vec_p21 v);
extern void Matrix4_Copy_p21(float dst[4][4], float src[4][4]);
extern void Mtx_TransposeToMtx44_p21(float dst[4][4], const void *src);
extern void Matrix4_PreMultiplyTranslation_p21(float dst[4][4], float src[4][4], float x, float y, float z);
extern void Matrix4_Multiply_p21(float dst[4][4], float a[4][4], float b[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose_p21(void *dst, float src[4][4]);
extern void Vec3_Copy_p21(void *dst, const void *src);
extern float FAbs_FloatAsDouble_p21(float x);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void SpriteSlot_TickAnim(void *slot);
extern void JointByName_GetMatrix4x4Transposed(float dst[4][4], void *slot, const unsigned char *name);
static inline float Gabyou_HandHeight(KartDriver_p21 *kart)
{
switch ((unsigned int)kart->chara) {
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
static inline float Gabyou_ClassScale(KartDriver_p21 *kart)
{
switch ((unsigned int)kart->chara) {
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
void GabyouItem_BuildOrUpdateAttachTransform(float dst[4][4], ItemObject_p21 *item, KartDriver_p21 *kart)
{
unsigned char *base = GabyouItem_BuildOrUpdateAttachTransform_rodata_8032D9C8;
float m[4][4];
float root[4][4];
float mtx[4][4];
float sm[4][4];
Vec_p21 pos;
Vec_p21 rot;
Vec_p21 rootPos;
Vec_p21 handPos;
float scale;
float frame;
float a;
float b;
float t;
float x;
pos = *(Vec_p21 *)(base + 0x414);
if (kart != 0) {
Mtx44_GetTranslation_RowMajor_p21(&pos, KartDriver_GetJointByIdx_p21(kart, 0xC));
pos.y += Gabyou_HandHeight(kart);
}
rot = *(Vec_p21 *)(base + 0x420);
if (kart != 0) {
rot.y = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx_p21(kart));
}
scale = 1.0f;
if (kart != 0) {
scale = Gabyou_ClassScale(kart);
}
if (item == 0) {
Matrix4_Identity(m);
Mtx44_Scale_Uniform_p21(m, m, scale);
Matrix4_PreMultiplyRotY_p21(m, m, rot.y);
Mtx44_Translate_p21(m, m, pos);
Matrix4_Copy_p21(dst, m);
return;
}
item->scale = scale;
pos.y += -1.5f * item->scale;
Vec3_Copy_p21(&item->position, &pos);
Vec3_Copy_p21(&item->rotation, &rot);
Mtx_TransposeToMtx44_p21(root, KartDriver_GetKartRootMtx_p21(kart));
Mtx44_GetTranslation_ColMajor_p21(&rootPos, root);
Mtx44_GetTranslation_RowMajor_p21(&handPos, KartDriver_GetJointByIdx_p21(kart, 0xC));
Matrix4_Copy_p21(mtx, root);
Matrix4_PreMultiplyTranslation_p21(mtx, mtx, -rootPos.x, -rootPos.y, -rootPos.z);
Mtx44_Translate_p21(mtx, mtx, handPos);
Matrix4_Identity(sm);
Mtx44_Scale_Uniform_p21(sm, sm, item->scale);
Matrix4_PreMultiplyTranslation_p21(sm, sm, 0.0f, Gabyou_HandHeight(kart), 0.0f);
Matrix4_Multiply_p21(mtx, sm, mtx);
DbgScene_CopyMatrix3x4Transpose_p21(item->sprite.matrix, mtx);
if (kart != 0) {
frame = kart->a1E0;
a = 78.0f * (frame / 60.0f);
x = item->sprite.frame;
b = a;
t = x;
if (39.0f < a) {
b = a - 39.0f;
}
if (39.0f < x) {
t -= 39.0f;
}
if (FAbs_FloatAsDouble_p21(10.0f - t) < 1.3000001f) {
if (FAbs_FloatAsDouble_p21(b - (1.3000001f + t)) < 1.3000001f) {
SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, (unsigned char)item->sprite.anim, a);
SpriteSlot_SetScale(&item->sprite, 0.0f);
} else {
SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, (unsigned char)item->sprite.anim, 10.0f);
SpriteSlot_SetScale(&item->sprite, 0.0f);
}
} else {
SpriteSlot_SetScale(&item->sprite, 1.3000001f);
}
((ItemWorkCommon *)item->work)->u14.f = frame;
}
item->sprite.animated = 1;
SpriteSlot_TickAnim(&item->sprite);
item->sprite.animated = 0;
JointByName_GetMatrix4x4Transposed(dst, &item->sprite, base + 0x678);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ItemObject_AllocGabyou.c (0x800dc418) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct GabyouSprite {
unsigned char pad000[0x10];
int variant;
unsigned char slotMode;
unsigned char slot[0x13];
unsigned char visible;
unsigned char pad029[0xC8 - 0x29];
unsigned char state;
unsigned char pad0c9[0x100 - 0xC9];
float field100;
} GabyouSprite;
extern GabyouSprite *ItemObject_AllocFromPool(void (*update)(void));
extern void fn_800D748C(void);
extern void SpriteSlot_InitNonLoop(void *slot, int model);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float t);
extern void SpriteSlot_SetScale(void *slot, float scale);
GabyouSprite *ItemObject_AllocGabyou(void)
{
GabyouSprite *e = ItemObject_AllocFromPool(fn_800D748C);
if (e != 0) {
SpriteSlot_InitNonLoop(&e->slotMode, 0x9C);
e->slotMode = 4;
SpriteSlot_SetMatrixSourceEnabled_WithReseed(&e->slotMode, 1);
if (e->variant == 0) {
SpriteSlot_SetAnimFrameAndApplyScale(&e->slotMode, 1, 0.0f);
} else {
SpriteSlot_SetAnimFrameAndApplyScale(&e->slotMode, 0, 0.0f);
}
SpriteSlot_SetScale(&e->slotMode, 1.3000001f);
e->visible = 0;
e->field100 = 0.0f;
e->state = 1;
}
return e;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/FindNearestDriverWithinConeAndRadius.c (0x800dc4c8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus off
typedef struct Vec3_p23 {
float x;
float y;
float z;
} Vec3_p23;
typedef struct RaceContextSlot {
unsigned int kind;
unsigned char pad04[0xB4 - 0x04];
void *driver;
} RaceContextSlot;
extern void *GetRaceContextPtr(void);
extern RaceContextSlot *RaceContextSlot_GetIfAlive_p23(void *ctx, int idx);
extern void *KartDriver_GetKartRootMtx_p23(void *driver);
extern void Mtx44_GetTranslation_RowMajor_p23(Vec3_p23 *out, void *mtx);
extern float Vec3_HorizontalYawTo_p23(const Vec3_p23 *from, const Vec3_p23 *to);
extern float BuildOrientationFromYaw(float yaw);
extern float FAbs_FloatAsDouble_p23(float x);
extern float Vec3_HorizontalDistance_p23(const Vec3_p23 *a, const Vec3_p23 *b);
void *FindNearestDriverWithinConeAndRadius(const Vec3_p23 *pos, void *exclude, int byDistance,
float yaw, float cone, float radius)
{
void *best = 0;
float bestAngle;
float bestDist;
Vec3_p23 p;
int i;
for (i = 0; i < 0x80; i++) {
RaceContextSlot *slot = RaceContextSlot_GetIfAlive_p23(GetRaceContextPtr(), i);
if (slot != 0 && (slot->kind <= 3 || (int)slot->kind == 6)) {
void *driver = slot->driver;
float angle;
float dist;
if (exclude != 0 && exclude == driver) {
continue;
}
Mtx44_GetTranslation_RowMajor_p23(&p, KartDriver_GetKartRootMtx_p23(driver));
angle = FAbs_FloatAsDouble_p23(BuildOrientationFromYaw(Vec3_HorizontalYawTo_p23(pos, &p) - yaw));
dist = Vec3_HorizontalDistance_p23(pos, &p);
if (angle < cone && dist < radius) {
if (best == 0 || (byDistance == 0 && angle < bestAngle) ||
(byDistance != 0 && dist < bestDist)) {
bestAngle = angle;
best = driver;
bestDist = dist;
}
}
}
}
return best;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/FinalLapCoinJump_CheckActiveForObject.c (0x800dc638) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
#pragma cplusplus off
struct Accessory;
struct DriverTail;
struct EffectState;
struct HSD_JObj;
struct ItemBehavior;
struct ItemEffectBus;
struct KartHelper;
struct Normal3D;
struct TireFX;
typedef struct KartDriver_p24 KartDriver_p24;
struct KartDriver_p24 {
struct Normal3D *model;
struct Normal3D *lodMid;
struct Normal3D *lodFar;
struct Normal3D *driver;
struct Normal3D *animation;
struct Normal3D *other;
struct Normal3D *obj18;
struct Normal3D *accessory;
struct Normal3D *extra;
struct Normal3D *parts[49];
struct HSD_JObj *wheel[4];
void *ground[4];
void *joint108;
void *engine;
void *body;
void *mufflerL;
void *mufflerR;
void *handNull;
void *teresa;
void *info;
void *head;
void *a12C;
void *handGoo;
void *handPa;
void *a138;
void *joint13C;
void *joint140;
void *joint144;
void *joint148;
void *joint14C;
void *extraEnabled;
void *joint154;
void *joint158;
void *joint15C;
void *joint160;
struct HSD_JObj *joint164;
struct HSD_JObj *joint_168;
struct HSD_JObj *joint16C;
float baseRotZ;
unsigned char showAccessory;
unsigned char pad_175[0x3];
int a178;
void *matrixSource;
unsigned char pad_180[0x30];
int gapToNext;
int gapToLeader;
int wallHitTimer;
int humanRank;
unsigned char pad_1C0[0x20];
float a1E0;
unsigned char pad_1E4[0x4];
int visible;
unsigned char pad_1EC[0x4];
long currentState;
int slot;
int chara;
unsigned char pad_1FC[0x8];
unsigned char flag204;
unsigned char pad_205[0x13];
int contextSlot;
unsigned char pad_21C[0x10];
int a22C;
unsigned char pad_230[0x8];
int visible_238;
int airState;
int lap;
unsigned char pad_244[0x4];
void *raceSlot;
int a24C;
unsigned char pad_250[0x40];
int itemResult;
unsigned char pad_294[0x8];
struct Accessory *driver_29C;
unsigned char pad_2A0[0x10];
unsigned char a2B0;
unsigned char noItems;
unsigned char pad_2B2[0x6];
unsigned char goalReached;
unsigned char pad_2B9[0x7];
long currentItemId;
unsigned char pad_2C4[0x8];
int coins;
unsigned char forceDraw;
unsigned char pad_2D1[0xB];
void *seSlots[10];
struct ItemEffectBus *itemBus;
struct ItemBehavior *itemBehavior;
struct TireFX *tireFX;
unsigned char pad_310[0x8];
float a318;
float a31C;
float a320;
float a324;
float a328;
struct EffectState *a32C;
unsigned char pad_330[0x8];
float velocity[3];
struct DriverTail *tail;
unsigned char chargeIconPending;
unsigned char pad_349[0x13];
struct KartHelper *helper35C;
struct KartHelper *helper360;
void *itemSelect;
unsigned char a368;
unsigned char pad_369[0xB];
int a374;
struct KartHelper *helper378;
unsigned char pad_37C[0x4];
struct KartHelper *helper380;
};
extern unsigned char g_finalLapCoinJumpEnabled;
int FinalLapCoinJump_CheckActiveForObject(KartDriver_p24 *object)
{
int active;
if (object == 0) {
return 0;
}
if (object == 0) {
active = 0;
} else if (object->visible_238 != 0) {
active = 1;
} else {
active = 0;
}
if (active) {
return g_finalLapCoinJumpEnabled != 0;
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
extern void *KartDriver_GetJointByIdx_p25(void *driver, int idx);
extern void Mtx44_GetTranslation_RowMajor_p25(float *out, void *mtx);
void KartDriver_GetJoint13_WorldPos(float *out, void *driver)
{
Mtx44_GetTranslation_RowMajor_p25(out, KartDriver_GetJointByIdx_p25(driver, 0xd));
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/KartDriver_TransformWorldToLocalY0.c (0x800dc6d0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct Vec3_p26 {
float x;
float y;
float z;
} Vec3_p26;
extern float *KartDriver_GetKartRootMtx_p26(void *kart);
extern void Mtx44_Inverse_GaussJordan_p26(float inv[4][4], float m[4][4]);
extern void Mtx44_TransformVec3_p26(Vec3_p26 *out, float m[4][4], Vec3_p26 v);
extern void Mtx_TransposeToMtx44_p26(float out[4][4], float *m);
extern void Vec3_Copy_p26(Vec3_p26 *dst, const Vec3_p26 *src);
void KartDriver_TransformWorldToLocalY0(Vec3_p26 *out, const Vec3_p26 *world, void *kart)
{
float m[4][4];
float inv[4][4];
Vec3_p26 v;
Vec3_Copy_p26(&v, world);
Mtx_TransposeToMtx44_p26(m, KartDriver_GetKartRootMtx_p26(kart));
Mtx44_Inverse_GaussJordan_p26(inv, m);
Mtx44_TransformVec3_p26(&v, inv, v);
v.x = (0.0f);
Mtx44_TransformVec3_p26(out, m, v);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/KartCharacterParam.c (0x800dc784) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef struct KartCharacterView {
unsigned char pad00[0x1F8];
unsigned int characterId;
} KartCharacterView;
float KartCharacterParam_GetBoostFxSizeFactor(const KartCharacterView* self)
{
switch (self->characterId) {
case 0: return (1.0f);
case 1: return (1.0f);
case 2: return (1.1f);
case 3: return (1.0f);
case 4: return (1.2f);
case 5: return (1.0f);
case 6: return (1.2f);
case 7: return (1.0f);
case 8: return (1.0f);
case 9: return (1.0f);
case 10: return (1.0f);
case 11: return (1.0f);
case 12: return (1.0f);
default: return (1.0f);
}
}
float KartFxParam_GetConst1p5(void)
{
return (1.5f);
}
float KartCharacterParam_GetFxSizeFactor(const KartCharacterView* self)
{
switch (self->characterId) {
case 0: return (1.0f);
case 1: return (1.05f);
case 2: return (1.1f);
case 3: return (1.0f);
case 4: return (1.15f);
case 5: return (0.95f);
case 6: return (1.15f);
case 7: return (1.05f);
case 8: return (0.9f);
case 9: return (0.9f);
case 10: return (0.9f);
case 11: return (1.05f);
case 12: return (0.9f);
default: return (1.0f);
}
}
float KartCharacterParam_GetVfxBindHeightOffset(const KartCharacterView* self)
{
switch (self->characterId) {
case 0: return (0.5f);
case 1: return (0.5f);
case 2: return (0.5f);
case 3: return (0.3f);
case 4: return (0.3f);
case 5: return (0.3f);
case 6: return (0.5f);
case 7: return (0.2f);
case 8: return (0.5f);
case 9: return (0.5f);
case 10: return (0.5f);
case 11: return (0.5f);
case 12: return (0.5f);
default: return (0.0f);
}
}
float KartCharacterParam_GetKinopioBoostBonus(const KartCharacterView* self)
{
switch (self->characterId) {
case 0: return (1.0f);
case 1: return (1.0f);
case 2: return (1.0f);
case 3: return (1.0f);
case 4: return (1.0f);
case 5: return (0.8f);
case 6: return (1.0f);
case 7: return (1.0f);
case 8: return (1.0f);
case 9: return (1.0f);
case 10: return (1.0f);
case 11: return (1.0f);
case 12: return (1.0f);
default: return (0.0f);
}
}
int KartCharacterParam_GetIdentityIndex(const KartCharacterView* self)
{
switch (self->characterId) {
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

