#include "game/types/c_region.h"
#pragma cplusplus on
#include "game/types/clHitReaction.h"
#include "game/types/ItemObject.h"
#include "game/ItemModelTables.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/KartDriver.h"
#pragma cplusplus reset
C_REGION_BEGIN
/* 29 TUs merged by tools/merge_tus.py, .text 0x800d8e20..0x800dca70.
 * Each section is the preprocessed original TU. Names keep a _pN suffix only
 * where the parts declare them differently (types defined in several parts,
 * callees with differing prototypes); tools/extab_user_renames.json maps those
 * symbols back. The item hit delivery code (0x800dca70..0x800dd5fc, C++
 * regions) follows; it shares this unit's float pool. The C++ headers come
 * first so the C parts find ItemObject, clHitReaction and the race slots
 * already defined. */
/* ==== game/Item_ComputeBiasedTargetPos.c (0x800d8e20) ==== */
#include "game/types/Vec.h"
extern void *DrawEffect_SpawnDirect(void *);
extern void DrawEffect_Free(void *e);
extern void VfxSlot_BindResource(void *slot, int res);
extern void VfxSlot_BindResourceEx(void *slot, unsigned int res, int flags);
extern void VfxSlot_SetMatrixSourceEnabled(void *slot, int enabled);
extern void VfxSlot_SetPositionFromVec(void *slot, const Vec *pos);
extern void VfxSlot_SetRotationZ(float angle, void *slot);
extern void VfxSlot_SetRotationXYZFromVec(void *slot, const Vec *rot);
extern void VfxSlot_SetRotationXYZ(void *slot, float x, float y, float z);
extern float BuildOrientationFromYaw(float yaw);
extern void Mtx_TransposeToMtx44(void *, const void *);
extern void Matrix4_Identity(float m[4][4]);
extern void Matrix4_PreMultiplyTranslation(float x, float y, float z, float dst[4][4], float src[4][4]);
extern void Matrix4_Multiply(float a[4][4], float b[4][4], float out[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern unsigned char FinalLapCoinJump_CheckActiveForObject_p28(void *driver);
extern void VfxSlot_SetScaleUniform(float scale, void *slot);
extern void *KartDriver_GetKartRootMtx(void *driver);
extern void Mtx44_GetTranslation_RowMajor(const void *, const void *);
extern void Vec3_Copy(Vec *dst, const Vec *src);
extern void Vec3_Add_DestFirst(Vec *dst, const Vec *a, const Vec *b);
extern void Vec3_Subtract_DestFirst(Vec *dst, const Vec *a, const Vec *b);
extern float Vec3_Magnitude_Wrapper(const Vec *v);
extern void Vec3_Scale(float scale, Vec *dst, const Vec *src);
extern float Rand_RangeFloat(float lo, float hi);
extern void Vec2_RotateX(Vec *out, const Vec *in, float angle);
extern void Vec2_RotateY(Vec *out, const Vec *in, float angle);
extern void Vec2_RotateZ(Vec *out, const Vec *in, float angle);
extern void GetSpawnPosition(Vec *out, float x, float y, float z);
extern void *KartDriver_GetJointByIdx(void *driver, int idx);
static inline void DrawEffect_TickTimer(unsigned int *t)
{
if (*t != 0) {
(*t)--;
}
}
extern float Vec3_HorizontalMagnitude(const Vec *v);
extern void Vec3_ScaleXZ(Vec *dst, const Vec *src, float s);
void Item_ComputeBiasedTargetPos(Vec *out, const Vec *target, unsigned char *driver)
{
Vec kartPos;
Vec d;
float mag;
float k;
Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(driver));
Vec3_Subtract_DestFirst(&d, target, &kartPos);
mag = Vec3_HorizontalMagnitude(&d);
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
Vec3_ScaleXZ(&d, &d, mag * k);
} else {
GetSpawnPosition(&d, 0.0f, d.y, k);
}
Vec3_Add_DestFirst(out, &kartPos, &d);
}
/* ==== game/Vec3_AddNormalizedXZ.c (0x800d8f6c) ==== */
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
void Vec3_AddNormalizedXZ(void *owner, Vec *pos, const Vec *dir)
{
Vec step;
float mag;
if (owner == 0) {
return;
}
mag = Vec3_Magnitude_Wrapper(dir);
if (!mag) {
return;
}
Vec3_Scale(0.5f * (1.0f / mag), &step, dir);
step.y = (0.0f);
Vec3_Add_DestFirst(pos, pos, &step);
}

/* ==== game/Item.c (0x800d8ff0) ==== */
typedef unsigned char u8;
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
Vec velocity;
float yaw;
float pitch;
char padB4[4];
Vec position;
float tetherAlpha;
char padC8[0xC0];
KartDriverView *driver;
} ItemView;
extern void Vec3_Subtract_DestFirst(Vec *out, const Vec *a, const Vec *b);
extern u8 g_finalLapCoinJumpEnabled;
extern int ItemAlias_HitRemapLookup(int alias);
extern int ItemAlias_DestToSource(int alias, int zero);
extern u8 ItemAliasTable_LookupSlotIndex(u8 source);
extern float BuildOrientationFromYaw(float angle);
void Item_PrepareHitRebound(ItemView *item, Vec *rebound, Vec *oldPosition,
int *state)
{
Vec kartPosition;
int allowed;
int finalLap;
if (item == 0) {
return;
}
Mtx44_GetTranslation_RowMajor(
&kartPosition, KartDriver_GetKartRootMtx(item->driver));
Vec3_Subtract_DestFirst(&item->velocity, &item->velocity, &item->position);
Vec3_Subtract_DestFirst(&item->velocity, &item->velocity, &item->position);
Vec3_Copy(oldPosition, &item->position);
GetSpawnPosition(&item->position, (0.0f), (0.0f),
(0.0f));
Vec3_Subtract_DestFirst(rebound, &item->velocity, &kartPosition);
Vec3_Scale((13.0f) * ((1.0f) / Vec3_Magnitude_Wrapper(rebound)), rebound, rebound);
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

C_REGION_END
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
int Item_AdvanceTetherToJoint13(float tetherScale, float yawStep, float pitchStep, ItemView *item, float *progress)
{
Vec jointPosition;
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
Mtx44_GetTranslation_RowMajor(
&jointPosition, KartDriver_GetJointByIdx(item->driver, 13));
Vec3_Subtract_DestFirst(&item->position, &jointPosition, &item->velocity);
Vec3_Scale(*progress, &item->position, &item->position);
item->tetherAlpha = tetherScale * ((1.0f) - *progress);
item->yaw = BuildOrientationFromYaw(item->yaw + yawStep);
item->pitch = BuildOrientationFromYaw(item->pitch + pitchStep);
return 0;
}
}


/* ==== game/Item_OrbitAnchorKart.c (0x800d9340) ==== */
#pragma cplusplus off
C_REGION_BEGIN
extern unsigned char FinalLapCoinJump_CheckActiveForObject_p2(void *driver);
extern float FAbs_FloatAsDouble(float x);
extern void Vec3_ScaleXZ(Vec *out, const Vec *in, float s);
int Item_OrbitAnchorKart(unsigned char *self, Vec *off, void *keep, float dYaw, float dPitch)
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
Vec tmp;
float inner;
float outer;
float target;
float h;
float len;
Vec3_Copy(&tmp, (Vec *)(anchor + 0xA0));
h = (5e+01f) * *(float *)(anchor + 0xC4);
{

inner = (1e+01f) * *(float *)(anchor + 0xC4) * *(float *)(anchor + 0x10C);
outer = (4e+01f) * *(float *)(anchor + 0xC4) * *(float *)(anchor + 0x10C);
}
if (FAbs_FloatAsDouble(h - off->y) < (1.0f)) {
off->y = h;
} else if (off->y < h) {
off->y += (1.0f);
} else {
off->y -= (1.0f);
}
target = inner + off->y * ((outer - inner) / h);
len = Vec3_HorizontalMagnitude(off);
Vec3_ScaleXZ(off, off, (1.0f) / len);
if (FAbs_FloatAsDouble(target - len) < (0.5f)) {
if (off && off && off) {
}
} else if (len < target) {
target = len;
target += (0.5f);
} else {
target = len;
target -= (0.5f);
}
Vec3_ScaleXZ(off, off, target);
Vec2_RotateY(off, off, (0.31415918f));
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
Vec3_Add_DestFirst(((Vec *)(self + (0xA0))) , (Vec *)((unsigned char *)(*(unsigned char **)(self + (0x9C))) + 0xA0), off);
(*(float *)(self + (0xAC))) = BuildOrientationFromYaw((*(float *)(self + (0xAC))) + dYaw);
(*(float *)(self + (0xB0))) = BuildOrientationFromYaw((*(float *)(self + (0xB0))) + dPitch);
return 0;
}

/* ==== game/ItemMotion.c (0x800d957c) ==== */
typedef struct ItemMotionView {
char pad0[8];
int alias;
char padC[0x94];
Vec position;
char padAC[0xC];
Vec velocity;
float scale;
char padC8[0xA0];
unsigned int wallResponseMode;
char pad16C[0x18];
void *voiceDriver;
} ItemMotionView;
extern void *WarpDashMgr_GetInstance(unsigned char side);
extern int WarpZone_FindContaining(void *manager, float x, float y, float z);
extern int WarpZone_FindContainingOBB(void *manager, float x, float y, float z);
extern signed char ItemObject_GetGroundTypeAt(Vec *position, float *height, int mode);
extern float Vec3_ToPitch(const Vec *v);
int Item_AdvanceProjectileGravity(ItemMotionView *item, float *height,
float targetHeight, float heightStep,
float gravity)
{
Vec nextPosition;
Vec groundPosition;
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
Vec3_Add_DestFirst(&nextPosition, &item->position, &item->velocity);
groundPosition = nextPosition;
if (ItemObject_GetGroundTypeAt(&groundPosition, &groundY, 0) != 0) {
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
Vec3_Subtract_DestFirst(&nextPosition, &nextPosition, &item->position);
pitch = Vec3_ToPitch(&nextPosition);
if (Vec3_ToPitch(&item->velocity) < pitch) {
item->velocity.y += gravity;
if ((0.0f) < item->velocity.y) {
item->velocity.y *= (0.8f);
}
} else {
speed = Vec3_Magnitude_Wrapper(&item->velocity);
inverseLength = (1.0f) / Vec3_Magnitude_Wrapper(&nextPosition);
Vec3_Scale(inverseLength * speed, &item->velocity, &nextPosition);
}
return 1;
}
return 0;
null_item:
return (int)item;
}
int Item_AdvanceFallingDrop(ItemMotionView *item, float clearance, int *landed, float *outGroundY)
{
Vec groundPosition;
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
if (ItemObject_GetGroundTypeAt(&groundPosition, &groundY, 0) != 0) {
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
int Item_AdvanceProjectileSimple(float targetHeight, float heightStep, ItemMotionView *item, float *height)
{
Vec nextPosition;
Vec groundPosition;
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
Vec3_Add_DestFirst(&nextPosition, &item->position, &item->velocity);
groundPosition = nextPosition;
if (ItemObject_GetGroundTypeAt(&groundPosition, &groundY, 0) != 0) {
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
Vec3_Subtract_DestFirst(&nextPosition, &nextPosition, &item->position);
speed = Vec3_Magnitude_Wrapper(&item->velocity);
inverseLength = (1.0f) / Vec3_Magnitude_Wrapper(&nextPosition);
Vec3_Scale(inverseLength * speed, &item->velocity, &nextPosition);
return 1;
}
return 0;
}
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(unsigned int sound, const Vec *position,
int mode);
extern void DrawEffect_TrailDot_Spawn(const Vec *position, const Vec *velocity,
signed char effect, const Vec *normal);
extern void Vec3_OrthoProjectThenScaleByLen(Vec *out, const Vec *velocity,
const Vec *normal);
extern float Vec3_ToYaw(const Vec *v);
extern unsigned char ItemObject_RaycastWallStub(Vec *from, Vec *to,
Vec *hitPosition, Vec *normal);
extern int Voice_TryEnqueueAnnouncerByPhase(void *driver);
void Item_BounceOffWall(float horizontalScale, float verticalVelocity, ItemMotionView *item, const Vec *normal, unsigned int sound, signed char effect)
{
Vec soundPosition;
Vec effectPosition;
Vec effectVelocity;
Vec effectNormal;
Vec incomingVelocity;
Vec wallNormal;
float wallYaw;
float yawDifference;
if (item == 0) {
return;
}
soundPosition = item->position;
SoundMgr_PlaySE_Positional(sound, &soundPosition, 0);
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
wallYaw = BuildOrientationFromYaw((3.141592f) + Vec3_ToYaw(normal));
yawDifference = BuildOrientationFromYaw(Vec3_ToYaw(&item->velocity) - wallYaw);
if ((1.0471973f) < FAbs_FloatAsDouble(yawDifference)) {
if ((0.0f) < yawDifference) {
yawDifference = BuildOrientationFromYaw(yawDifference - (1.0471973f));
} else {
yawDifference = BuildOrientationFromYaw((1.0471973f) + yawDifference);
}
Vec2_RotateY(&item->velocity, &item->velocity, -yawDifference);
}
}
int Item_CheckWallCollision(ItemMotionView *item, Vec *outNormal,
Vec *outHitPosition)
{
Vec nextPosition;
Vec normal;
Vec hitPosition;
Vec rayFrom;
Vec rayTo;
Vec incomingVelocity;
Vec wallNormal;
if (item == 0) {
return 0;
}
Vec3_Add_DestFirst(&nextPosition, &item->position, &item->velocity);
rayTo = nextPosition;
rayFrom = item->position;
if (ItemObject_RaycastWallStub(&rayFrom, &rayTo, &hitPosition, &normal) != 0) {
if (item->wallResponseMode != 0) {
wallNormal = normal;
incomingVelocity = item->velocity;
Vec3_OrthoProjectThenScaleByLen(&item->velocity, &incomingVelocity,
&wallNormal);
return 0;
}
if (outNormal != 0) {
Vec3_Copy(outNormal, &normal);
}
if (outHitPosition != 0) {
Vec3_Copy(outHitPosition, &hitPosition);
}
if (item->alias != 0x3E && item->alias != 0x87 && item->alias != 0x2F) {
Voice_TryEnqueueAnnouncerByPhase(item->voiceDriver);
}
return 1;
}
return 0;
}

/* ==== game/Item_DecayVelocityScalar.c (0x800d9d50) ==== */
void Item_DecayVelocityScalar(void *item, float scalar)
{
if (item != 0) {
float *velocity = (float *)((char *)item + 0xC4);
*velocity = (0.9f) * *velocity + (0.1f) * scalar;
}
}

/* ==== game/ItemHoming.c (0x800d9d74) ==== */
#pragma use_lmw_stmw on
#include "game/types/Float3.h"
typedef struct ItemHomingView {
char pad0[0xA0];
Vec position;
char padAC[0xC];
Vec velocity;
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
extern float Vec3_HorizontalYawTo(const Vec *from, const Vec *to);
extern void Vec2_RotateY(Vec *out, const Vec *in, float yaw);
extern unsigned char ItemObject_RaycastWallStub(Vec *from, Vec *to,
Vec *hit, Vec *normal);
extern RaceContextSlot *GetRaceContextPtr(void);
extern RaceContextSlot *RaceContextSlot_GetIfAlive(RaceContextSlot *context, int index);
extern float Vec3_HorizontalDistance(const Vec *a, const Vec *b);
extern Float3 Item_HomingScanAndSteer_rodata_8032DDC4[];
extern Float3 Item_HomingScanAndSteer_rodata_8032DDD0[];
static inline float ItemHoming_GetTargetYaw(const Vec *origin, void *driver)
{
Vec targetPosition;
Mtx44_GetTranslation_RowMajor(&targetPosition,
KartDriver_GetKartRootMtx(driver));
return Vec3_HorizontalYawTo(origin, &targetPosition);
}
static inline void *ItemHoming_FindTarget(Vec *scanOrigin, void *owner, float currentYaw)
{
void *bestDriver;
int index;
void *driver;
float bestAngle;
float angle;
Vec candidatePosition;
bestDriver = 0;
index = 0;
for (; index < 128; index++) {
RaceSlotView *slot = (RaceSlotView *)RaceContextSlot_GetIfAlive(GetRaceContextPtr(), index);
if (slot != 0 && ((unsigned int)slot->type <= 3 || slot->type == 6)) {
driver = slot->driver;
if (owner == 0 || owner != driver) {
float distance;
Mtx44_GetTranslation_RowMajor(&candidatePosition,
KartDriver_GetKartRootMtx(driver));
angle = FAbs_FloatAsDouble(BuildOrientationFromYaw(
Vec3_HorizontalYawTo(scanOrigin, &candidatePosition) - currentYaw));
distance = Vec3_HorizontalDistance(scanOrigin, &candidatePosition);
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
Vec origin;
Vec avoidTo;
Vec avoidFrom;
Vec scanOrigin;
Vec directTo;
Vec directFrom;
Float3 turnFactors;
Float3 probeDistances;
Vec avoidNormal;
Vec avoidHit;
Vec avoidProbe;
Vec directNormal;
Vec directHit;
Vec directProbe;
float currentYaw;
float adjustment;
if (item == 0) {
return;
}
if (yaw != 0) {
currentYaw = *yaw;
} else {
currentYaw = Vec3_ToYaw(&item->velocity);
}
origin = item->position;
if (item->targetDriver != 0) {
{
float targetYaw = ItemHoming_GetTargetYaw(&origin, item->targetDriver);
GetSpawnPosition(&directProbe, (0.0f), (0.0f), (15.0f));
Vec2_RotateY(&directProbe, &directProbe, targetYaw);
Vec3_Add_DestFirst(&directProbe, &origin, &directProbe);
directTo = directProbe;
directFrom = origin;
if (ItemObject_RaycastWallStub(&directFrom, &directTo,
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
GetSpawnPosition(&avoidProbe, (0.0f), (0.0f),
*probeDistance);
Vec2_RotateY(&avoidProbe, &avoidProbe, BuildOrientationFromYaw(
(0.017453289f) * ((45.0f) * *turnFactor) + currentYaw));
Vec3_Add_DestFirst(&avoidProbe, &origin, &avoidProbe);
avoidTo = avoidProbe;
avoidFrom = origin;
if (ItemObject_RaycastWallStub(&avoidFrom, &avoidTo,
&avoidHit, &avoidNormal) != 0) {
float relativeYaw;
currentYaw -= Vec3_ToYaw(&avoidNormal);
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
Vec2_RotateY(&item->velocity, &item->velocity, adjustment);
if (yaw != 0) {
*yaw = Vec3_ToYaw(&item->velocity);
}
}
}

/* ==== game/ItemAcceleration.c (0x800da118) ==== */
typedef struct ItemAccelerationView {
char pad0[0xB0];
float yaw;
char padB4[4];
Vec velocity;
} ItemAccelerationView;
void Item_AccelClampVelocity(ItemAccelerationView *item, float maxSpeed,
float increment)
{
float speed;
float nextSpeed;
float inverseSpeed;
if (item == 0) {
return;
}
speed = Vec3_Magnitude_Wrapper(&item->velocity);
nextSpeed = speed + increment;
if (maxSpeed < nextSpeed) {
nextSpeed = maxSpeed;
}
if ((0.0f) < nextSpeed) {
if ((0.0f) < speed) {
inverseSpeed = (1.0f) / speed;
Vec3_Scale(inverseSpeed * nextSpeed, &item->velocity, &item->velocity);
} else {
GetSpawnPosition(&item->velocity, (0.0f), (0.0f),
nextSpeed);
Vec2_RotateY(&item->velocity, &item->velocity, item->yaw);
}
} else {
GetSpawnPosition(&item->velocity, (0.0f), (0.0f),
(0.0f));
}
}

/* ==== game/ItemLaunch.c (0x800da1e4) ==== */
typedef struct ItemLaunchView {
unsigned char pad00[0x2C];
float launchScalar;
unsigned char pad30[0x70];
Vec position;
unsigned char padAC[4];
float yaw;
unsigned char padB4[4];
Vec velocity;
unsigned char padC4[0xC0];
void *kart;
unsigned char pad188[8];
Vec direction;
} ItemLaunchView;
extern void Mtx44_Inverse_GaussJordan(void *, const void *);
extern void Mtx44_TransformVec3(Vec *out, const void *matrix, const Vec *in);
static inline void BendLaunchVelocity(Vec *velocity, Vec position,
float yaw, float length, float bend)
{
Vec probe;
float heightA, heightB;
Vec positionCopy, probeCopy;
GetSpawnPosition(velocity, (0.0f), (0.0f), length);
Vec2_RotateY(velocity, velocity, yaw);
positionCopy = position;
if (ItemObject_GetGroundTypeAt(&positionCopy, &heightA, 0) != 0) {
GetSpawnPosition(&probe, (0.0f), (0.0f), (2e+01f));
Vec2_RotateY(&probe, &probe, yaw);
Vec3_Add_DestFirst(&probe, &position, &probe);
probeCopy = probe;
if (ItemObject_GetGroundTypeAt(&probeCopy, &heightB, 0) != 0) {
float reciprocal;
heightA = position.y - heightA;
probe.y = heightB + heightA;
Vec3_Subtract_DestFirst(velocity, &probe, &position);
reciprocal = (1.0f) / Vec3_Magnitude_Wrapper(velocity);
Vec3_Scale(length * reciprocal, velocity, velocity);
}
}
heightA = Vec3_ToYaw(velocity);
Vec2_RotateY(velocity, velocity, -heightA);
Vec2_RotateX(velocity, velocity, bend);
Vec2_RotateY(velocity, velocity, heightA);
}
static inline void ClampLaunchPosition(ItemLaunchView *self, void *kart, Vec position,
float *matrix, float *inverse)
{
Vec localPosition;
Vec transformCopy1;
Vec transformCopy2;
Vec3_Copy(&localPosition, &position);
Mtx_TransposeToMtx44(matrix, KartDriver_GetKartRootMtx(kart));
Mtx44_Inverse_GaussJordan(inverse, matrix);
transformCopy1 = localPosition;
Mtx44_TransformVec3(&localPosition, inverse, &transformCopy1);
localPosition.x = (0.0f);
transformCopy2 = localPosition;
Mtx44_TransformVec3(&self->position, matrix, &transformCopy2);
}
void Item_InitLaunchFromKart(float distance, float bend, ItemLaunchView *self, const Vec *origin)
{
float inverse[16];
float matrix[16];
Vec jointRelative;
if (self != 0) {
self->launchScalar = (1.0f);
self->yaw = Vec3_ToYaw(&self->direction);
if (origin != 0) {
Mtx44_GetTranslation_RowMajor(&jointRelative,
KartDriver_GetJointByIdx(self->kart, 12));
Vec3_Subtract_DestFirst(&jointRelative, &jointRelative, origin);
Vec2_RotateY(&jointRelative, &jointRelative, -self->yaw);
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

/* ==== game/ItemFlyingRender.c (0x800da63c) ==== */
typedef float Matrix4[4][4];
typedef float Matrix3x4[3][4];
typedef struct ItemFlyingRenderView {
char pad0[0x2C];
float renderBlend;
char pad30[0x18];
Matrix3x4 renderMatrix;
char pad78[0x28];
Vec position;
char padAC[0x18];
float scale;
char padC8[0xBC];
void *driver;
} ItemFlyingRenderView;
extern void GabyouItem_BuildOrUpdateAttachTransform_p8(Matrix4 out,
void *attachment,
void *driver);
extern void Matrix4_Identity(Matrix4 out);
extern void Mtx44_Scale_Uniform(float scale, Matrix4 out, const Matrix4 in);
extern void Matrix4_PreMultiplyRotY(float yaw, Matrix4 out, const Matrix4 in);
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
Mtx44_Scale_Uniform(item->scale, localTransform, localTransform);
Matrix4_PreMultiplyRotY(yaw, localTransform, localTransform);
Matrix4_PreMultiplyTranslation((0.0f), height * item->scale, (0.0f), localTransform, localTransform);
Matrix4_Multiply(attachmentTransform, localTransform, attachmentTransform);
DbgScene_CopyMatrix3x4Transpose(item->renderMatrix, attachmentTransform);
Mtx44_GetTranslation_RowMajor(&item->position, item->renderMatrix);
}

/* ==== game/ItemCharacterRender.c (0x800da740) ==== */
typedef struct KartDriverCharacterView {
char pad0[0x1F8];
unsigned int characterId;
} KartDriverCharacterView;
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
Vec position;
char padAC[0x18];
float scale;
char padC8[0xBC];
KartDriverCharacterView *driver;
} ItemCharacterRenderView;
extern void KartDriver_BuildJoint12EulerTransform(ItemRenderStateView *render,
KartDriverCharacterView *driver, const Vec *offset, const Vec *euler,
float scale);
void Item_RenderCharacterScaledFromJoint12(ItemCharacterRenderView *item,
Vec offset, Vec euler, int mode, float scale)
{
Vec offsetCopy;
Vec eulerCopy;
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
Mtx44_GetTranslation_RowMajor(&item->position, item->render.matrix);
}
#ifndef __MWERKS__
/* Entry for the units that pass the two by-value vectors as addresses of
 * their own copies, which is the same call under MWCC (see
 * SoundMgr_PlaySE_Positional.c). */
void Item_RenderCharacterScaledFromJoint12_ByAddress(ItemCharacterRenderView *item, const Vec *offset, const Vec *euler, int mode, float scale)
{
Item_RenderCharacterScaledFromJoint12(item, *offset, *euler, mode, scale);
}
#endif

/* ==== game/ItemHandheldRender.c (0x800da890) ==== */
typedef struct ItemHandheldRenderView {
char pad0[0x2C];
float blend;
char pad30[0x18];
Matrix3x4 matrix;
char pad78[0x28];
Vec position;
char padAC[0x18];
float scale;
char padC8[0xBC];
KartDriverCharacterView *driver;
} ItemHandheldRenderView;
extern void Mtx44_GetTranslation_ColMajor(Vec *, const Matrix4);
extern void Matrix4_Copy(Matrix4 out, const Matrix4 in);
extern void Mtx44_Translate(float out[4][4], float in[4][4], const Vec *offset);
extern void Matrix4_Identity(Matrix4);
extern void Matrix4_PreMultiplyRotX(float, Matrix4 out, const Matrix4 in);
extern void Matrix4_PreMultiplyRotZ(float, Matrix4 out, const Matrix4 in);
void Item_RenderHandheldByCharacter(ItemHandheldRenderView *item,
const Vec *offset, const Vec *rotation,
int mode, float baseScale)
{
Matrix4 root;
Matrix4 work;
Matrix4 local;
Vec rootPosition;
Vec jointPosition;
Vec translation;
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
Mtx_TransposeToMtx44(root, *(Matrix3x4 *)KartDriver_GetKartRootMtx(item->driver));
Mtx44_GetTranslation_ColMajor(&rootPosition, root);
Mtx44_GetTranslation_RowMajor(&jointPosition,
*(Matrix3x4 *)KartDriver_GetJointByIdx(item->driver, 12));
Matrix4_Copy(work, root);
Matrix4_PreMultiplyTranslation(-rootPosition.x, -rootPosition.y, -rootPosition.z, work, work);
translation = jointPosition;
Mtx44_Translate(work, work, &translation);
Matrix4_Identity(local);
Matrix4_PreMultiplyRotX(rotation->x, local, local);
Matrix4_PreMultiplyRotZ(rotation->z, local, local);
Matrix4_PreMultiplyRotY(rotation->y, local, local);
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
Matrix4_PreMultiplyTranslation(offset->x * renderScale, offset->y * renderScale + height, offset->z * renderScale, local, local);
Matrix4_Multiply(work, local, work);
Matrix4_Identity(local);
Mtx44_Scale_Uniform(item->scale, local, local);
Matrix4_Multiply(work, local, work);
DbgScene_CopyMatrix3x4Transpose(item->matrix, work);
Mtx44_GetTranslation_RowMajor(&item->position, item->matrix);
}

/* ==== game/GabyouItem.c (0x800dabbc) ==== */
#include "game/objview/item_state_private.h"
typedef struct HandDriver { unsigned char pad[0x1f8]; unsigned int kind; } HandDriver;
typedef struct GabyouHandItem {
unsigned char pad0[0x2c]; float growth;
unsigned char pad30[0x18]; float matrix[3][4];
unsigned char pad78[0x28]; Vec position;
unsigned char padac[0x18]; float scale;
unsigned char padc8[0xbc]; HandDriver *driver;
} GabyouHandItem;
extern void Matrix4_Identity(float [4][4]);
static inline void GabyouItem_Grow(GabyouHandItem *item, float rate)
{
float maximum = 1.0f;
item->growth += rate;
if (maximum < item->growth) item->growth = maximum;
}


void GabyouItem_BuildLocalTransformFromHandJoint(float height, float yaw, float scale, GabyouHandItem *item, int mode)
{
float root[4][4];
float local[4][4];
float adjust[4][4];
Vec rootPos;
Vec handPos;
float factor;
float offset;
Vec handPosCopy;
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
Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(item->driver));
Mtx44_GetTranslation_ColMajor(&rootPos, root);
Mtx44_GetTranslation_RowMajor(&handPos, KartDriver_GetJointByIdx(item->driver, 12));
Matrix4_Copy(local, root);
Matrix4_PreMultiplyTranslation(-rootPos.x, -rootPos.y, -rootPos.z, local, local);
handPosCopy = handPos;
Mtx44_Translate(local, local, &handPosCopy);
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
Matrix4_PreMultiplyTranslation((0.0f), height * item->scale + offset, (0.0f), adjust, adjust);
Matrix4_PreMultiplyRotY(yaw, adjust, adjust);
Matrix4_Multiply(local, adjust, local);
Matrix4_Identity(adjust);
Mtx44_Scale_Uniform(item->scale, adjust, adjust);
Matrix4_Multiply(local, adjust, local);
DbgScene_CopyMatrix3x4Transpose(item->matrix, local);
Mtx44_GetTranslation_RowMajor(&item->position, item->matrix);
}
}


/* ==== game/ItemObject_DecrementCategoryBudget.c (0x800dae88) ==== */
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

/* ==== game/ItemHitPropagation.c (0x800daebc) ==== */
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
#include "game/types/HitItem.h"
extern void ItemHit_Dispatch(ItemObject *item, signed char mode,
Vec *position, KartDriver *driver);
extern void ItemEffectBus_OrMask(void *effects, unsigned long long mask);
extern float Vec3_DistanceSqrt(const Vec *a, const Vec *b);
extern const Vec Item_PropagateHitToDriversInRadius_rodata_8032DDF4;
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
HitRaceSlot *slot = (HitRaceSlot *)RaceContextSlot_GetIfAlive(GetRaceContextPtr(), i);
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
ItemHit_Dispatch((ItemObject *)item, 0, &item->position, (KartDriver *)driver);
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
Vec position;
Vec origin;
float radius;
if (item == 0) {
return;
}
radius = item->radiusScale * g_itemDescriptorTable[item->kind_01C].radius;
radius = (5.0f) + radius;
for (i = 0; i < 128; i++) {
HitRaceSlot *slot = (HitRaceSlot *)RaceContextSlot_GetIfAlive(GetRaceContextPtr(), i);
int classification;
if (slot == 0) {
continue;
}
if ((unsigned int)slot->kind <= 3 || slot->kind == 6) {
driver = slot->driver;
if (excluded != 0 && excluded == driver) {
continue;
}
Mtx_TransposeToMtx44(&matrix, KartDriver_GetKartRootMtx(driver));
position = Item_PropagateHitToDriversInRadius_rodata_8032DDF4;
origin = position;
Mtx44_TransformVec3(&position, &matrix, &origin);
if (Vec3_DistanceSqrt(&item->position, &position) < radius) {
classification = HitDriver_Classify((const HitKartObject *)driver);
switch (classification) {
case 1:
ItemHit_Dispatch((ItemObject *)item, 0, &position, (KartDriver *)driver);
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

/* ==== game/ItemObject_TargetFirstHomingMatch.c (0x800db2b0) ==== */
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

/* ==== game/ItemGroundExplosion.c (0x800db3c0) ==== */
typedef struct ItemExplosionView {
unsigned char pad00[0xA0];
Vec position;
unsigned char padAC[4];
float yaw;
unsigned char padB4[4];
Vec direction;
unsigned char padC4[0xC0];
void* driver;
unsigned char pad188[8];
Vec orientation;
} ItemExplosionView;
typedef struct ExplosionEffectView {
unsigned char pad00[0x8C];
Vec position;
unsigned char pad98[0xC];
Vec velocity;
unsigned char padB0[0x6C];
void* driver;
Vec localPosition;
unsigned char pad12C[0x65];
unsigned char active;
} ExplosionEffectView;
extern float Vec3_ToYaw(const Vec*);
extern void GetSpawnPosition(Vec*, float, float, float);
extern void Vec2_RotateY(Vec*, const Vec*, float);
extern void Vec2_RotateX(Vec*, const Vec*, float);
extern void Vec3_Subtract_DestFirst(Vec*, const Vec*, const Vec*);
extern float Rand_RangeFloat(float, float);
extern void Effect_ExplosionPiece_Update(void);
extern void Effect_KartJoint12_3Stage_Update(void);
extern void SoundMgr_PlaySE_Positional(unsigned int sound, const Vec *position,
int mode);
void Item_SpawnGroundExplosionAndFX(ItemExplosionView* self)
{
float inverseMatrix[4][4];
Vec origin, transformPosition, soundPosition, secondPosition, firstPosition, probe;
float secondHeight, firstHeight;
float yaw;
ExplosionEffectView* effect;
int i;
if (self != 0) {
self->yaw = Vec3_ToYaw(&self->orientation);
yaw = self->yaw;
origin = self->position;
GetSpawnPosition(&self->direction, (0.0f), (0.0f), (1e+01f));
Vec2_RotateY(&self->direction, &self->direction, yaw);
firstPosition = origin;
if (ItemObject_GetGroundTypeAt(&firstPosition, &firstHeight, 0) != 0) {
GetSpawnPosition(&probe, (0.0f), (0.0f), (2e+01f));
Vec2_RotateY(&probe, &probe, yaw);
Vec3_Add_DestFirst(&probe, &origin, &probe);
secondPosition = probe;
if (ItemObject_GetGroundTypeAt(&secondPosition, &secondHeight, 0) != 0) {
firstHeight = origin.y - firstHeight;
probe.y = secondHeight + firstHeight;
Vec3_Subtract_DestFirst(&self->direction, &probe, &origin);
Vec3_Scale((1e+01f) * ((1.0f) / Vec3_Magnitude_Wrapper(&self->direction)), &self->direction, &self->direction);
}
}
firstHeight = Vec3_ToYaw(&self->direction);
Vec2_RotateY(&self->direction, &self->direction, -firstHeight);
Vec2_RotateX(&self->direction, &self->direction, (-0.26179934f));
Vec2_RotateY(&self->direction, &self->direction, firstHeight);
for (i = 0; i < 6; ++i) {
effect = (ExplosionEffectView *)DrawEffect_SpawnDirect((void *)Effect_ExplosionPiece_Update);
if (effect != 0) {
Vec3_Copy(&effect->position, &self->position);
GetSpawnPosition(&effect->velocity, (0.0f), (0.0f), (1.0f));
Vec2_RotateX(&effect->velocity, &effect->velocity,
(0.017453289f) * Rand_RangeFloat((-1.8e+02f), (1.8e+02f)));
Vec2_RotateY(&effect->velocity, &effect->velocity,
(0.017453289f) * Rand_RangeFloat((-1.8e+02f), (1.8e+02f)));
effect->active = 1;
effect->driver = self->driver;
GetSpawnPosition(&effect->localPosition, (1.0f), (1.0f), (1.0f));
}
}
effect = (ExplosionEffectView *)DrawEffect_SpawnDirect((void *)Effect_KartJoint12_3Stage_Update);
if (effect != 0) {
Mtx_TransposeToMtx44(inverseMatrix, KartDriver_GetKartRootMtx(self->driver));
Mtx44_Inverse_GaussJordan(inverseMatrix, inverseMatrix);
transformPosition = self->position;
Mtx44_TransformVec3(&effect->localPosition, inverseMatrix, &transformPosition);
effect->driver = self->driver;
}
soundPosition = self->position;
SoundMgr_PlaySE_Positional(0x62, &soundPosition, 0);
}
}

/* ==== game/ItemObject_DispatchVtable1C_IfBoundedItem.cpp (0x800db6bc) ==== */
C_REGION_END
#pragma cplusplus on
#include "game/types/KartDriver.h"
extern "C"{
int ItemAlias_DestToSource(int, int);
unsigned char ItemAliasTable_LookupSlotIndex(unsigned char);
void KartDriver_GrantItemIfBounded(KartDriver *kart, int id, unsigned char force) {
if (kart != 0 && id != -1) {
if (ItemAliasTable_LookupSlotIndex(ItemAlias_DestToSource(id, 0)) < 0x44) {
kart->hitReaction->GrantItem(id, force);
}
}
}
int KartDriver_CancelItem(KartDriver *kart) {
if (kart != 0) {
return kart->hitReaction->CancelItem();
}
return -1;
}
}

/* ==== game/ItemTrackedHoming.c (0x800db784) ==== */
#pragma cplusplus off
C_REGION_BEGIN
void Item_ComputeYawRelativeApproach(Vec *out, void *kart,
const Vec *position, const Vec *direction)
{
Vec approach;
Vec kartPosition;
Vec relativePosition;
float yaw;
Vec3_Copy(&approach, direction);
Vec3_Magnitude_Wrapper(&approach);
yaw = Vec3_ToYaw(&approach);
Mtx44_GetTranslation_RowMajor(&kartPosition, KartDriver_GetKartRootMtx(kart));
Vec3_Subtract_DestFirst(&relativePosition, position, direction);
Vec2_RotateY(&approach, &approach, BuildOrientationFromYaw(
-yaw + Vec3_HorizontalYawTo(&kartPosition, &relativePosition)));
Vec3_Scale((0.5f), &approach, &approach);
Vec3_Copy(out, &approach);
}

/* ==== game/ItemTrackedHomingState.c (0x800db864) ==== */
typedef struct ItemTrackedHomingView {
char pad0[0xA0];
Vec position;
char padAC[0x18];
float scale;
signed char state;
char padC9[0x43];
float gain;
} ItemTrackedHomingView;
static inline float ItemTrackedHoming_GetGain(ItemTrackedHomingView *item) { return item->gain; }
extern void Vec3_ScaleXZ(Vec *out, const Vec *in, float scale);
int Item_AdvanceTrackedHomingState(ItemTrackedHomingView *item, Vec *velocity,
float step)
{
Vec position;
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
Vec3_Copy(&position, &item->position);
targetY = (5e+01f) * item->scale;
lowProduct = ItemTrackedHoming_GetGain(item) * ((1e+01f) * item->scale);
lowSpeed = lowProduct;
highSpeed = ItemTrackedHoming_GetGain(item) * ((4e+01f) * item->scale);
if (FAbs_FloatAsDouble(targetY - velocity->y) < step) {
velocity->y = targetY;
} else if (velocity->y < targetY) {
velocity->y += step;
} else {
velocity->y -= step;
}
desiredSpeed = velocity->y * ((highSpeed - lowSpeed) / targetY) + lowSpeed;
currentSpeed = Vec3_HorizontalMagnitude(velocity);
Vec3_ScaleXZ(velocity, velocity, (1.0f) / currentSpeed);
if (FAbs_FloatAsDouble(desiredSpeed - currentSpeed) < (0.5f) * step) {
nextSpeed = desiredSpeed;
} else if (currentSpeed < desiredSpeed) {
nextSpeed = currentSpeed + (0.5f) * step;
} else {
nextSpeed = currentSpeed - (0.5f) * step;
}
Vec3_ScaleXZ(velocity, velocity, nextSpeed);
Vec2_RotateY(velocity, velocity, (0.017453289f) * ((18.0f) * step));
return item->state == 2;
}

/* ==== game/ItemGroundProbes.c (0x800dba00) ==== */
float Item_ProbeLateralGroundPitch(const Vec *origin, float yaw,
float distance, float heightAdjustment)
{
Vec probe;
Vec firstPosition;
Vec secondPosition;
float pitch = 0.0f;
GetSpawnPosition(&probe, -distance, pitch, pitch);
Vec2_RotateY(&probe, &probe, yaw);
Vec3_Add_DestFirst(&probe, &probe, origin);
firstPosition = probe;
if (ItemObject_GetGroundTypeAt(&firstPosition, &probe.y, 0) != 0) {
probe.y += heightAdjustment;
Vec3_Subtract_DestFirst(&probe, &probe, origin);
pitch = Vec3_ToPitch(&probe);
} else {
GetSpawnPosition(&probe, distance, (0.0f), (0.0f));
Vec2_RotateY(&probe, &probe, yaw);
Vec3_Add_DestFirst(&probe, &probe, origin);
secondPosition = probe;
if (ItemObject_GetGroundTypeAt(&secondPosition, &probe.y, 0) != 0) {
probe.y += heightAdjustment;
Vec3_Subtract_DestFirst(&probe, origin, &probe);
pitch = Vec3_ToPitch(&probe);
}
}
return pitch;
}
float Item_ProbeForwardGroundPitch(const Vec *origin, float yaw,
float distance, float heightAdjustment)
{
Vec probe;
Vec firstPosition;
Vec secondPosition;
float pitch = 0.0f;
GetSpawnPosition(&probe, pitch, pitch, distance);
Vec2_RotateY(&probe, &probe, yaw);
Vec3_Add_DestFirst(&probe, &probe, origin);
firstPosition = probe;
if (ItemObject_GetGroundTypeAt(&firstPosition, &probe.y, 0) != 0) {
probe.y += heightAdjustment;
Vec3_Subtract_DestFirst(&probe, &probe, origin);
pitch = Vec3_ToPitch(&probe);
} else {
GetSpawnPosition(&probe, (0.0f), (0.0f), -distance);
Vec2_RotateY(&probe, &probe, yaw);
Vec3_Add_DestFirst(&probe, &probe, origin);
secondPosition = probe;
if (ItemObject_GetGroundTypeAt(&secondPosition, &probe.y, 0) != 0) {
probe.y += heightAdjustment;
Vec3_Subtract_DestFirst(&probe, origin, &probe);
pitch = Vec3_ToPitch(&probe);
}
}
return pitch;
}

/* ==== game/Item_BendVelocityByGroundProbe.c (0x800dbd48) ==== */
static inline void BendInYawFrame(Vec *vel, float pitch, float *yaw)
{
*yaw = Vec3_ToYaw(vel);
Vec2_RotateY(vel, vel, -*yaw);
Vec2_RotateX(vel, vel, pitch);
Vec2_RotateY(vel, vel, *yaw);
}
void Item_BendVelocityByGroundProbe(Vec *vel, const Vec *pos, float yaw, float speed, float pitch)
{
Vec probe;
float groundY;
float probeY;
Vec posCopy, probeCopy;
GetSpawnPosition(vel, 0.0f, 0.0f, speed);
Vec2_RotateY(vel, vel, yaw);
posCopy = *pos;
if (ItemObject_GetGroundTypeAt(&posCopy, &groundY, 0)) {
GetSpawnPosition(&probe, 0.0f, 0.0f, 20.0f);
Vec2_RotateY(&probe, &probe, yaw);
Vec3_Add_DestFirst(&probe, pos, &probe);
probeCopy = probe;
if (ItemObject_GetGroundTypeAt(&probeCopy, &probeY, 0)) {
groundY = pos->y - groundY;
probe.y = probeY + groundY;
Vec3_Subtract_DestFirst(vel, &probe, pos);
Vec3_Scale(speed * (1.0f / Vec3_Magnitude_Wrapper(vel)), vel, vel);
}
}
BendInYawFrame(vel, pitch, &groundY);
}

/* ==== game/GabyouItem_BuildOrUpdateAttachTransform.c (0x800dbef8) ==== */
#include "game/types/ItemObject.h"
struct Accessory;
struct DriverTail;
struct EffectState;
struct HSD_JObj;
struct clHitReaction;
struct ItemEffectBus;
struct KartHelper;
struct Normal3D;
struct TireFX;
extern unsigned char GabyouItem_BuildOrUpdateAttachTransform_rodata_8032D9C8[];
extern float Mtx44_GetYawOfPosZ_Padded(void *mtx);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void SpriteSlot_TickAnim(void *slot);
extern void JointByName_GetMatrix4x4Transposed(float dst[4][4], void *slot, const unsigned char *name);
static inline float Gabyou_HandHeight(KartDriver *kart)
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
static inline float Gabyou_ClassScale(KartDriver *kart)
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
void GabyouItem_BuildOrUpdateAttachTransform(float dst[4][4], ItemObject *item, KartDriver *kart)
{
unsigned char *base = GabyouItem_BuildOrUpdateAttachTransform_rodata_8032D9C8;
float m[4][4];
float root[4][4];
float mtx[4][4];
float sm[4][4];
Vec pos;
Vec rot;
Vec rootPos;
Vec handPos;
float scale;
float frame;
float a;
float b;
float t;
float x;
Vec posCopy, handPosCopy;
pos = *(Vec *)(base + 0x414);
if (kart != 0) {
Mtx44_GetTranslation_RowMajor(&pos, KartDriver_GetJointByIdx(kart, 0xC));
pos.y += Gabyou_HandHeight(kart);
}
rot = *(Vec *)(base + 0x420);
if (kart != 0) {
rot.y = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(kart));
}
scale = 1.0f;
if (kart != 0) {
scale = Gabyou_ClassScale(kart);
}
if (item == 0) {
Matrix4_Identity(m);
Mtx44_Scale_Uniform(scale, m, m);
Matrix4_PreMultiplyRotY(rot.y, m, m);
posCopy = pos;
Mtx44_Translate(m, m, &posCopy);
Matrix4_Copy(dst, m);
return;
}
item->scale = scale;
pos.y += -1.5f * item->scale;
Vec3_Copy(&item->position, &pos);
Vec3_Copy(&item->rotation, &rot);
Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(kart));
Mtx44_GetTranslation_ColMajor(&rootPos, root);
Mtx44_GetTranslation_RowMajor(&handPos, KartDriver_GetJointByIdx(kart, 0xC));
Matrix4_Copy(mtx, root);
Matrix4_PreMultiplyTranslation(-rootPos.x, -rootPos.y, -rootPos.z, mtx, mtx);
handPosCopy = handPos;
Mtx44_Translate(mtx, mtx, &handPosCopy);
Matrix4_Identity(sm);
Mtx44_Scale_Uniform(item->scale, sm, sm);
Matrix4_PreMultiplyTranslation(0.0f, Gabyou_HandHeight(kart), 0.0f, sm, sm);
Matrix4_Multiply(mtx, sm, mtx);
DbgScene_CopyMatrix3x4Transpose(item->sprite.matrix, mtx);
if (kart != 0) {
frame = kart->animFrame;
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
if (FAbs_FloatAsDouble(10.0f - t) < 1.3000001f) {
if (FAbs_FloatAsDouble(b - (1.3000001f + t)) < 1.3000001f) {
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

/* ==== game/ItemObject_AllocGabyou.c (0x800dc418) ==== */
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
extern void ItemObject_NullTick(void);
extern void SpriteSlot_InitNonLoop(void *slot, int model);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float t);
GabyouSprite *ItemObject_AllocGabyou(void)
{
GabyouSprite *e = ItemObject_AllocFromPool(ItemObject_NullTick);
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

/* ==== game/FindNearestDriverWithinConeAndRadius.c (0x800dc4c8) ==== */
#include "game/types/RaceContextSlot.h"
void *FindNearestDriverWithinConeAndRadius(const Vec *pos, void *exclude, int byDistance,
float yaw, float cone, float radius)
{
void *best = 0;
float bestAngle;
float bestDist;
Vec p;
int i;
for (i = 0; i < 0x80; i++) {
RaceContextSlot *slot = (RaceContextSlot *)RaceContextSlot_GetIfAlive(GetRaceContextPtr(), i);
if (slot != 0 && ((unsigned int)slot->type <= 3 || slot->type == 6)) {
void *driver = slot->ownerKart;
float angle;
float dist;
if (exclude != 0 && exclude == driver) {
continue;
}
Mtx44_GetTranslation_RowMajor(&p, KartDriver_GetKartRootMtx(driver));
angle = FAbs_FloatAsDouble(BuildOrientationFromYaw(Vec3_HorizontalYawTo(pos, &p) - yaw));
dist = Vec3_HorizontalDistance(pos, &p);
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

/* ==== game/FinalLapCoinJump_CheckActiveForObject.c (0x800dc638) ==== */
struct Accessory;
struct DriverTail;
struct EffectState;
struct HSD_JObj;
struct clHitReaction;
struct ItemEffectBus;
struct KartHelper;
struct Normal3D;
struct TireFX;
extern unsigned char g_finalLapCoinJumpEnabled;
int FinalLapCoinJump_CheckActiveForObject(KartDriver *object)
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

/* ==== game/KartDriver_GetJoint13_WorldPos.c (0x800dc690) ==== */
void KartDriver_GetJoint13_WorldPos(float *out, void *driver)
{
Mtx44_GetTranslation_RowMajor(out, KartDriver_GetJointByIdx(driver, 0xd));
}

/* ==== game/KartDriver_TransformWorldToLocalY0.c (0x800dc6d0) ==== */
void KartDriver_TransformWorldToLocalY0(Vec *out, const Vec *world, void *kart)
{
float m[4][4];
float inv[4][4];
Vec v;
Vec vCopy1, vCopy2;
Vec3_Copy(&v, world);
Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(kart));
Mtx44_Inverse_GaussJordan(inv, m);
vCopy1 = v;
Mtx44_TransformVec3(&v, inv, &vCopy1);
v.x = (0.0f);
vCopy2 = v;
Mtx44_TransformVec3(out, m, &vCopy2);
}

/* ==== game/KartCharacterParam.c (0x800dc784) ==== */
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
C_REGION_END


/* ---- item hit delivery (0x800DCA70..0x800DD5FC) ---- */
#pragma cplusplus on
/* ---- ItemHit_Dispatch.cpp ---- */
/* ItemHit_Dispatch (0x800DCA70): deliver an item hit to the kart it touched
 * (explicit kart, or the one in the item's hit-registry slot), show the hit
 * message, work out the impact point and spawn the hit effect there.
 * C++ for the virtual-call sequence on the kart's hit sink (vtable +0x8). */
#include "game/types/size_t.h"
#include "game/ItemModelTables.h"
#include "game/types/CameraView.h"
#include "game/types/DrawEffect.h"
#include "game/types/clHitReaction.h"
#include "game/types/ItemClassRow.h"
#include "game/types/ItemObject.h"
#include "game/types/RaceContextSlot.h"

extern "C" {
extern ItemClassRow g_itemClassTable[];
extern CameraView lbl_805DF3D0;
extern unsigned char g_finalLapCoinJumpEnabled;

extern int ItemAlias_SourceToDest(unsigned char id);
extern void *memcpy(void *dst, const void *src, size_t n);
extern void HitMessageOverlay_Show(void *owner, void *kart, int flag);
extern void KartSlot_RecordItemHit(void *kart, int kind, unsigned char cls);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern int JointByName_GetWorldPosition(Vec *out, void *slot, const char *name);
extern void Vec3_Subtract_DestFirst(Vec *dst, const Vec *a, const Vec *b);
extern void Vec3_Add_DestFirst(Vec *dst, const Vec *a, const Vec *b);
extern float Vec3_Magnitude_Wrapper(const Vec *v);
extern float Vec3_HorizontalMagnitude(const Vec *v);
extern void Vec3_Scale(float s, Vec *dst, const Vec *src);
extern void Vec3_ScaleXZ(Vec *dst, const Vec *src, float s);
extern DrawEffect *DrawEffect_SpawnByType(unsigned char type);
}

static inline KartDriver *ItemHit_GetContactKart(ItemObject *self)
{
    ItemWorkCommon *w;
    int slot;

    if (self == 0) {
        return 0;
    }
    w = &self->common;
    if (w->contactState == 0) {
        return 0;
    }
    slot = w->contactSlot;
    if (slot == -1) {
        return 0;
    }
    return RaceContextSlot_GetIfAlive(GetRaceContextPtr(), slot)->targetKart;
}

static inline int Kart_HasCoinJumpSlot(KartDriver *kart)
{
    if (kart == 0) {
        return 0;
    }
    if (kart->visible_238 != 0) {
        return 1;
    }
    return 0;
}

static inline unsigned char Kart_IsFinalLapCoinJump(KartDriver *kart)
{
    if (kart == 0) {
        return 0;
    }
    if (Kart_HasCoinJumpSlot(kart)) {
        if (g_finalLapCoinJumpEnabled) {
            return 1;
        }
        return 0;
    }
    return 0;
}

extern "C" void ItemHit_Dispatch(ItemObject *self, signed char kind, Vec *pos, KartDriver *kart)
{
    ItemWorkCommon *w;
    ItemObject copy;
    Vec out;
    Vec kp;
    Vec jp;
    Vec d;
    Vec kp2;
    Vec d2;
    KartDriver *target;
    int hit;
    unsigned char alias;
    int flag;
    float r;
    float m;
    float s;
    float scale;
    DrawEffect *e;

    if (self == 0) {
        return;
    }
    w = &self->common;
    target = 0;
    if (kart != 0) {
        target = kart;
    } else if (w->contactSlot != -1) {
        target = ItemHit_GetContactKart(self);
    }
    if (target == 0) {
        return;
    }
    if (w->aliased == 0) {
        hit = target->hitReaction->ApplyIncomingItem(self, -1);
    } else {
        alias = ItemAlias_SourceToDest(ItemAlias_HitRemapLookup(self->kind));
        if (self->kind == 0x63) {
            alias = 0x14;
        }
        memcpy(&copy, self, sizeof(copy));
        copy.kind = alias;
        if (w->aliasKind != 0 && w->aliasKind != 0xFF) {
            copy.kind = w->aliasKind;
            copy.common.aliased = 1;
        }
        hit = target->hitReaction->ApplyIncomingItem(&copy, -1);
    }
    if (hit) {
        flag = 1;
        if (self->kind == 0x52 || self->kind == 0x53) {
            flag = 0;
        }
        HitMessageOverlay_Show(w->driver, target, flag);
        KartSlot_RecordItemHit(target, self->kind, self->sprite.cls);
    }
    if (pos == 0) {
        Mtx44_GetTranslation_RowMajor(&kp, KartDriver_GetKartRootMtx(target));
        if (g_itemDescriptorTable[self->sprite.cls].hasJoint) {
            if (!JointByName_GetWorldPosition(&jp, &self->sprite, g_itemDescriptorTable[self->sprite.cls].joint)) {
                Vec3_Copy(&jp, &self->position);
            }
        } else {
            Vec3_Copy(&jp, &self->position);
        }
        r = self->scale * g_itemDescriptorTable[self->sprite.cls].radius;
        if (r < 0.0f) {
            r = 1.0f;
        }
        Vec3_Subtract_DestFirst(&d, &kp, &jp);
        m = Vec3_Magnitude_Wrapper(&d);
        if (m < r) {
            Vec3_Scale((1.0f / m) * r, &d, &d);
            Vec3_Add_DestFirst(&out, &jp, &d);
        } else {
            Vec3_Scale((1.0f / m) * r, &d, &d);
            Vec3_Add_DestFirst(&out, &jp, &d);
        }
    } else {
        Vec3_Copy(&out, pos);
    }
    if (target != 0) {
        Mtx44_GetTranslation_RowMajor(&kp2, KartDriver_GetKartRootMtx(target));
        kp2.y += 5.0f;
        Vec3_Subtract_DestFirst(&d2, &out, &kp2);
        m = Vec3_HorizontalMagnitude(&d2);
        switch ((unsigned int)target->chara) {
        case 0:
            s = 1.0f;
            break;
        case 1:
            s = 1.0f;
            break;
        case 2:
            s = 1.1f;
            break;
        case 3:
            s = 1.0f;
            break;
        case 4:
            s = 1.2f;
            break;
        case 5:
            s = 1.0f;
            break;
        case 6:
            s = 1.2f;
            break;
        case 7:
            s = 1.0f;
            break;
        case 8:
            s = 1.0f;
            break;
        case 9:
            s = 1.0f;
            break;
        case 10:
            s = 1.0f;
            break;
        case 11:
            s = 1.0f;
            break;
        case 12:
            s = 1.0f;
            break;
        default:
            s = 1.0f;
            break;
        }
        scale = 10.0f * s;
        Vec3_ScaleXZ(&d2, &d2, (1.0f / m) * scale);
        Vec3_Add_DestFirst(&out, &kp2, &d2);
        Mtx44_GetTranslation_RowMajor(&kp2, KartDriver_GetJointByIdx(target, 0xD));
        Vec3_Subtract_DestFirst(&d2, &lbl_805DF3D0.eye, &kp2);
        m = Vec3_Magnitude_Wrapper(&d2);
        Vec3_Scale(scale * (1.0f / m), &d2, &d2);
        Vec3_Add_DestFirst(&out, &kp2, &d2);
    }
    if (Kart_IsFinalLapCoinJump(target)) {
        return;
    }
    if (kind != 0) {
        return;
    }
    e = 0;
    switch (g_itemClassTable[self->kind].effect) {
    case 2:
        e = DrawEffect_SpawnByType(2);
        break;
    case 3:
        e = DrawEffect_SpawnByType(3);
        break;
    case 4:
        e = DrawEffect_SpawnByType(4);
        break;
    }
    if (e != 0) {
        Vec3_Copy(&e->pos, &out);
        e->driver = target;
    }
}

#pragma cplusplus reset

/* ---- KartItem_QueryEffectStateFromIse.c ---- */
typedef struct ItemStateEntity {
    unsigned char pad[0x10];
    unsigned long long flags;
} ItemStateEntity;

typedef struct KartItemIseView {
    unsigned char pad[0x304];
    ItemStateEntity *ise;
} KartItemIseView;

static inline unsigned char Ise_HasFlag(ItemStateEntity *ise, unsigned long long mask)
{
    if ((ise->flags & mask) == 0) {
        return 0;
    } else {
        return 1;
    }
}

int KartItem_QueryEffectStateFromIse(KartItemIseView *self)
{
    ItemStateEntity *ise = self->ise;
    unsigned char hit = Ise_HasFlag(ise, 0x0080000000000000ULL);

    if (hit) {
        return 2;
    }
    if (ise->flags & 0x0100000000000000ULL) {
        return 2;
    }
    if (ise->flags & 0x40ULL) {
        return 2;
    }
    if (ise->flags & 0x400ULL) {
        return 3;
    }
    if (ise->flags & 0x80ULL) {
        return 5;
    }
    return 1;
}

/* ---- KartItem_ApplyEffectToTarget.c ---- */
#include "game/types/c_region.h"
C_REGION_BEGIN
/* Apply a hit item's effect to its target kart: mode 2/3 raise the
 * target's effect-bus spin flag (2 also plays the positional hit SE),
 * mode 1 knocks the target down, notifies the owner's item handler and
 * logs the defeat for rank tracking. */
C_REGION_END
#pragma cplusplus on

#include "game/types/Vec3.h"
#include "game/types/Vec.h"

struct ItemHandler {
    virtual void Slot08();
    virtual void OnHit(void *target, int kind);
};

#include "game/ItemEffectBusPrivate.h"

/* The item hit code passes the position by value; the C parts above pass
 * the address of their own copy. Same call. */
static inline void SoundMgr_PlaySE_PositionalCopy(int id, Vec pos, int flags)
{
    SoundMgr_PlaySE_Positional(id, &pos, flags);
}

extern "C" {
void ItemEffectBus_OrMask(void *, unsigned long long mask);
void ItemHit_CommonKnockdown(void *owner, void *arg);
signed char ItemClass_GetFlagByte1(int kind);
void RankLog_OnOpponentDefeated(void *log, int team, int flag);
extern void *g_rankLog;
}

static inline void *RankLog_Get(void)
{
    void *log = g_rankLog;
    if (log == 0) {
        log = 0;
    }
    return log;
}

extern "C" void KartItem_ApplyEffectToTarget(unsigned char *item, unsigned char *target, int mode)
{
    ItemEffectBus *bus;

    if (item == 0 || target == 0) {
        return;
    }
    bus = *(ItemEffectBus **)(target + 0x304);
    switch (mode) {
    case 2:
        if (bus->mask & 0x40) {
            SoundMgr_PlaySE_PositionalCopy(0xD4, *(Vec *)(item + 0xA0), 0);
        }
    case 3:
        if (bus != 0) {
            ItemEffectBus_OrMask(bus, 0x8000000000000000ULL);
        }
        break;
    case 1: {
        int ownerTeam;
        unsigned char *owner;
        int team;
        void *log;

        if (*(signed char *)(item + 0x17C) && *(unsigned int *)(item + 0x178) == 0) {
            break;
        }
        owner = *(unsigned char **)(item + 0x184);
        if (owner == 0) {
            break;
        }
        team = *(int *)(owner + 0x1F4);
        if (team != *(int *)(target + 0x1F4)) {
            ItemHit_CommonKnockdown(owner, *(void **)(target + 0x248));
        }
        (*(ItemHandler **)(*(unsigned char **)(item + 0x184) + 0x308))->OnHit(target, *(int *)(item + 0x8));
        log = RankLog_Get();
        if (log != 0 && team >= 0 && team <= 3) {
            ownerTeam = *(int *)(*(unsigned char **)(item + 0x184) + 0x1F4);
            RankLog_OnOpponentDefeated(log, ownerTeam, ItemClass_GetFlagByte1(*(int *)(item + 0x8)));
        }
        break;
    }
    }
}
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on

/* ---- ItemCollision_Check.cpp ---- */
/* ItemCollision_Check (0x800DD1EC): resolve the item's hit-registry slot to
 * the kart it touched and classify the contact from the kart's status flags.
 * Returns 0 (no contact), 1 (hit), 2 (blocked/guarded), 3, or 5 (lost).
 * C++ for the virtual-call sequence (lwz r12; lwz r12, 0xC(r12)).
 * The team accessor mirrors the inline getter used by the hit path. */
#include "game/ItemModelTables.h"
#include "game/types/clHitReaction.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/ItemObject.h"
#include "game/ItemEffectBusPrivate.h"

extern "C" {
extern void *g_rankLog;

extern RaceContextSlot *GetRaceContextPtr(void);
extern RaceContextSlot *RaceContextSlot_GetIfAlive(RaceContextSlot *slots, int idx);
extern signed char ItemClass_GetFlagByte1(int idx);
extern void RankLog_OnOpponentDefeated(void *log, int team, int flag);
}

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline int ItemCollision_IsContactActive(ItemObject *self)
{
    ItemWorkCommon *w;
    int slot;
    float r;

    if (self == 0) {
        return 0;
    }
    w = &self->common;
    if (w->contactState == 0) {
        return 0;
    }
    slot = w->contactSlot;
    if (slot == -1) {
        return 0;
    }
    r = 0.05f * (self->scale * g_itemDescriptorTable[self->sprite.cls].radius);
    if (r < 1.0f) {
        r = 1.0f;
    }
    RaceContextSlot_GetIfAlive(GetRaceContextPtr(), slot)->scale = r;
    if (RaceContextSlot_GetIfAlive(GetRaceContextPtr(), w->contactSlot)->phase == 3) {
        if (w->contactState == 1) {
            return 1;
        }
        return 0;
    }
    return 0;
}

static inline KartDriver *ItemCollision_GetContactKart(ItemObject *self)
{
    ItemWorkCommon *w;
    int slot;

    if (self == 0) {
        return 0;
    }
    w = &self->common;
    if (w->contactState == 0) {
        return 0;
    }
    slot = w->contactSlot;
    if (slot == -1) {
        return 0;
    }
    return RaceContextSlot_GetIfAlive(GetRaceContextPtr(), slot)->targetKart;
}

static inline unsigned char ItemCollision_HasFlag(ItemEffectBus *st, unsigned long long mask)
{
    unsigned char r;

    if ((st->mask & mask) == 0) {
        r = 0;
    } else {
        r = 1;
    }
    return r;
}

static inline int ItemCollision_Classify(KartDriver *kart)
{
    ItemEffectBus *st = kart->itemBus;

    if (ItemCollision_HasFlag(st, 0x0080000000000000ULL)) {
        return 2;
    }
    if (st->mask & 0x0100000000000000ULL) {
        return 2;
    }
    if (st->mask & 0x40) {
        return 2;
    }
    if (st->mask & 0x400) {
        return 3;
    }
    if (st->mask & 0x80) {
        return 5;
    }
    return 1;
}

static inline void *RankLog_GetReloaded(void)
{
    if (g_rankLog == 0) {
        return 0;
    }
    return g_rankLog;
}

static inline int ItemCollision_GetTeam(KartDriver *kart)
{
    return kart->slot;
}

static inline void ItemCollision_LogDefeat(ItemObject *self, int team)
{
    ItemWorkCommon *w = &self->common;
    void *log = RankLog_GetReloaded();

    if (log != 0 && team >= 0 && team <= 3) {
        int t = w->driver->slot;
        RankLog_OnOpponentDefeated(log, t, ItemClass_GetFlagByte1(self->kind));
    }
}

static inline int ItemCollision_IsRacer(KartDriver *kart)
{
    if (kart == 0) {
        return 0;
    }
    switch (kart->slot) {
    case 0:
        return 1;
    case 1:
        return 1;
    case 2:
        return 1;
    case 3:
        return 1;
    }
    return 0;
}

extern "C" int ItemCollision_Check(ItemObject *self)
{
    ItemWorkCommon *w;
    KartDriver *kart;
    int result;
    ItemEffectBus *st;
    int team;

    if (self == 0) {
        return 0;
    }
    w = &self->common;
    Timer_Tick(&w->hitCooldown);
    if (!ItemCollision_IsContactActive(self)) {
        return 0;
    }
    kart = ItemCollision_GetContactKart(self);
    if (kart == 0) {
        return 5;
    }
    result = ItemCollision_Classify(kart);
    st = kart->itemBus;
    if (self != 0 && kart != 0) {
        switch (result) {
        case 2:
            if (st->mask & 0x40) {
                SoundMgr_PlaySE_PositionalCopy(0xD4, self->position, 0);
            }
        case 3:
            if (st != 0) {
                ItemEffectBus_OrMask(st, 0x8000000000000000ULL);
            }
            break;
        case 1:
            if (w->active == 0 || w->hitCooldown != 0) {
                if (w->driver != 0) {
                    team = ItemCollision_GetTeam(w->driver);
                    if (team != kart->slot) {
                        ItemHit_CommonKnockdown(w->driver, kart->raceSlot);
                    }
                    w->driver->hitReaction->PlayHitSE(kart, self->kind);
                    ItemCollision_LogDefeat(self, team);
                }
            }
            break;
        }
    }
    if (kart->goalReached != 0) {
        if (ItemCollision_IsRacer(kart)) {
            return 2;
        }
    }
    return result;
}

