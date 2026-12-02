/*
 * 0x801E93AC..0x801EC404: the enemy (CPU kart) think boxes. One TU: the
 * three race kinds derive from clEnemyThinkBoxInterface and the unit emits
 * their tables and RTTI. -inline deferred, so the parts are in reverse
 * address order. The parts are the old units (tools/merge_tus.py, names
 * suffixed _pN and mapped back in tools/extab_user_renames.json); the
 * members still read the object through their part's view type.
 */
#pragma cplusplus on
class clEnemyThinkBoxInterface {
public:
    clEnemyThinkBoxInterface();
    virtual void Update() = 0;
    virtual void UpdateKart(int kart) = 0;
    virtual void CalcTargetSpeed(int kart) = 0;
    int field04, field08, field0C, characterCount;
};
/* Versus, client cabinet. */
class clEnemyThinkBoxVScli : public clEnemyThinkBoxInterface {
public:
    clEnemyThinkBoxVScli();
    virtual void Update();
    virtual void UpdateKart(int kart);
    virtual void CalcTargetSpeed(int kart);
};
/* Versus, host cabinet. */
class clEnemyThinkBoxVSsvr : public clEnemyThinkBoxInterface {
public:
    clEnemyThinkBoxVSsvr();
    virtual void Update();
    virtual void UpdateKart(int kart);
    virtual void CalcTargetSpeed(int kart);
};
/* Grand prix and single races. */
class clEnemyThinkBoxGrandPrix : public clEnemyThinkBoxInterface {
public:
    clEnemyThinkBoxGrandPrix();
    virtual void Update();
    virtual void UpdateKart(int kart);
    virtual void CalcTargetSpeed(int kart);
    int pathInterval;
    unsigned char flag18, flag19;
    int field1C;
    float field20;
    int field24;
    float field28;
    int selectedKart;
};
#pragma cplusplus reset
/* 19 TUs merged by tools/merge_tus.py, .text 0x801e93ac..0x801ec404.
 * Each section is the preprocessed original TU with its names suffixed _pN
 * (tools/extab_user_renames.json maps the symbols back). */
/* ==== game/fn_801EC3DC.c (0x801ec3dc) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
typedef int s32_p18;
s32_p18 fn_801DE7C4_p18();
extern s32_p18 lbl_806D1920_p18;
#include "game/ThinkBoxSinit.h"
__declspec(section ".ctors") static void (*const s_fn_801EC3DC_ctor_p18)(void) = fn_801EC3DC;
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ThinkBoxCreate.cpp (0x801ebf48) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus on
typedef unsigned long size_t_p17;
typedef struct AIPairRecord_p17 {
int kartId_p17;
void *driver_p17;
void *field08_p17;
int waypoint_p17;
int nearestKart_p17;
void *nearestDriver_p17;
float distanceSquared_p17;
int catchupTimer_p17;
float catchupDistanceSq_p17;
int avoidState_p17;
int avoidTimer_p17;
int playerDistance_p17;
int inSpeedRange_p17;
float speedBonus_p17;
} AIPairRecord_p17;
void *operator new(size_t_p17);
void operator delete(void *) throw();
extern "C"{
extern int g_gameMode_p17;
extern unsigned char g_isCommHost_p17;
extern void *g_pathSystem_p17;
extern const float lbl_806DA3F4_p17;
extern AIPairRecord_p17 lbl_806793D8_p17[8];
int GetKartSlotCharId_p17(int);
int Path_GetTotalCount_p17(void *);
void fn_801DC778_p17();
void MemoryManager_TimedFree_p17(void *);
}
inline clEnemyThinkBoxInterface::clEnemyThinkBoxInterface() {
field04 = 0;
field08 = 0;
field0C = 0;
characterCount = 0;
for (int i_p17 = 0; i_p17 < 8; ++i_p17)
if (GetKartSlotCharId_p17(i_p17) == 6) ++characterCount;
}
inline clEnemyThinkBoxGrandPrix::clEnemyThinkBoxGrandPrix() {
pathInterval = Path_GetTotalCount_p17(g_pathSystem_p17) / 10;
flag18 = 0;
flag19 = 0;
field1C = 0;
field20 = lbl_806DA3F4_p17;
field24 = 0;
field28 = lbl_806DA3F4_p17;
selectedKart = -1;
for (int i_p17 = 0; i_p17 < 8; ++i_p17) {
struct DriverView_p17 { char opaque_p17[0x1F4]; int type_p17; };
DriverView_p17 *driver_p17 = (DriverView_p17 *)lbl_806793D8_p17[i_p17].driver_p17;
if (driver_p17 && driver_p17->type_p17 >= 0 && driver_p17->type_p17 <= 3) {
selectedKart = i_p17;
break;
}
}
}
inline clEnemyThinkBoxVSsvr::clEnemyThinkBoxVSsvr() { fn_801DC778_p17(); }
inline clEnemyThinkBoxVScli::clEnemyThinkBoxVScli() { fn_801DC778_p17(); }
struct ThinkBoxStorage_p17 { void *storage_p17; };
extern "C"clEnemyThinkBoxInterface *ThinkBox_Create() {
if (g_gameMode_p17 == 0) return new clEnemyThinkBoxGrandPrix;
if (g_isCommHost_p17) {
if (g_gameMode_p17 == 2) return new clEnemyThinkBoxVSsvr;
return new clEnemyThinkBoxGrandPrix;
}
return new clEnemyThinkBoxVScli;
}
#include "game/ThinkBoxStorageDtor.h"
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_SystemInit.cpp (0x801ebc8c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
typedef unsigned long size_t;
void *operator new(size_t);
void operator delete(void *) throw();
struct AIPosition {
float x, y, z;
AIPosition() {}
~AIPosition() {}
};
struct AIResponder {
void *vptr;
char state[8];
AIResponder(AIPosition *);
~AIResponder();
};
struct AIWarpResponder {
void *vptr;
AIWarpResponder();
~AIWarpResponder();
};
struct AIDriver {
char opaque[0x308];
AIWarpResponder *warp;
char tail[0x384-0x30c];
AIDriver(int, void *, float *, int, int, int);
~AIDriver();
};
struct AITornado {
char opaque[0x154];
AITornado(int, AIDriver *, void *, int, float, float, float);
~AITornado();
};
struct AIAudio {
char opaque[0x38];
AIAudio(void *, unsigned char, unsigned char, int, float *);
~AIAudio();
};
struct AIExtra {
char opaque[0x58];
AIExtra(int, int);
~AIExtra();
};
struct AIRun {
virtual ~AIRun();
};
struct AIRun2 : AIRun {
char opaque[0x194];
AIRun2(AIDriver *, AITornado *, int, int, int);
};
struct AIRun1 : AIRun {
char opaque[0x194];
AIRun1(AIDriver *, AITornado *, int, int, int);
};
struct AIItem {
virtual ~AIItem();
char opaque[0x28];
AIItem(AIDriver *, AITornado *, int, int);
};
struct AISteering {
char opaque[0x118];
AISteering(AIDriver *, AITornado *);
~AISteering();
};
struct AIAux {
char opaque[0x8c];
AIAux(AIDriver *, AITornado *);
~AIAux();
};
template<class T> struct AIOwn {
T *p;
AIOwn() {}
~AIOwn() throw() { delete p; }
void reset(T *q) throw() {
if (p != q) { delete p; p = q; }
}
};
struct AIKart : AIResponder, AIWarpResponder {
AIOwn<AIDriver> driver;
AIOwn<AITornado> tornado;
AIOwn<AIAudio> audio;
AIOwn<AIExtra> extra;
AIOwn<AIRun> run;
AIOwn<AIItem> item;
AIOwn<AISteering> steering;
AIOwn<AIAux> aux;
AIPosition position;
AIPosition previous;
float matrix[12];
void *path;
int pathId, kartId, characterId, arg7;
float f8c, f90;
unsigned char flag94;
int f98, f9c, fa0;
float fa4;
int fa8, fac, fb0, fb4, fb8, fbc, fc0, fc4, fc8, fcc;
int fd0, fd4, fd8, fdc, fe0, fe4, fe8, fec, ff0;
AIKart(void *, int, int, int);
};
typedef struct AIPairRecord_p16 {
int kartId;
void *driver;
void *field08;
int waypoint;
int nearestKart;
void *nearestDriver;
float distanceSquared;
int catchupTimer;
float catchupDistanceSq;
int avoidState;
int avoidTimer;
int playerDistance;
int inSpeedRange;
float speedBonus;
} AIPairRecord_p16;
struct ThinkBoxBase_p16;
extern "C"{
void MemoryManager_TimedFree(void *);
extern int g_gameMode, g_roundIndex, g_cupId, g_pseudoRandomCounter;
extern void *g_pathSystem, *lbl_806D1928;
extern AIKart *Read_U32_p16[8];
extern AIPairRecord_p16 lbl_806793D8_p16[8];
extern const float lbl_806DA3F4;
void *GetEnemyParam();
void fn_801DE1B0_p16();
void PathFollower_EnsureGlobalAlloc();
void fn_801DC664();
void fn_801DB95C();
void fn_801DE810();
void ProcessSystemTick(int);
int RaceSlot_GetDriverId(int);
int GetKartSlotCharId(int);
int fn_801E6E18(AIKart *);
void *KartController_GetRenderObj_p16(AIKart *);
void *GetKartTuningEntry(void *, int, int, int);
void fn_801E6C68(AIKart *, int);
void fn_801E6E20(AIKart *);
void *CarObjects_FindByEventType(int, int *);
ThinkBoxBase_p16 *ThinkBox_Create_p16();
}
struct AISystemBox {
ThinkBoxBase_p16 *p;
AISystemBox() : p(0) {}
~AISystemBox() { MemoryManager_TimedFree(p); }
void reset(ThinkBoxBase_p16 *q) {
if (p != q) { MemoryManager_TimedFree(p); p = q; }
}
};
struct AISystemInitOwner {
AISystemBox box;
AISystemInitOwner(void *, void *, int);
};
static inline void ResetRecord(AIPairRecord_p16 *p) {
p->kartId = -1;
p->driver = 0;
p->field08 = 0;
p->waypoint = 0;
p->catchupTimer = 0;
p->catchupDistanceSq = lbl_806DA3F4;
p->nearestKart = -1;
p->nearestDriver = 0;
p->distanceSquared = lbl_806DA3F4;
p->avoidState = 0;
p->avoidTimer = -1;
}
struct SlotTuning { char pad[0x50]; int mode; };
static inline SlotTuning *GetSlotTuning(int i) {
int cup;
int round = g_roundIndex;
cup = g_cupId;
return (SlotTuning *)GetKartTuningEntry(GetEnemyParam(), cup, round, i);
}
static inline void InitializeSlot(int i, int flag) {
ProcessSystemTick(0);
Read_U32_p16[i] = 0;
int driver = RaceSlot_GetDriverId(i);
if (driver == 6) {
int character = GetKartSlotCharId(i);
if (g_pathSystem && !Read_U32_p16[i]) {
AIKart *ctrl = new AIKart((void *)character, i, flag, i);
Read_U32_p16[i] = ctrl;
lbl_806793D8_p16[i].kartId = fn_801E6E18(ctrl);
lbl_806793D8_p16[i].driver = KartController_GetRenderObj_p16(ctrl);
if (g_gameMode == 0) {
SlotTuning *tuning = GetSlotTuning(i);
if (tuning->mode == 1) fn_801E6C68(ctrl, 0);
else fn_801E6C68(ctrl, 1);
} else fn_801E6C68(ctrl, 0);
fn_801E6E20(ctrl);
}
} else if (driver >= 0 && driver <= 3) {
lbl_806793D8_p16[i].driver = CarObjects_FindByEventType(driver, &lbl_806793D8_p16[i].kartId);
}
lbl_806793D8_p16[i].avoidState = 0;
lbl_806793D8_p16[i].avoidTimer = -1;
}
AISystemInitOwner::AISystemInitOwner(void *path, void *coll, int flag) {
g_pseudoRandomCounter = 0;
g_pathSystem = path;
for (int i = 0; i < 8; ++i) ResetRecord(&lbl_806793D8_p16[i]);
if (g_gameMode != 1) {
lbl_806D1928 = coll;
GetEnemyParam();
fn_801DE1B0_p16();
PathFollower_EnsureGlobalAlloc();
fn_801DC664();
fn_801DB95C();
fn_801DE810();
for (int i = 0; i < 8; ++i) InitializeSlot(i, flag);
box.reset(ThinkBox_Create_p16());
} else {
lbl_806D1928 = 0;
if (box.p) { MemoryManager_TimedFree(box.p); box.p = 0; }
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_SystemDtor.cpp (0x801ebaf4) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
typedef struct AIPairRecord {
    int kartId;
    void *driver;
    void *field08;
    int waypoint;
    int nearestKart;
    void *nearestDriver;
    float distanceSquared;
    int catchupTimer;
    float catchupDistanceSq;
    int avoidState;
    int avoidTimer;
    int playerDistance;
    int inSpeedRange;
    float speedBonus;
} AIPairRecord;
class AIOwnedController {
public:
    virtual void v8();
    virtual ~AIOwnedController();
};
struct AISystemOwner { void *storage; };
extern "C" {
extern AIOwnedController *Read_U32[8];
extern AIPairRecord lbl_806793D8[8];
extern const float lbl_806DA3F4;
extern void *lbl_806D1928;
extern void *g_pathSystem;
void fn_801DE7DC();
void fn_801DB928();
void fn_801DC630();
void fn_801DC5C0();
void fn_801DE15C();
void fn_801DE6E8();
void fn_801DB8BC();
void MemoryManager_TimedFree(void *);
}

#pragma opt_propagation off
/* fakematch (permuter): propagation off, the 0 held in a local and both
 * loops stepped by byte offset. natural: indexed loops over Read_U32 and
 * lbl_806793D8 with propagation on; that swaps the registers of the 0 and
 * -1 constants in the unrolled record reset. */
static inline void ResetRecord(AIPairRecord *p)
{
    void *empty = 0;
    p->kartId = -1;
    p->driver = empty;
    p->field08 = 0;
    p->waypoint = 0;
    p->catchupTimer = 0;
    p->catchupDistanceSq = lbl_806DA3F4;
    p->nearestKart = -1;
    p->nearestDriver = 0;
    p->distanceSquared = lbl_806DA3F4;
    p->avoidState = 0;
    p->avoidTimer = -1;
}

extern "C" AISystemOwner *AI_SystemDtor(AISystemOwner *self, short deleting)
{
    if (self) {
        int offset = 7 * sizeof(Read_U32[0]);
        for (int i = 7; i >= 0; --i, offset -= (int)sizeof(Read_U32[0])) {
            AIOwnedController **slot = (AIOwnedController **)((char *)&Read_U32 + offset);
            if (*slot) {
                delete *slot;
                *slot = 0;
            }
        }
        for (unsigned int offset = 0; offset < sizeof(lbl_806793D8); offset += sizeof(AIPairRecord)) {
            ResetRecord((AIPairRecord *)((char *)&lbl_806793D8 + offset));
        }
        fn_801DE7DC();
        fn_801DB928();
        fn_801DC630();
        fn_801DC5C0();
        fn_801DE15C();
        fn_801DE6E8();
        fn_801DB8BC();
        lbl_806D1928 = 0;
        g_pathSystem = 0;
        if (self) MemoryManager_TimedFree(self->storage);
        if (deleting > 0) MemoryManager_TimedFree(self);
    }
    return self;
}
#pragma opt_propagation reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/RankingMgr_UpdatePositions.cpp (0x801eb99c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C"{
typedef struct AISpeedOwner_p14 {
void *vtable;
void *car;
void *partnerCar;
int frame;
} AISpeedOwner_p14;
typedef struct AISpeedRender_p14 {
char pad[0x1F8];
int state;
char pad1FC[0x40];
int rank;
int lap;
} AISpeedRender_p14;
extern void *Read_U32_p14[8];
extern AIPairRecord lbl_806793D8[8];
extern int lbl_806D1920;
extern int g_cupId, g_roundIndex, g_totalLaps;
extern const float lbl_806DA3E0, lbl_806DA3E4;
extern void *GetEnemyParam(void);
extern float GetBaseSpeedMax(void *, int, int);
extern float GetBaseSpeedMin(void *, int, int);
extern float *fn_801DE7B8(void);
extern void KartController_SetTargetSpeed(void *, float, float);
extern AISpeedRender_p14 *KartController_GetRenderObj_p14(void *);
extern AISpeedRender_p14 *CarObject_GetRenderObj_p14(void *);
extern int AI_GetLapDifference(void *);
extern float AI_CalcDistanceSpeedBonus(int, int, int);
extern float AI_CalcLapSpeedBonus(int, int, int, int);
static inline void SetSpeed_p14(void *ctrl, float max, float min) {
KartController_SetTargetSpeed(ctrl, lbl_806DA3E0 * (lbl_806DA3E4 * max), lbl_806DA3E0 * (lbl_806DA3E4 * min));
}
static inline void SetInitialSpeed_p14(int kart) {
void *ctrl = Read_U32_p14[kart];
int cup = g_cupId;
int round = g_roundIndex;
float max = GetBaseSpeedMax(GetEnemyParam(), cup, round);
float min = GetBaseSpeedMin(GetEnemyParam(), cup, round);
float scale = fn_801DE7B8()[kart];
SetSpeed_p14(ctrl, max * scale, min * scale);
}
static inline float LapBonus_p14(void *ctrl, int kart) {
int rank = KartController_GetRenderObj_p14(ctrl)->rank;
int lap = KartController_GetRenderObj_p14(ctrl)->lap;
int difference = AI_GetLapDifference(ctrl);
return AI_CalcLapSpeedBonus(kart, g_totalLaps - lap, difference, rank);
}
}
class RankingThinkBox {
public:
virtual void Update();
virtual void UpdateKart(int);
void *lastCar;
void *firstCar;
};
struct RankingManager { RankingThinkBox *box; };
extern "C"{
extern int g_gameMode;
extern void *Read_U32_p14[8];
extern void *lbl_806D1928;
unsigned char IsRaceStarted();
void *GetPlayerCarBySlot(int);
void fn_801DC774();
int fn_801E6DDC(void *);
void fn_80208FA0(void *, int, int);
}
extern "C"{
static inline void *FindLast() {
void *last = 0;
int worst = 0;
for (int i = 0; i < 4; ++i) {
void *car = GetPlayerCarBySlot(i);
if (car) {
int rank = CarObject_GetRenderObj_p14(car)->rank;
if (worst < rank || last == 0) { worst = rank; last = car; }
}
}
return last;
}
static inline void *FindFirst() {
void *first = 0;
int best = 8;
for (int i = 0; i < 4; ++i) {
void *car = GetPlayerCarBySlot(i);
if (car) {
int rank = CarObject_GetRenderObj_p14(car)->rank;
if (rank < best || first == 0) { best = rank; first = car; }
}
}
return first;
}
static inline void Notify(void *ctrl) {
void *coll = lbl_806D1928;
if (coll) fn_80208FA0(coll, fn_801E6DDC(ctrl), 0);
}
static inline void UpdateKart(RankingManager *self, int i) {
void *ctrl = Read_U32_p14[i];
if (ctrl) {
self->box->UpdateKart(i);
Notify(ctrl);
}
}
static inline void UpdateAll(RankingManager *self) {
for (int i = 0; i < 8; ++i) UpdateKart(self, i);
}
static inline RankingThinkBox *GetThinkBox(RankingManager *self) {
return self->box;
}
void RankingMgr_UpdatePositions(RankingManager *self) {
if (g_gameMode == 1) return;
if (IsRaceStarted()) {
RankingThinkBox *box = GetThinkBox(self);
box->lastCar = FindLast();
box->firstCar = FindFirst();
self->box->Update();
fn_801DC774();
}
UpdateAll(self);
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/fn_801EB91C.c (0x801eb91c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
extern void *PathFollower_EnsureGlobalAlloc_p13(void);
extern void fn_801DC510_p13(void *pf_p13, int arg_p13);
extern void fn_801E6E4C_p13(void *kart_p13, int arg_p13);
extern void *Read_U32_p13[8];
extern int g_gameMode_p13;
void fn_801EB91C(void *self_p13, int arg_p13) {
int i_p13;
if (g_gameMode_p13 != 1) {
for (i_p13 = 0; i_p13 < 8; i_p13++) {
if (Read_U32_p13[i_p13] != 0) {
fn_801E6E4C_p13(Read_U32_p13[i_p13], arg_p13);
}
}
fn_801DC510_p13(PathFollower_EnsureGlobalAlloc_p13(), 0);
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/fn_801EB708.c (0x801eb708) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus off
typedef struct SyncSlot {
char pad00[0x1B];
unsigned char seed;
} SyncSlot;
extern int g_gameMode;
extern int g_pseudoRandomCounter;
extern SyncSlot *SyncSlot_GetRecv(void);
float PseudoRandom_Next(void)
{
float tbl[16] = {0.625f, 0.25f, 1.0f, 0.0625f, 0.125f, 0.75f, 0.4375f, 0.9375f,
0.375f, 0.6875f, 0.1875f, 0.875f, 0.5625f, 0.8125f, 0.3125f, 0.5f};
if (g_gameMode == 2) {
return SyncSlot_GetRecv()->seed / 255.0f;
}
return tbl[g_pseudoRandomCounter++ % 16];
}
int fn_801EB708(void)
{
int tbl[16] = {13, 7, 8, 9, 10, 12, 2, 1, 3, 14, 11, 4, 6, 0, 15, 5};
if (g_gameMode == 2) {
return SyncSlot_GetRecv()->seed % 16;
}
return tbl[g_pseudoRandomCounter++ % 16];
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_UpdatePerFrameState.cpp (0x801eadc8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C"{
typedef struct AISpeedOwner_p11 {
void *vtable;
void *car;
void *partnerCar;
int frame;
} AISpeedOwner_p11;
typedef struct AISpeedRender_p11 {
char pad[0x1F8];
int state;
char pad1FC[0x40];
int rank;
int lap;
} AISpeedRender_p11;
extern void *Read_U32_p11[8];
extern AIPairRecord lbl_806793D8[8];
extern int lbl_806D1920;
extern int g_cupId, g_roundIndex, g_totalLaps;
extern const float lbl_806DA3E0, lbl_806DA3E4;
extern void *GetEnemyParam(void);
extern float GetBaseSpeedMax(void *, int, int);
extern float GetBaseSpeedMin(void *, int, int);
extern float *fn_801DE7B8(void);
extern void KartController_SetTargetSpeed(void *, float, float);
extern AISpeedRender_p11 *KartController_GetRenderObj_p11(void *);
extern AISpeedRender_p11 *CarObject_GetRenderObj_p11(void *);
extern int AI_GetLapDifference(void *);
extern float AI_CalcDistanceSpeedBonus(int, int, int);
extern float AI_CalcLapSpeedBonus(int, int, int, int);
static inline void SetSpeed_p11(void *ctrl, float max, float min) {
KartController_SetTargetSpeed(ctrl, lbl_806DA3E0 * (lbl_806DA3E4 * max), lbl_806DA3E0 * (lbl_806DA3E4 * min));
}
static inline void SetInitialSpeed_p11(int kart) {
void *ctrl = Read_U32_p11[kart];
int cup = g_cupId;
int round = g_roundIndex;
float max = GetBaseSpeedMax(GetEnemyParam(), cup, round);
float min = GetBaseSpeedMin(GetEnemyParam(), cup, round);
float scale = fn_801DE7B8()[kart];
SetSpeed_p11(ctrl, max * scale, min * scale);
}
static inline float LapBonus_p11(void *ctrl, int kart) {
int rank = KartController_GetRenderObj_p11(ctrl)->rank;
int lap = KartController_GetRenderObj_p11(ctrl)->lap;
int difference = AI_GetLapDifference(ctrl);
return AI_CalcLapSpeedBonus(kart, g_totalLaps - lap, difference, rank);
}
}
typedef struct Vec {
float x;
float y;
float z;
} Vec;
typedef float Mtx[3][4];
extern "C"{
void PSMTXIdentity(Mtx m);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void PSMTXRotRad(Mtx m, char axis, float rad);
void PSVECAdd(const Vec *a, const Vec *b, Vec *ab);
void PSVECScale(const Vec *src, Vec *dst, float scale);
float PSVECSquareDistance_p11(const Vec *a, const Vec *b);
void Vec3_Subtract(const Vec *a, const Vec *b, Vec *out);
float Vec3_Magnitude(const Vec *v);
float Vec3_Dot(const Vec *a, const Vec *b);
}
struct CollisionObject {
unsigned char hit;
CollisionObject *other;
float depth;
Vec normal;
Vec contact;
CollisionObject *next;
int type;
int playerDistance;
float radius;
Vec half;
Vec rot;
Vec pos;
~CollisionObject();
};
struct AIFrameOwner : AISpeedOwner_p11 {
char opaque10[8];
unsigned char flag18, flag19;
char opaque1A[0x12];
int selectedKart;
};
struct AIFramePosition : Vec {
AIFramePosition(float a, float b, float c) { x=a; y=b; z=c; }
~AIFramePosition() {}
};
static inline float &PlayerDistance(AIPairRecord *p) { return *(float *)&p->playerDistance; }
static inline unsigned char &InSpeedRange(AIPairRecord *p) { return *(unsigned char *)&p->inSpeedRange; }
extern "C"{
extern void *g_pathSystem;
extern const float lbl_806DA3E8, lbl_806DA3EC, lbl_806DA3F0, lbl_806DA3F4;
extern const float lbl_806DA40C, lbl_806DA414;
float *KartDriver_GetKartRootMtx(void *);
int Waypoint_FindNearest(void *, int, float, float, float, float);
int Path_GetTotalCount(void *);
void *GetKartTuningGPSpeedParams_p11(void *, int, int, int);
void *fn_801DE1B0();
float fn_801DE074();
float fn_801DDF8C();
int fn_801DCCE4();
float fn_801DCCBC( );
int fn_801DCC94(int);
float fn_801DCC6C(int);
}
struct FramePairRecord {
int kartId;
AISpeedRender_p11 *driver;
int rankDifference;
int waypoint;
int nearestKart;
AISpeedRender_p11 *nearestDriver;
float distanceSquared;
int catchupTimer;
float catchupDistanceSq;
int avoidState, avoidTimer;
float playerDistance;
unsigned char inSpeedRange;
unsigned char opaque31[3];
float speedBonus;
};
static inline FramePairRecord *FramePairs() {
return reinterpret_cast<FramePairRecord *>(lbl_806793D8);
}
static inline void FrameVecSubtract(Vec *v, const Vec *p) {
v->x -= p->x; v->y -= p->y; v->z -= p->z;
}
static inline float FrameVecSquare(const Vec *v) {
float x=v->x*v->x, y=v->y*v->y, z=v->z*v->z;
return (x+y)+z;
}
static inline void FrameUpdatePairs(int &i, AISpeedRender_p11 *player, float px, float py, float pz) {
AISpeedRender_p11 *driver;
FramePairRecord *p;
for (i=0;i<8;++i) {
p=&FramePairs()[i];
if (p && p->driver) {
driver = (AISpeedRender_p11 *)p->driver;
float *mtx = KartDriver_GetKartRootMtx(driver);
float z, y, x;
x=mtx[3]; y=mtx[7]; z=mtx[11];
p->rankDifference = driver->rank - player->rank;
p->waypoint = Waypoint_FindNearest(g_pathSystem, 0, x,y,z,lbl_806DA3E8);
p->nearestKart = -1;
p->nearestDriver = 0;
p->distanceSquared = lbl_806DA3EC;
p->distanceSquared *= p->distanceSquared;
p->distanceSquared *= lbl_806DA3F0;
Vec pos; pos.x=x;pos.y=y;pos.z=z;
for (int j=0;j<8;++j) {
FramePairRecord *other = &FramePairs()[j];
if (p != other && other->driver) {
float *m = KartDriver_GetKartRootMtx(other->driver);
Vec v;
float y=m[7],z=m[11],x=m[3];
v.x=x;v.y=y;v.z=z;
float d = PSVECSquareDistance_p11(&v,&pos);
if (d < p->distanceSquared) {
p->distanceSquared=d;
p->nearestKart=j;
p->nearestDriver=other->driver;
}
}
}
float dz=z-pz;
float dx=x-px;
p->playerDistance=dx*dx+dz*dz;
}
}
}
static inline void FrameFindRank(int &index, int rank, AISpeedRender_p11 *&driver, FramePairRecord *&record) {
for (; index < 8; ++index) {
record = &FramePairs()[index];
if (record && record->driver && record->driver->rank == rank) {
driver = record->driver;
break;
}
}
}
static inline void FrameRaceProgress(AISpeedRender_p11 *player, int waypoint, AISpeedRender_p11 *rival,
FramePairRecord *record, int &playerProgress, int &rivalProgress) {
int count = Path_GetTotalCount(g_pathSystem);
int playerLap = player->lap;
int total = g_totalLaps;
int rivalLap = rival->lap;
playerProgress = waypoint;
int playerRemaining = total - playerLap;
rivalProgress = record->waypoint;
int rivalRemaining = total - rivalLap;
playerRemaining *= count;
rivalRemaining *= count;
playerProgress += playerRemaining;
rivalProgress += rivalRemaining;
}
#define self_p11 ((AIFrameOwner *)this)
void clEnemyThinkBoxGrandPrix::Update() {
float distance;
int maxFrames = lbl_806D1920;
++self_p11->frame;
if (maxFrames < self_p11->frame) self_p11->frame=maxFrames;
AISpeedRender_p11 *player = CarObject_GetRenderObj_p11(self_p11->car);
float *mtx = KartDriver_GetKartRootMtx(player);
float px=mtx[3],py=mtx[7],pz=mtx[11];
int pairIndex;
FrameUpdatePairs(pairIndex, player, px, py, pz);
int waypoint;
if (self_p11->selectedKart < 0) waypoint=Waypoint_FindNearest(g_pathSystem,0,px,py,pz,lbl_806DA3E8);
else waypoint=lbl_806793D8[self_p11->selectedKart].waypoint;
{
int nearest=-1;
AIFramePosition pos(mtx[3],mtx[7],mtx[11]);
distance=lbl_806DA414;
for (int i=0;i<8;++i) {
FramePairRecord *p=&FramePairs()[i];
if (p && p->driver && p->driver != player && p->catchupTimer >= 0) {
float *m=KartDriver_GetKartRootMtx(p->driver);
float y=m[7],x=m[3],z=m[11];
AIFramePosition v(x,y,z);
FrameVecSubtract(&v,&pos);
float d=FrameVecSquare(&v);
if (d <= distance) { nearest=i;distance=d; }
}
}
if (nearest >= 0) {
FramePairRecord *p=&FramePairs()[nearest];
int cup, round;
round=g_roundIndex; cup=g_cupId;
struct Tuning { char pad[0x18];float duration; };
Tuning *t=(Tuning *)GetKartTuningGPSpeedParams_p11(GetEnemyParam(),cup,round,nearest);
if (p->catchupTimer == 0) p->catchupTimer=(int)(lbl_806DA40C*t->duration);
p->catchupDistanceSq=distance;
} else {
for (int i=0;i<8;++i) {
FramePairRecord *p=&FramePairs()[i];
if (p->catchupTimer > 0) p->catchupTimer=0;
p->catchupDistanceSq=lbl_806DA3F4;
}
}
}
int behindIndex;
self_p11->flag18 = behindIndex = 0;
if (player->rank == 0) {
AISpeedRender_p11 *behind = 0;
FramePairRecord *behindRecord;
FrameFindRank(behindIndex, 1, behind, behindRecord);
if (behind) {
int playerProgress, rivalProgress;
FrameRaceProgress(player, waypoint, behind, behindRecord, playerProgress, rivalProgress);
fn_801DE1B0();
if (fn_801DE074() <= lbl_806DA3E0 * (float)playerProgress -
lbl_806DA3E0 * (float)rivalProgress) {
self_p11->flag18 = 1;
}
}
}
int aheadIndex;
self_p11->flag19 = aheadIndex = 0;
if (player->rank == 5) {
AISpeedRender_p11 *ahead = 0;
FramePairRecord *aheadRecord;
FrameFindRank(aheadIndex, 4, ahead, aheadRecord);
if (ahead) {
int playerProgress, rivalProgress;
FrameRaceProgress(player, waypoint, ahead, aheadRecord, playerProgress, rivalProgress);
fn_801DE1B0();
if (fn_801DDF8C() <= lbl_806DA3E0 * (float)rivalProgress -
lbl_806DA3E0 * (float)playerProgress) {
self_p11->flag19 = 1;
}
}
}
int mode=fn_801DCCE4();
if (mode >= 0) {
int count=0;
float radius=fn_801DCCBC( );
float radius2=radius*radius;
int state[8];
for (int i=0;i<8;++i) {
FramePairRecord *p=&FramePairs()[i];
state[i]=0;
if (p && p->driver) {
unsigned char old=p->inSpeedRange;
float bonus=p->speedBonus;
p->speedBonus=lbl_806DA3F4;
p->inSpeedRange=0;
if (p->playerDistance < radius2) {
++count;
if (!old) state[i]=2; else state[i]=1;
if (lbl_806DA3F4 != bonus) state[i]=2;
p->inSpeedRange=1;
}
}
}
if (count > fn_801DCC94(mode)) {
float bonus=fn_801DCC6C(mode);
for (int i=0;i<8;++i) {
FramePairRecord *p=&FramePairs()[i];
if (p && state[i]==2) p->speedBonus=bonus;
}
}
} else {
for (int i=0;i<8;++i) {
FramePairRecord *p=&FramePairs()[i];
if (p) p->speedBonus=lbl_806DA3F4;
}
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_PerKartUpdate.cpp (0x801eaca0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
typedef struct PathSlot_p10 {
float v[3];
float speed;
float accel;
int ids[3];
} PathSlot_p10;
class KartAI_p10 {
public:
virtual void v8();
virtual void vC();
virtual void Think(int kart);
};
extern "C"{
extern void *Read_U32_p10[8];
extern int g_cupId;
extern int g_roundIndex;
extern PathSlot_p10 lbl_806792D8_p10[8];
extern const float lbl_806DA3E0;
extern const float lbl_806DA3E4;
void *GetEnemyParam(void);
float GetKartTuningSpeedFactor(void *param, int cup, int round, int kart);
unsigned char IsRaceStarted(void);
void KartController_SetTargetSpeed(void *kart, float a, float b);
void KartController_TimedUpdate(void *kart);
int fn_801DC6FC(int kart);
int fn_801DC72C(int kart);
void fn_801E6B0C(void *kart, float v);
void fn_801E6B38(void *kart, float v);
void fn_801E6B64(void *kart, int v);
void fn_801E6C10(void *kart, int v);
}
static inline float TuningFactor_p10(int kart) {
int cup;
int round;
round = g_roundIndex;
cup = g_cupId;
return GetKartTuningSpeedFactor(GetEnemyParam(), cup, round, kart);
}
static inline float StartSpeed_p10(int kart) {
return lbl_806DA3E0 * (lbl_806DA3E4 * TuningFactor_p10(kart));
}
extern "C"{
unsigned char fn_801E6DD4(void *);
void fn_801E6C54(void *, int);
extern int g_gameMode;
int *AI_GetItemList(void *, int, int, int, int);
int ReplayRandCursor_Advance(void *, int, int);
}
static inline int *ItemList_p10(int kart) {
int mode;
int *items;
int round;
int cup;
cup = g_cupId;
round = g_roundIndex;
mode = g_gameMode;
items = AI_GetItemList(GetEnemyParam(), mode, cup, round, kart);
return items;
}
#define self_p10 ((KartAI_p10 *)this)
void clEnemyThinkBoxGrandPrix::UpdateKart(int kart) {
void *ctrl = Read_U32_p10[kart];
if (ctrl == 0) return;
if (!IsRaceStarted()) {
float speed = StartSpeed_p10(kart);
KartController_SetTargetSpeed(ctrl, speed, speed);
} else {
self_p10->Think(kart);
}
KartController_TimedUpdate(ctrl);
if (fn_801E6DD4(ctrl)) {
fn_801E6C54(ctrl, 0);
int *items = ItemList_p10(kart);
int *p = items;
int count = 0;
while (*p > -1) { ++p; ++count; }
fn_801E6C10(ctrl, items[ReplayRandCursor_Advance(items, count, 0)]);
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_CalcGPTargetSpeed.c (0x801ea6f0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" {
typedef struct AISpeedOwner_p9 {
void *vtable;
void *car;
void *partnerCar;
int frame;
} AISpeedOwner_p9;
typedef struct AISpeedRender_p9 {
char pad[0x1F8];
int state;
char pad1FC[0x40];
int rank;
int lap;
} AISpeedRender_p9;
extern void *Read_U32_p9[8];
extern AIPairRecord lbl_806793D8[8];
extern int lbl_806D1920;
extern int g_cupId, g_roundIndex, g_totalLaps;
extern const float lbl_806DA3E0, lbl_806DA3E4;
extern void *GetEnemyParam(void);
extern float GetBaseSpeedMax(void *, int, int);
extern float GetBaseSpeedMin(void *, int, int);
extern float *fn_801DE7B8(void);
extern void KartController_SetTargetSpeed(void *, float, float);
extern AISpeedRender_p9 *KartController_GetRenderObj_p9(void *);
extern AISpeedRender_p9 *CarObject_GetRenderObj_p9(void *);
extern int AI_GetLapDifference(void *);
extern float AI_CalcDistanceSpeedBonus(int, int, int);
extern float AI_CalcLapSpeedBonus(int, int, int, int);
static inline void SetSpeed_p9(void *ctrl, float max, float min) {
KartController_SetTargetSpeed(ctrl, lbl_806DA3E0 * (lbl_806DA3E4 * max), lbl_806DA3E0 * (lbl_806DA3E4 * min));
}
static inline void SetInitialSpeed_p9(int kart) {
void *ctrl = Read_U32_p9[kart];
int cup = g_cupId;
int round = g_roundIndex;
float max = GetBaseSpeedMax(GetEnemyParam(), cup, round);
float min = GetBaseSpeedMin(GetEnemyParam(), cup, round);
float scale = fn_801DE7B8()[kart];
SetSpeed_p9(ctrl, max * scale, min * scale);
}
static inline float LapBonus_p9(void *ctrl, int kart) {
int rank = KartController_GetRenderObj_p9(ctrl)->rank;
int lap = KartController_GetRenderObj_p9(ctrl)->lap;
int difference = AI_GetLapDifference(ctrl);
return AI_CalcLapSpeedBonus(kart, g_totalLaps - lap, difference, rank);
}
typedef struct GPOwner { AISpeedOwner_p9 common; int field10, followDistance; } GPOwner;
typedef struct GPStatus { char pad[0x10]; unsigned long long flagsA, flagsB; } GPStatus;
typedef struct GPDriver {
char pad[0x1F4]; int state; char pad1F8[0x44]; int rank;
char pad240[0xC4]; GPStatus *status;
} GPDriver;
typedef struct GPSpeedParams { float normalDistance, normalA, normalB, retreatDistance, retreatA, retreatB, cooldown; } GPSpeedParams;
extern GPSpeedParams *GetKartTuningGPSpeedParams(void *, int, int, int);
extern int abs(int);
extern float AI_CalcItemSpeedBonus_p9(void *, int, float, float);
extern void AI_UpdateItemUseLogic_p9(void *, int);
static inline void GPSetSpeed(void *ctrl, float max, float min) {
KartController_SetTargetSpeed(ctrl, 10.0f * (1000.0f * max), 10.0f * (1000.0f * min));
}
static inline void GPInitialSpeed(int kart) {
void *ctrl = Read_U32_p9[kart];
int cup = g_cupId;
int round = g_roundIndex;
float max = GetBaseSpeedMax(GetEnemyParam(), cup, round);
float min = GetBaseSpeedMin(GetEnemyParam(), cup, round);
float scale = fn_801DE7B8()[kart];
max *= scale;
min *= scale;
GPSetSpeed(ctrl, max, min);
}
static inline float GPLapBonus(void *ctrl, int kart) {
int lap;
int rank = KartController_GetRenderObj_p9(ctrl)->rank;
lap = KartController_GetRenderObj_p9(ctrl)->lap;
{
int difference = AI_GetLapDifference(ctrl);
return AI_CalcLapSpeedBonus(kart, g_totalLaps - lap, difference, rank);
}
}
static inline float GPDistanceBonus(GPOwner *self_p9, void *ctrl, int kart) {
int rank = KartController_GetRenderObj_p9(ctrl)->rank;
return AI_CalcDistanceSpeedBonus(kart, CarObject_GetRenderObj_p9(self_p9->common.car)->rank, rank);
}
static inline int HasFlags(GPStatus *status, unsigned long long mask) {
unsigned long long flags = status->flagsA;
flags |= status->flagsB;
return (flags & mask) != 0;
}
static inline float GPCatchup(AIPairRecord *record, int kart) {
if (record->catchupTimer > 0) {
GPSpeedParams *params = GetKartTuningGPSpeedParams(GetEnemyParam(), g_cupId, g_roundIndex, kart);
if ((int)record->field08 < 0) {
float distance;
--record->catchupTimer;
if (record->catchupTimer <= 0) record->catchupTimer = -(int)(60.0f * (0.25f * params->cooldown));
distance = 10.0f * (1000.0f * params->retreatDistance);
if (distance * distance < record->catchupDistanceSq) return 0.0f;
return params->retreatA + params->retreatB;
} else {
float distance = 10.0f * (1000.0f * params->normalDistance);
if (distance * distance < record->catchupDistanceSq) return 0.0f;
return params->normalA + params->normalB;
}
} else {
if (record->catchupTimer < 0) ++record->catchupTimer;
record->catchupDistanceSq = 0.0f;
return 0.0f;
}
}
static inline float GPScaleFollowDelta(int delta, float factor) {
float value = delta;
return factor * value;
}
static inline float FollowBonus(GPOwner *self_p9, AIPairRecord *record, AIPairRecord *other, int mode) {
int delta;
float bonus;
if (record->avoidState) return 0.0f;
if (mode == 2) { record->avoidState = 2; record->avoidTimer = 120; }
else { record->avoidState = 1; record->avoidTimer = 240; }
delta = abs(record->waypoint - other->waypoint) - self_p9->followDistance;
bonus = GPScaleFollowDelta(delta, mode == 2 ? 2.4f : 4.2000003f);
if (mode == 2) { if (0.0f < bonus) bonus = -bonus; }
else { if (bonus < 0.0f) bonus = -bonus; }
return bonus;
}
}
#define self_p9 ((GPOwner *)this)
void clEnemyThinkBoxGrandPrix::CalcTargetSpeed(int kart) {
AIPairRecord *record = &lbl_806793D8[kart];
if (self_p9->common.frame < lbl_806D1920) {
GPInitialSpeed(kart);
record->avoidState = 2;
record->avoidTimer = 1;
} else {
void *ctrl = Read_U32_p9[kart];
void *param = GetEnemyParam();
int cup;
int round;
float max = GetBaseSpeedMax(param, cup = g_cupId, round = g_roundIndex);
float min = GetBaseSpeedMin(param, cup, round);
float bonus = GPCatchup(record, kart);
int rank;
GPDriver *driver;
int candidateRank;
int targetRank;
int i;
int distance;
AIPairRecord *base;
max += bonus; min += bonus;
rank = ((GPDriver *)record->driver)->rank;
if (rank > 0) {
AIPairRecord *other = 0;
distance = 1;
i = 0;
base = lbl_806793D8;
while (i < 8) {
other = &base[i];
driver = (GPDriver *)other->driver;
if (driver && (candidateRank = driver->rank, targetRank = rank - distance, targetRank == candidateRank)) {
if (driver->state < 0 || driver->state > 3) break;
if (candidateRank == 0) {
bonus = FollowBonus(self_p9, record, other, 1);
max += bonus; min += bonus;
break;
} else {
i = 0; other = 0; ++distance;
}
} else other = 0;
++i;
}
if (record->avoidState == 0) {
if (!other) record->avoidTimer = -1;
else if (!HasFlags(((GPDriver *)other->driver)->status, ~(unsigned long long)0)) {
int separation = abs(record->waypoint - other->waypoint);
if (separation < self_p9->followDistance) {
bonus = FollowBonus(self_p9, record, other, 2);
max += bonus; min += bonus;
}
if (self_p9->followDistance < separation) {
bonus = FollowBonus(self_p9, record, other, 1);
max += bonus; min += bonus;
}
} else record->avoidTimer = -1;
}
if (record->avoidTimer > 0) {
--record->avoidTimer;
if (record->avoidTimer <= 0) { record->avoidState = 0; record->avoidTimer = -1; }
}
}
bonus = GPLapBonus(ctrl, kart);
min += bonus; max += bonus;
bonus = AI_CalcItemSpeedBonus_p9(self_p9, kart, max, min);
max += bonus; min += bonus;
bonus = GPDistanceBonus(self_p9, ctrl, kart);
max += bonus; min += bonus;
bonus = record->speedBonus;
max += bonus; min += bonus;
AI_UpdateItemUseLogic_p9(self_p9, kart);
GPSetSpeed(ctrl, max, min);
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_CalcItemSpeedBonus.c (0x801ea500) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus off
typedef unsigned long long ItemEffectMask;
typedef struct ItemEffectBus {
void *driver;
unsigned char bonkPending;
unsigned char pad05[3];
unsigned int eventFlags;
unsigned int pad0C;
ItemEffectMask mask;
ItemEffectMask snapshot;
unsigned char positionPending;
unsigned char pad21[3];
float timer24;
float timer28;
int actionMode;
float position[3];
float bonkPosition[3];
float timer48;
int pad4C;
int tornadoCooldown;
} ItemEffectBus;
struct Accessory;
struct DriverTail;
struct EffectState;
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
struct Normal3D;
struct TireFX;
typedef struct KartDriver KartDriver;
struct KartDriver {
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
unsigned char pad_180[0x68];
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
unsigned char pad_250[0x4C];
struct Accessory *driver_29C;
unsigned char pad_2A0[0x11];
unsigned char noItems;
unsigned char pad_2B2[0xE];
long currentItemId;
unsigned char pad_2C4[0x8];
int coins;
unsigned char forceDraw;
unsigned char pad_2D1[0xB];
void *seSlots[10];
struct ItemEffectBus *itemBus;
unsigned char pad_308[0x4];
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
unsigned char pad_348[0x14];
struct KartHelper *helper35C;
struct KartHelper *helper360;
unsigned char pad_364[0x4];
unsigned char a368;
unsigned char pad_369[0xB];
int a374;
struct KartHelper *helper378;
unsigned char pad_37C[0x4];
struct KartHelper *helper380;
};
typedef struct KartObj KartObj;
struct KartObj {
unsigned char pad_000[0xF0];
int hitCooldown;
};
typedef struct AIItemState {
char pad0[0x4];
void *car;
char pad8[0x10];
unsigned char useBoost;
unsigned char useBrake;
char pad1A[2];
int boostTimer;
float boostPenalty;
int hitTimer;
float hitPenalty;
} AIItemState;
extern KartObj *Read_U32_p8[];
extern void *fn_801DE1B0(void);
extern KartDriver *CarObject_GetRenderObj_p8(void *car);
extern float fn_801DE0E8(void *param);
extern float fn_801DE000(void *param);
extern int fn_801DDE7C(void *param);
extern float fn_801DDF04(void *param);
extern int fn_801DDD6C(void *param);
extern float fn_801DDDF4(void *param);
extern int AI_GetHitCooldown(int kart);
static inline int KartStatus_HasFlag(ItemEffectBus *s, unsigned long long mask) {
unsigned long long f = s->mask;
f |= s->snapshot;
return (f & mask) != 0;
}
float AI_CalcItemSpeedBonus(AIItemState *self, int kart) {
ItemEffectBus *status;
KartObj *kartObj;
void *param;
float bonus;
kartObj = Read_U32_p8[kart];
param = fn_801DE1B0();
status = CarObject_GetRenderObj_p8(self->car)->itemBus;
bonus = 0.0f;
if (self->useBoost) {
bonus += fn_801DE0E8(param);
}
if (self->useBrake) {
bonus -= fn_801DE000(param);
}
if (status->bonkPending && self->boostTimer <= 0) {
self->boostTimer = fn_801DDE7C(param);
self->boostPenalty = fn_801DDF04(param);
}
if (self->boostTimer > 0) {
bonus -= self->boostPenalty;
self->boostTimer--;
if (self->boostTimer <= 0) {
self->boostTimer = 0;
self->boostPenalty = 0.0f;
}
}
if (KartStatus_HasFlag(status, 0x10000) && self->hitTimer <= 0) {
self->hitTimer = fn_801DDD6C(param);
self->hitPenalty = fn_801DDDF4(param);
}
if (KartStatus_HasFlag(status, 0x10000)) {
int cooldown = AI_GetHitCooldown(kart);
if (cooldown > 0 && kartObj->hitCooldown < cooldown) {
kartObj->hitCooldown = cooldown;
}
}
if (self->hitTimer > 0) {
bonus -= self->hitPenalty;
self->hitTimer--;
if (self->hitTimer <= 0) {
self->hitTimer = 0;
self->hitPenalty = 0.0f;
}
}
return bonus;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_UpdateItemUseLogic.cpp (0x801ea2fc) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
typedef struct Vec3_p7 {
float x;
float y;
float z;
} Vec3_p7;
typedef struct KartMovement_p7 {
unsigned char _pad00[0x40];
Vec3_p7 posXYZ;
Vec3_p7 prevPos;
unsigned char _pad58[0x88 - 0x58];
Vec3_p7 orientMatTrans;
unsigned char _pad94[0x324 - 0x94];
} KartMovement_p7;
struct AIItemController {
char pad[0xEC];
int itemTimer;
int hitTimer;
};
struct AIItemOwner {
void *vtable;
void *car;
};
struct AIItemRender {
char pad[0x23C];
int rank;
int lap;
};
extern "C"{
extern AIItemController *Read_U32_p7[8];
extern int g_totalLaps;
AIItemRender *KartController_GetRenderObj_p7(void *);
AIItemRender *CarObject_GetRenderObj_p7(void *);
int AI_GetLapDifference(void *);
unsigned char AI_CheckItemSuppression(int, int, int);
unsigned char AI_HasItem(void *);
void *KartDriver_GetJObjRootIfReady(void *);
void Object_GetJObjPositionVec_p7(void *, Vec3_p7 *);
float AI_GetYaw(void *);
int AI_GetItemType(void *);
unsigned char AI_CheckTargetInRange_p7(int, Vec3_p7, Vec3_p7, float);
unsigned char AI_RollItemUseProbability(int);
int GetCourseSectionType(int);
void AI_UseItem(void *, void *);
}
static inline void Decrement_p7(int timer, int &result) {
result = timer;
if (timer > 0) result = timer - 1;
}
extern "C"void AI_UpdateItemUseLogic(AIItemOwner *self, int kart) {
AIItemController *ctrl = Read_U32_p7[kart];
int rank;
int laps;
int difference;
laps = g_totalLaps - KartController_GetRenderObj_p7(ctrl)->lap;
difference = AI_GetLapDifference(ctrl);
rank = KartController_GetRenderObj_p7(ctrl)->rank;
if (!AI_CheckItemSuppression(kart, laps, difference)) return;
int hitTimer;
Decrement_p7(ctrl->hitTimer, hitTimer);
ctrl->hitTimer = hitTimer;
if (!AI_HasItem(ctrl)) return;
int timer;
Decrement_p7(ctrl->itemTimer, timer);
ctrl->itemTimer = timer;
if (hitTimer > 0) return;
int use = 0;
AIItemRender *target = KartController_GetRenderObj_p7(ctrl);
if (timer <= 0) {
use = 1;
} else {
Vec3_p7 from;
Vec3_p7 to;
Object_GetJObjPositionVec_p7(KartDriver_GetJObjRootIfReady(KartController_GetRenderObj_p7(ctrl)), &from);
float yaw = AI_GetYaw(ctrl);
Object_GetJObjPositionVec_p7(KartDriver_GetJObjRootIfReady(CarObject_GetRenderObj_p7(self->car)), &to);
if (AI_CheckTargetInRange_p7(AI_GetItemType(ctrl), from, to, yaw)) {
if (AI_RollItemUseProbability(rank)) {
use = 1;
target = CarObject_GetRenderObj_p7(self->car);
} else {
ctrl->hitTimer = 120;
return;
}
}
}
if (use) {
switch (GetCourseSectionType(AI_GetItemType(ctrl))) {
case 1:
case 2:
case 3:
case 4:
AI_UseItem(ctrl, KartController_GetRenderObj_p7(ctrl));
return;
case 5:
case 6:
case 7:
break;
case 9:
break;
default:
break;
}
AI_UseItem(ctrl, target);
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/fn_801E9E74.c (0x801e9e74) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" {
typedef struct AISpeedOwner_p6 {
void *vtable;
void *car;
void *partnerCar;
int frame;
} AISpeedOwner_p6;
typedef struct AISpeedRender_p6 {
char pad[0x1F8];
int state;
char pad1FC[0x40];
int rank;
int lap;
} AISpeedRender_p6;
extern void *Read_U32_p6[8];
extern AIPairRecord lbl_806793D8[8];
extern int lbl_806D1920;
extern int g_cupId, g_roundIndex, g_totalLaps;
extern const float lbl_806DA3E0, lbl_806DA3E4;
extern void *GetEnemyParam(void);
extern float GetBaseSpeedMax(void *, int, int);
extern float GetBaseSpeedMin(void *, int, int);
extern float *fn_801DE7B8(void);
extern void KartController_SetTargetSpeed(void *, float, float);
extern AISpeedRender_p6 *KartController_GetRenderObj_p6(void *);
extern AISpeedRender_p6 *CarObject_GetRenderObj_p6(void *);
extern int AI_GetLapDifference(void *);
extern float AI_CalcDistanceSpeedBonus(int, int, int);
extern float AI_CalcLapSpeedBonus(int, int, int, int);
static inline void SetSpeed_p6(void *ctrl, float max, float min) {
KartController_SetTargetSpeed(ctrl, lbl_806DA3E0 * (lbl_806DA3E4 * max), lbl_806DA3E0 * (lbl_806DA3E4 * min));
}
static inline void SetInitialSpeed_p6(int kart) {
void *ctrl = Read_U32_p6[kart];
int cup = g_cupId;
int round = g_roundIndex;
float max = GetBaseSpeedMax(GetEnemyParam(), cup, round);
float min = GetBaseSpeedMin(GetEnemyParam(), cup, round);
float scale = fn_801DE7B8()[kart];
SetSpeed_p6(ctrl, max * scale, min * scale);
}
static inline float LapBonus_p6(void *ctrl, int kart) {
int rank = KartController_GetRenderObj_p6(ctrl)->rank;
int lap = KartController_GetRenderObj_p6(ctrl)->lap;
int difference = AI_GetLapDifference(ctrl);
return AI_CalcLapSpeedBonus(kart, g_totalLaps - lap, difference, rank);
}
typedef struct Vec3_p6 {
float x;
float y;
float z;
} Vec3_p6;
typedef struct KartMovement_p6 {
unsigned char _pad00[0x40];
Vec3_p6 posXYZ;
Vec3_p6 prevPos;
unsigned char _pad58[0x88 - 0x58];
Vec3_p6 orientMatTrans;
unsigned char _pad94[0x324 - 0x94];
} KartMovement_p6;
extern void *GetPlayerCarObject(void);
extern float *KartDriver_GetKartRootMtx(void *);
extern const Vec3_p6 lbl_803BD8A8;
/* With the zero vector defined here, Update matches only with this. */
extern const float lbl_806DA3E8, lbl_806DA3EC, lbl_806DA3F0, lbl_806DA3F4;
extern void *g_pathSystem;
extern int Waypoint_FindNearest(void *, int, float, float, float, float);
extern float PSVECSquareDistance_p6(const Vec3_p6 *, const Vec3_p6 *);
extern int fn_801DCCE4(void);
extern float fn_801DCCBC( );
extern int fn_801DCC94(int);
extern float fn_801DCC6C(int);
static inline void UpdateRecord(AIPairRecord *record, AIPairRecord *base, Vec3_p6 *player, float pz) {
if (record && record->driver) {
float *m = KartDriver_GetKartRootMtx(record->driver);
float z, y, x;
AIPairRecord *other;
int i;
Vec3_p6 from;
x = m[3]; y = m[7]; z = m[11];
record->waypoint = Waypoint_FindNearest(g_pathSystem, 0, x, y, z, lbl_806DA3E8);
record->nearestKart = -1;
record->nearestDriver = 0;
record->distanceSquared = lbl_806DA3EC;
record->distanceSquared *= record->distanceSquared;
record->distanceSquared *= lbl_806DA3F0;
from.x = x; from.y = y; from.z = z;
for (i = 0, other = base; i < 8; ++i, ++other) {
if (record != other && other->driver) {
float *n = KartDriver_GetKartRootMtx(other->driver);
Vec3_p6 to;
float distance;
float ny = n[7];
float nz = n[11];
float nx = n[3];
to.x = nx; to.y = ny; to.z = nz;
distance = PSVECSquareDistance_p6(&to, &from);
if (distance < record->distanceSquared) {
record->distanceSquared = distance;
record->nearestKart = i;
record->nearestDriver = other->driver;
}
}
}
{
float dz = z - pz;
float dx = x - player->x;
*(float *)&record->playerDistance = dx * dx + dz * dz;
}
}
}
static inline void ClassifyRecord(AIPairRecord *record, float range, int *count, int *result) {
*result = 0;
if (record && record->driver) {
unsigned char active = *(unsigned char *)&record->inSpeedRange;
float previous = record->speedBonus;
record->speedBonus = lbl_806DA3F4;
*(unsigned char *)&record->inSpeedRange = 0;
if (*(float *)&record->playerDistance < range) {
++*count;
if (!active) *result = 2;
else *result = 1;
if (lbl_806DA3F4 != previous) *result = 2;
*(unsigned char *)&record->inSpeedRange = 1;
}
}
}
static inline void ResetRecord_p6(AIPairRecord *record) {
if (record) {
record->speedBonus = lbl_806DA3F4;
*(unsigned char *)&record->inSpeedRange = 0;
}
}
static inline float GetRangeSq( ) { float range = fn_801DCCBC( ); range *= range; return range; }
}
void clEnemyThinkBoxVSsvr::Update() {
AISpeedOwner_p6 *self = (AISpeedOwner_p6 *)this;
AISpeedRender_p6 *player;
Vec3_p6 position;
AIPairRecord *base;
AIPairRecord *record;
int i;
float zero;
float pz;
base = (AIPairRecord *)lbl_806D1920;
++self->frame;
if ((int)base < self->frame) self->frame = (int)base;
if (GetPlayerCarObject()) player = CarObject_GetRenderObj_p6(GetPlayerCarObject());
else player = 0;
{ struct Words { int w[3]; }; *(Words *)&position = *(const Words *)&lbl_803BD8A8; }
if (player) {
position.x = KartDriver_GetKartRootMtx(player)[3];
position.z = KartDriver_GetKartRootMtx(player)[11];
position.y = lbl_806DA3F4;
}
base = lbl_806793D8;
pz = position.z;
zero = lbl_806DA3F4;
for (i = 0; i < 8; ++i) {
record = &base[i];
record->speedBonus = zero;
UpdateRecord(record, base, &position, pz);
}
{
int setting = fn_801DCCE4();
if (setting >= 0) {
int states[8];
int count = 0;
float range = GetRangeSq( );
for (i = 0; i < 8; ++i) {
record = &base[i];
ClassifyRecord(record, range, &count, &states[i]);
}
if (count > fn_801DCC94(setting)) {
float bonus = fn_801DCC6C(setting);
for (i = 0; i < 8; ++base, ++i) {
if (base && states[i] == 2) base->speedBonus = bonus;
}
}
} else {
for (i = 0, record = base; i < 8; ++i, ++record) ResetRecord_p6(record);
}
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/fn_801E9CBC.cpp (0x801e9cbc) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
typedef struct PathSlot_p5 {
float v[3];
float speed;
float accel;
int ids[3];
} PathSlot_p5;
class KartAI_p5 {
public:
virtual void v8();
virtual void vC();
virtual void Think(int kart);
};
extern "C"{
extern void *Read_U32_p5[8];
extern int g_cupId;
extern int g_roundIndex;
extern PathSlot_p5 lbl_806792D8_p5[8];
extern const float lbl_806DA3E0;
extern const float lbl_806DA3E4;
void *GetEnemyParam(void);
float GetKartTuningSpeedFactor(void *param, int cup, int round, int kart);
unsigned char IsRaceStarted(void);
void KartController_SetTargetSpeed(void *kart, float a, float b);
void KartController_TimedUpdate(void *kart);
int fn_801DC6FC(int kart);
int fn_801DC72C(int kart);
void fn_801E6B0C(void *kart, float v);
void fn_801E6B38(void *kart, float v);
void fn_801E6B64(void *kart, int v);
void fn_801E6C10(void *kart, int v);
}
static inline float TuningFactor_p5(int kart) {
int cup;
int round;
round = g_roundIndex;
cup = g_cupId;
return GetKartTuningSpeedFactor(GetEnemyParam(), cup, round, kart);
}
static inline float StartSpeed_p5(int kart) {
return lbl_806DA3E0 * (lbl_806DA3E4 * TuningFactor_p5(kart));
}
extern "C"{
unsigned char fn_801E6DD4(void *);
void fn_801E6C54(void *, int);
extern int g_gameMode;
int *AI_GetItemList(void *, int, int, int, int);
int ReplayRandCursor_Advance(void *, int, int);
}
static inline int *ItemList(int kart) {
int mode;
int *items;
int round;
int cup;
cup = g_cupId;
round = g_roundIndex;
mode = g_gameMode;
items = AI_GetItemList(GetEnemyParam(), mode, cup, round, kart);
return items;
}
extern "C"{
void fn_801DC6B4(int, int);
void fn_801DC740(int, int);
void fn_801DC714(int, int);
int fn_801E6D64(void *);
float fn_801E6CFC(void *);
float fn_801E6CC8(void *);
unsigned char fn_801E6594(void *);
void *KartController_GetRenderObj_p5(void *);
unsigned char KartMovement_CanReceiveItem(void *, int);
}
static inline int ItemAt(const int *items, unsigned int index) {
return items[index];
}
#define self_p5 ((KartAI_p5 *)this)
void clEnemyThinkBoxVSsvr::UpdateKart(int kart) {
void *ctrl = Read_U32_p5[kart];
if (!ctrl) return;
fn_801DC6B4(kart, -1);
if (!IsRaceStarted()) {
float speed = StartSpeed_p5(kart);
KartController_SetTargetSpeed(ctrl, speed, speed);
} else {
self_p5->Think(kart);
}
fn_801DC740(kart, fn_801E6D64(ctrl));
lbl_806792D8_p5[kart].speed = fn_801E6CFC(ctrl);
lbl_806792D8_p5[kart].accel = fn_801E6CC8(ctrl);
KartController_TimedUpdate(ctrl);
int item = -1;
if (fn_801E6DD4(ctrl)) {
fn_801E6C54(ctrl, 0);
if (fn_801E6594(ctrl)) {
if (KartMovement_CanReceiveItem(KartController_GetRenderObj_p5(ctrl), 1)) {
int *items = ItemList(0);
int *p = items;
int count = 0;
while (*p > -1) { ++p; ++count; }
item = ItemAt(items, ReplayRandCursor_Advance(items, count, 0));
fn_801E6C10(ctrl, item);
}
}
}
fn_801DC714(kart, item);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_CalcTargetSpeed_PairTracking.c (0x801e9a84) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" {
typedef struct AISpeedOwner_p4 {
void *vtable;
void *car;
void *partnerCar;
int frame;
} AISpeedOwner_p4;
typedef struct AISpeedRender_p4 {
char pad[0x1F8];
int state;
char pad1FC[0x40];
int rank;
int lap;
} AISpeedRender_p4;
extern void *Read_U32_p4[8];
extern AIPairRecord lbl_806793D8[8];
extern int lbl_806D1920;
/* s32 (long) in the original: the int conversion of the cup and round
 * reads keeps them in their own registers without opt_propagation off. */
extern long g_cupId_p4, g_roundIndex_p4, g_totalLaps_p4;
extern const float lbl_806DA3E0, lbl_806DA3E4;
extern void *GetEnemyParam(void);
extern float GetBaseSpeedMax(void *, int, int);
extern float GetBaseSpeedMin(void *, int, int);
extern float *fn_801DE7B8(void);
extern void KartController_SetTargetSpeed(void *, float, float);
extern AISpeedRender_p4 *KartController_GetRenderObj_p4(void *);
extern AISpeedRender_p4 *CarObject_GetRenderObj_p4(void *);
extern int AI_GetLapDifference(void *);
extern float AI_CalcDistanceSpeedBonus(int, int, int);
extern float AI_CalcLapSpeedBonus(int, int, int, int);
static inline void SetSpeed_p4(void *ctrl, float max, float min) {
KartController_SetTargetSpeed(ctrl, lbl_806DA3E0 * (lbl_806DA3E4 * max), lbl_806DA3E0 * (lbl_806DA3E4 * min));
}
static inline void SetInitialSpeed_p4(int kart) {
void *ctrl = Read_U32_p4[kart];
int cup = g_cupId_p4;
int round = g_roundIndex_p4;
float max = GetBaseSpeedMax(GetEnemyParam(), cup, round);
float min = GetBaseSpeedMin(GetEnemyParam(), cup, round);
float scale = fn_801DE7B8()[kart];
SetSpeed_p4(ctrl, max * scale, min * scale);
}
static inline float LapBonus_p4(void *ctrl, int kart) {
int rank = KartController_GetRenderObj_p4(ctrl)->rank;
int lap = KartController_GetRenderObj_p4(ctrl)->lap;
int difference = AI_GetLapDifference(ctrl);
return AI_CalcLapSpeedBonus(kart, g_totalLaps_p4 - lap, difference, rank);
}


static inline void PairSetSpeed(void *ctrl, float max, float min) {
KartController_SetTargetSpeed(ctrl, 10.0f * (1000.0f * max), 10.0f * (1000.0f * min));
}
extern void AI_DecideAndUseItem_PairTracking_p4(AISpeedOwner_p4 *, int);
static inline float PairLapBonus(void *ctrl, int kart, int rank, int lap) {
int difference = AI_GetLapDifference(ctrl);
return AI_CalcLapSpeedBonus(kart, g_totalLaps_p4 - lap, difference, rank);
}
static inline void Pair(AISpeedOwner_p4 *self_p4, int kart) {
AIPairRecord *record;
void *ctrl;
int i;
unsigned char usePrimary;
int round;
int off;
int cup;
void *param;
int drank;
void **p;
AISpeedRender_p4 *reference;
int lap;
int rank;
float min;
float max;
float bonus;
void *ictrl;
int icup;
int iround;
if (self_p4->frame < lbl_806D1920) {
float imax, imin, scale;
off = kart * 4;
ictrl = *(void **)((char *)Read_U32_p4 + off);
icup = g_cupId_p4;
iround = g_roundIndex_p4;
imax = GetBaseSpeedMax(GetEnemyParam(), icup, iround);
imin = GetBaseSpeedMin(GetEnemyParam(), icup, iround);
scale = *(float *)((char *)fn_801DE7B8() + off);
imax *= scale;
imin *= scale;
PairSetSpeed(ictrl, imax, imin);
} else {
ctrl = Read_U32_p4[kart];
record = &lbl_806793D8[kart];
param = GetEnemyParam();
cup = g_cupId_p4;
round = g_roundIndex_p4;
max = GetBaseSpeedMax(param, cup, round);
min = GetBaseSpeedMin(param, cup, round);
drank = KartController_GetRenderObj_p4(ctrl)->rank;
usePrimary = 1;
p = Read_U32_p4;
for (i = 0; i < 8; ++i, ++p) {
void *other = *p;
if (other && ctrl != other) {
if (KartController_GetRenderObj_p4(other)->state == 6) {
if (drank < KartController_GetRenderObj_p4(ctrl)->rank) usePrimary = 0;
}
}
}
if (usePrimary) reference = CarObject_GetRenderObj_p4(self_p4->car);
else reference = CarObject_GetRenderObj_p4(self_p4->partnerCar);
bonus = AI_CalcDistanceSpeedBonus(kart, reference->rank, drank);
max += bonus; min += bonus;
rank = KartController_GetRenderObj_p4(ctrl)->rank;
lap = KartController_GetRenderObj_p4(ctrl)->lap;
bonus = PairLapBonus(ctrl, kart, rank, lap);
max += bonus; min += bonus;
AI_DecideAndUseItem_PairTracking_p4(self_p4, kart);
bonus = record->speedBonus;
max += bonus; min += bonus;
PairSetSpeed(ctrl, max, min);
}
}
}
#define self_p4 ((AISpeedOwner_p4 *)this)
void clEnemyThinkBoxVSsvr::CalcTargetSpeed(int kart) {
Pair(self_p4, kart);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_DecideAndUseItem_PairTracking.cpp (0x801e9840) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C"{
typedef struct AISpeedOwner_p3 {
void *vtable;
void *car;
void *partnerCar;
int frame;
} AISpeedOwner_p3;
typedef struct AISpeedRender_p3 {
char pad[0x1F8];
int state;
char pad1FC[0x40];
int rank;
int lap;
} AISpeedRender_p3;
extern void *Read_U32_p3[8];
extern AIPairRecord lbl_806793D8[8];
extern int lbl_806D1920;
extern int g_cupId, g_roundIndex, g_totalLaps;
extern const float lbl_806DA3E0, lbl_806DA3E4;
extern void *GetEnemyParam(void);
extern float GetBaseSpeedMax(void *, int, int);
extern float GetBaseSpeedMin(void *, int, int);
extern float *fn_801DE7B8(void);
extern void KartController_SetTargetSpeed(void *, float, float);
extern AISpeedRender_p3 *KartController_GetRenderObj_p3(void *);
extern AISpeedRender_p3 *CarObject_GetRenderObj_p3(void *);
extern int AI_GetLapDifference(void *);
extern float AI_CalcDistanceSpeedBonus(int, int, int);
extern float AI_CalcLapSpeedBonus(int, int, int, int);
static inline void SetSpeed_p3(void *ctrl, float max, float min) {
KartController_SetTargetSpeed(ctrl, lbl_806DA3E0 * (lbl_806DA3E4 * max), lbl_806DA3E0 * (lbl_806DA3E4 * min));
}
static inline void SetInitialSpeed_p3(int kart) {
void *ctrl = Read_U32_p3[kart];
int cup = g_cupId;
int round = g_roundIndex;
float max = GetBaseSpeedMax(GetEnemyParam(), cup, round);
float min = GetBaseSpeedMin(GetEnemyParam(), cup, round);
float scale = fn_801DE7B8()[kart];
SetSpeed_p3(ctrl, max * scale, min * scale);
}
static inline float LapBonus_p3(void *ctrl, int kart) {
int rank = KartController_GetRenderObj_p3(ctrl)->rank;
int lap = KartController_GetRenderObj_p3(ctrl)->lap;
int difference = AI_GetLapDifference(ctrl);
return AI_CalcLapSpeedBonus(kart, g_totalLaps - lap, difference, rank);
}
typedef struct Vec3 {
float x;
float y;
float z;
} Vec3;
typedef struct KartMovement {
unsigned char _pad00[0x40];
Vec3 posXYZ;
Vec3 prevPos;
unsigned char _pad58[0x88 - 0x58];
Vec3 orientMatTrans;
unsigned char _pad94[0x324 - 0x94];
} KartMovement;
typedef struct PairItemController { char pad[0xEC]; int itemTimer, hitTimer; } PairItemController;
typedef struct PairItemRender { char pad[0x248]; int kartId; } PairItemRender;
extern unsigned char AI_HasItem(void *);
extern unsigned char AI_CheckItemSuppression(int, int, int);
extern void *KartDriver_GetJObjRootIfReady(void *);
extern void Object_GetJObjPositionVec(void *, Vec3 *);
extern float AI_GetYaw(void *);
extern int AI_GetItemType(void *);
extern unsigned char AI_CheckTargetInRange(int, Vec3, Vec3, float);
extern unsigned char AI_RollItemUseProbability(int);
extern void fn_801DC6B4(int, int);
extern void fn_801DC6E4(int, int);
extern int GetCourseSectionType(int);
extern void AI_UseItem(void *, void *);
static inline void Decrement(int timer, int &result) {
result = timer;
if (timer > 0) result = timer - 1;
}
void AI_DecideAndUseItem_PairTracking(AISpeedOwner_p3 *self, int kart) {
PairItemController *ctrl = (PairItemController *)Read_U32_p3[kart];
AIPairRecord *record = &lbl_806793D8[kart];
int decisionValue;
Decrement(ctrl->hitTimer, decisionValue);
ctrl->hitTimer = decisionValue;
if (AI_HasItem(ctrl)) {
int timer;
Decrement(ctrl->itemTimer, timer);
ctrl->itemTimer = timer;
if (decisionValue <= 0) {
int laps = g_totalLaps - KartController_GetRenderObj_p3(ctrl)->lap;
int use;
int difference = AI_GetLapDifference(ctrl);
void *target;
decisionValue = KartController_GetRenderObj_p3(ctrl)->rank;
use = 0;
target = KartController_GetRenderObj_p3(ctrl);
if (AI_CheckItemSuppression(kart, laps, difference)) {
if (timer <= 0) use = 1;
else if (record->nearestDriver) {
Vec3 from, to;
float yaw;
Object_GetJObjPositionVec(KartDriver_GetJObjRootIfReady(KartController_GetRenderObj_p3(ctrl)), &from);
yaw = AI_GetYaw(ctrl);
Object_GetJObjPositionVec(KartDriver_GetJObjRootIfReady(record->nearestDriver), &to);
if (AI_CheckTargetInRange(AI_GetItemType(ctrl), from, to, yaw)) {
if (AI_RollItemUseProbability(decisionValue)) { use = 1; target = record->nearestDriver; }
else { ctrl->hitTimer = 120; return; }
}
}
}
if (use) {
fn_801DC6B4(kart, 1);
switch (GetCourseSectionType(AI_GetItemType(ctrl))) {
case 1: case 2: case 3: case 4:
AI_UseItem(ctrl, KartController_GetRenderObj_p3(ctrl));
fn_801DC6E4(kart, ((PairItemRender *)KartController_GetRenderObj_p3(ctrl))->kartId);
return;
case 5: case 6: case 7: break;
case 9: break;
default: break;
}
AI_UseItem(ctrl, target);
fn_801DC6E4(kart, ((PairItemRender *)target)->kartId);
}
}
}
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/fn_801E96BC.c (0x801e96bc) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" {
typedef struct AISystemState {
void *vtable;
void *car;
int field08;
int frame;
} AISystemState;
typedef Vec3 AIVec;
extern AIPairRecord lbl_806793D8[8];
extern int lbl_806D1920;
extern void *g_pathSystem;
extern const float lbl_806DA3E8;
extern const float lbl_806DA3EC;
extern const float lbl_806DA3F0;
extern float *KartDriver_GetKartRootMtx(void *);
extern int Waypoint_FindNearest(void *, int, float, float, float, float);
extern float PSVECSquareDistance(const AIVec *, const AIVec *);
static inline void FindNearestKart(AIPairRecord *record, AIPairRecord *base, const AIVec *pos, AIVec *p) {
AIPairRecord *other;
int j;
float *m;
j = 0;
record->nearestKart = -1;
record->nearestDriver = (void *)j;
record->distanceSquared = lbl_806DA3EC;
record->distanceSquared *= record->distanceSquared;
record->distanceSquared *= lbl_806DA3F0;
other = base;
for (; j < 8; ++j, ++other) {
if (record != other && other->driver) {
float d;
float px, py, pz;
m = KartDriver_GetKartRootMtx(other->driver);
px = m[3]; py = m[7]; pz = m[11];
p->x = px; p->y = py; p->z = pz;
d = PSVECSquareDistance(p, pos);
if (d < record->distanceSquared) {
record->distanceSquared = d;
record->nearestKart = j;
record->nearestDriver = other->driver;
}
}
}
}
}
#define self_p2 ((AISystemState *)this)
void clEnemyThinkBoxVScli::Update() {
AIPairRecord *record;
AIPairRecord *base;
int i;
AIVec p;
AIVec pos;
base = (AIPairRecord *)lbl_806D1920;
self_p2->frame++;
if ((int)base < self_p2->frame) self_p2->frame = (int)base;
base = lbl_806793D8;
for (i = 0; i < 8; ++i) {
record = &base[i];
if (record && record->driver) {
float *m = KartDriver_GetKartRootMtx(record->driver);
float x = m[3];
float y = m[7];
float z = m[11];
record->waypoint = Waypoint_FindNearest(g_pathSystem, 0, x, y, z, lbl_806DA3E8);
pos.x = x; pos.y = y; pos.z = z;
FindNearestKart(record, base, &pos, &p);
}
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/fn_801E9594.cpp (0x801e9594) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus on
typedef struct PathSlot {
float v[3];
float speed;
float accel;
int ids[3];
} PathSlot;
class KartAI {
public:
virtual void v8();
virtual void vC();
virtual void Think(int kart);
};
extern "C"{
extern void *Read_U32_p1[8];
extern int g_cupId;
extern int g_roundIndex;
extern PathSlot lbl_806792D8[8];
extern const float lbl_806DA3E0;
extern const float lbl_806DA3E4;
void *GetEnemyParam(void);
float GetKartTuningSpeedFactor(void *param, int cup, int round, int kart);
unsigned char IsRaceStarted(void);
void KartController_SetTargetSpeed(void *kart, float a, float b);
void KartController_TimedUpdate(void *kart);
int fn_801DC6FC(int kart);
int fn_801DC72C(int kart);
void fn_801E6B0C(void *kart, float v);
void fn_801E6B38(void *kart, float v);
void fn_801E6B64(void *kart, int v);
void fn_801E6C10(void *kart, int v);
}
static inline float TuningFactor(int kart) {
int cup;
int round;
round = g_roundIndex;
cup = g_cupId;
return GetKartTuningSpeedFactor(GetEnemyParam(), cup, round, kart);
}
static inline float StartSpeed(int kart) {
return lbl_806DA3E0 * (lbl_806DA3E4 * TuningFactor(kart));
}
#define self_p1 ((KartAI *)this)
void clEnemyThinkBoxVScli::UpdateKart(int kart) {
void *ctrl = Read_U32_p1[kart];
int target;
if (ctrl == 0) {
return;
}
if (!IsRaceStarted()) {
float speed = StartSpeed(kart);
KartController_SetTargetSpeed(ctrl, speed, speed);
} else {
self_p1->Think(kart);
}
fn_801E6B64(ctrl, fn_801DC72C(kart));
fn_801E6B38(ctrl, lbl_806792D8[kart].speed);
fn_801E6B0C(ctrl, lbl_806792D8[kart].accel);
KartController_TimedUpdate(ctrl);
target = fn_801DC6FC(kart);
if (target != -1) {
fn_801E6C10(ctrl, target);
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_CalcVSTargetSpeed.c (0x801e93ac) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" {
typedef struct AISpeedOwner {
void *vtable;
void *car;
void *partnerCar;
int frame;
} AISpeedOwner;
typedef struct AISpeedRender {
char pad[0x1F8];
int state;
char pad1FC[0x40];
int rank;
int lap;
} AISpeedRender;
extern void *Read_U32_p0[8];
extern AIPairRecord lbl_806793D8[8];
extern int lbl_806D1920;
extern int g_cupId, g_roundIndex, g_totalLaps;
extern const float lbl_806DA3E0, lbl_806DA3E4;
extern void *GetEnemyParam(void);
extern float GetBaseSpeedMax(void *, int, int);
extern float GetBaseSpeedMin(void *, int, int);
extern float *fn_801DE7B8(void);
extern void KartController_SetTargetSpeed(void *, float, float);
extern AISpeedRender *KartController_GetRenderObj(void *);
extern AISpeedRender *CarObject_GetRenderObj(void *);
extern int AI_GetLapDifference(void *);
extern float AI_CalcDistanceSpeedBonus(int, int, int);
extern float AI_CalcLapSpeedBonus(int, int, int, int);
static inline void SetSpeed(void *ctrl, float max, float min) {
KartController_SetTargetSpeed(ctrl, lbl_806DA3E0 * (lbl_806DA3E4 * max), lbl_806DA3E0 * (lbl_806DA3E4 * min));
}
static inline void SetInitialSpeed(int kart) {
void *ctrl = Read_U32_p0[kart];
int cup = g_cupId;
int round = g_roundIndex;
float max = GetBaseSpeedMax(GetEnemyParam(), cup, round);
float min = GetBaseSpeedMin(GetEnemyParam(), cup, round);
float scale = fn_801DE7B8()[kart];
SetSpeed(ctrl, max * scale, min * scale);
}
static inline float LapBonus(void *ctrl, int kart) {
int rank = KartController_GetRenderObj(ctrl)->rank;
int lap = KartController_GetRenderObj(ctrl)->lap;
int difference = AI_GetLapDifference(ctrl);
return AI_CalcLapSpeedBonus(kart, g_totalLaps - lap, difference, rank);
}


extern int fn_801DC69C(int);
extern int fn_801DC6CC(int);
extern void *GetKartSlotKartVariant(int);
extern void AI_UseItem(void *, void *);
static inline void VSSetSpeed(void *ctrl, float max, float min) {
KartController_SetTargetSpeed(ctrl, 10.0f * (1000.0f * max), 10.0f * (1000.0f * min));
}
static inline void Speed(AISpeedOwner *self, int kart) {
int round;
float min;
AIPairRecord *record;
void *param;
float bonus;
void *ctrl;
int off;
int lap;
int rank;
float max;
int cup;
int rank1;
void *ictrl;
int icup;
int iround;
if (self->frame < lbl_806D1920) {
float imax, imin, scale;
off = kart * 4;
ictrl = *(void **)((char *)Read_U32_p0 + off);
icup = g_cupId;
iround = g_roundIndex;
imax = GetBaseSpeedMax(GetEnemyParam(), icup, iround);
imin = GetBaseSpeedMin(GetEnemyParam(), icup, iround);
scale = *(float *)((char *)fn_801DE7B8() + off);
imax *= scale;
imin *= scale;
VSSetSpeed(ictrl, imax, imin);
} else {
ctrl = Read_U32_p0[kart];
record = &lbl_806793D8[kart];
param = GetEnemyParam();
max = GetBaseSpeedMax(param, cup = g_cupId, round = g_roundIndex);
min = GetBaseSpeedMin(param, cup, round);
{ rank1 = KartController_GetRenderObj(ctrl)->rank;
bonus = AI_CalcDistanceSpeedBonus(kart, CarObject_GetRenderObj(self->car)->rank, rank1); }
max += bonus; min += bonus;
rank = KartController_GetRenderObj(ctrl)->rank;
lap = KartController_GetRenderObj(ctrl)->lap;
bonus = AI_CalcLapSpeedBonus(kart, g_totalLaps - lap, AI_GetLapDifference(ctrl), rank);
max += bonus; min += bonus;
if (fn_801DC69C(kart) != -1) {
AI_UseItem(Read_U32_p0[kart], GetKartSlotKartVariant(fn_801DC6CC(kart)));
}
bonus = record->speedBonus;
max += bonus; min += bonus;
KartController_SetTargetSpeed(ctrl, 10.0f * (1000.0f * max), 10.0f * (1000.0f * min));
}
}
}
#define self ((AISpeedOwner *)this)
void clEnemyThinkBoxVScli::CalcTargetSpeed(int kart) {
Speed(self, kart);
}
#pragma opt_propagation reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


#pragma cplusplus on
extern "C" const Vec3_p6 lbl_803BD8A8_p6 = {0.0f, 0.0f, 0.0f};
#pragma cplusplus reset
