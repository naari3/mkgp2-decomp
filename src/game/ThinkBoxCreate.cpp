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
void fn_801EC3DC(void) {
lbl_806D1920_p18 = fn_801DE7C4_p18() * 0x3C;
}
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
extern "C"ThinkBoxStorage_p17 *dtor_801EC388(ThinkBoxStorage_p17 *self_p17, short deleting_p17) {
if (self_p17) {
MemoryManager_TimedFree_p17(self_p17->storage_p17);
if (deleting_p17 > 0) MemoryManager_TimedFree_p17(self_p17);
}
return self_p17;
}
extern "C"clEnemyThinkBoxInterface *ThinkBox_Create() {
if (g_gameMode_p17 == 0) return new clEnemyThinkBoxGrandPrix;
if (g_isCommHost_p17) {
if (g_gameMode_p17 == 2) return new clEnemyThinkBoxVSsvr;
return new clEnemyThinkBoxGrandPrix;
}
return new clEnemyThinkBoxVScli;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_SystemInit.cpp (0x801ebc8c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
typedef unsigned long size_t_p16;
void *operator new(size_t_p16);
void operator delete(void *) throw();
struct AIPosition_p16 {
float x_p16, y_p16, z_p16;
AIPosition_p16() {}
~AIPosition_p16() {}
};
struct AIResponder_p16 {
void *vptr_p16;
char state_p16[8];
AIResponder_p16(AIPosition_p16 *);
~AIResponder_p16();
};
struct AIWarpResponder_p16 {
void *vptr_p16;
AIWarpResponder_p16();
~AIWarpResponder_p16();
};
struct AIDriver_p16 {
char opaque_p16[0x308];
AIWarpResponder_p16 *warp_p16;
char tail_p16[0x384-0x30c];
AIDriver_p16(int, void *, float *, int, int, int);
~AIDriver_p16();
};
struct AITornado_p16 {
char opaque_p16[0x154];
AITornado_p16(int, AIDriver_p16 *, void *, int, float, float, float);
~AITornado_p16();
};
struct AIAudio_p16 {
char opaque_p16[0x38];
AIAudio_p16(void *, unsigned char, unsigned char, int, float *);
~AIAudio_p16();
};
struct AIExtra_p16 {
char opaque_p16[0x58];
AIExtra_p16(int, int);
~AIExtra_p16();
};
struct AIRun_p16 {
virtual ~AIRun_p16();
};
struct AIRun2_p16 : AIRun_p16 {
char opaque_p16[0x194];
AIRun2_p16(AIDriver_p16 *, AITornado_p16 *, int, int, int);
};
struct AIRun1_p16 : AIRun_p16 {
char opaque_p16[0x194];
AIRun1_p16(AIDriver_p16 *, AITornado_p16 *, int, int, int);
};
struct AIItem_p16 {
virtual ~AIItem_p16();
char opaque_p16[0x28];
AIItem_p16(AIDriver_p16 *, AITornado_p16 *, int, int);
};
struct AISteering_p16 {
char opaque_p16[0x118];
AISteering_p16(AIDriver_p16 *, AITornado_p16 *);
~AISteering_p16();
};
struct AIAux_p16 {
char opaque_p16[0x8c];
AIAux_p16(AIDriver_p16 *, AITornado_p16 *);
~AIAux_p16();
};
template<class T_p16> struct AIOwn_p16 {
T_p16 *p_p16;
AIOwn_p16() {}
~AIOwn_p16() throw() { delete p_p16; }
void reset_p16(T_p16 *q_p16) throw() {
if (p_p16 != q_p16) { delete p_p16; p_p16 = q_p16; }
}
};
struct AIKart_p16 : AIResponder_p16, AIWarpResponder_p16 {
AIOwn_p16<AIDriver_p16> driver_p16;
AIOwn_p16<AITornado_p16> tornado_p16;
AIOwn_p16<AIAudio_p16> audio_p16;
AIOwn_p16<AIExtra_p16> extra_p16;
AIOwn_p16<AIRun_p16> run_p16;
AIOwn_p16<AIItem_p16> item_p16;
AIOwn_p16<AISteering_p16> steering_p16;
AIOwn_p16<AIAux_p16> aux_p16;
AIPosition_p16 position_p16;
AIPosition_p16 previous_p16;
float matrix_p16[12];
void *path_p16;
int pathId_p16, kartId_p16, characterId_p16, arg7_p16;
float f8c_p16, f90_p16;
unsigned char flag94_p16;
int f98_p16, f9c_p16, fa0_p16;
float fa4_p16;
int fa8_p16, fac_p16, fb0_p16, fb4_p16, fb8_p16, fbc_p16, fc0_p16, fc4_p16, fc8_p16, fcc_p16;
int fd0_p16, fd4_p16, fd8_p16, fdc_p16, fe0_p16, fe4_p16, fe8_p16, fec_p16, ff0_p16;
AIKart_p16(void *, int, int, int);
};
typedef struct AIPairRecord_p16 {
int kartId_p16;
void *driver_p16;
void *field08_p16;
int waypoint_p16;
int nearestKart_p16;
void *nearestDriver_p16;
float distanceSquared_p16;
int catchupTimer_p16;
float catchupDistanceSq_p16;
int avoidState_p16;
int avoidTimer_p16;
int playerDistance_p16;
int inSpeedRange_p16;
float speedBonus_p16;
} AIPairRecord_p16;
struct ThinkBoxBase_p16;
extern "C"{
void MemoryManager_TimedFree_p16(void *);
extern int g_gameMode_p16, g_roundIndex_p16, g_cupId_p16, g_pseudoRandomCounter_p16;
extern void *g_pathSystem_p16, *lbl_806D1928_p16;
extern AIKart_p16 *Read_U32_p16[8];
extern AIPairRecord_p16 lbl_806793D8_p16[8];
extern const float lbl_806DA3F4_p16;
void *GetEnemyParam_p16();
void fn_801DE1B0_p16();
void PathFollower_EnsureGlobalAlloc_p16();
void fn_801DC664_p16();
void fn_801DB95C_p16();
void fn_801DE810_p16();
void ProcessSystemTick_p16(int);
int RaceSlot_GetDriverId_p16(int);
int GetKartSlotCharId_p16(int);
int fn_801E6E18_p16(AIKart_p16 *);
void *KartController_GetRenderObj_p16(AIKart_p16 *);
void *GetKartTuningEntry_p16(void *, int, int, int);
void fn_801E6C68_p16(AIKart_p16 *, int);
void fn_801E6E20_p16(AIKart_p16 *);
void *CarObjects_FindByEventType_p16(int, int *);
ThinkBoxBase_p16 *ThinkBox_Create_p16();
}
struct AISystemBox_p16 {
ThinkBoxBase_p16 *p_p16;
AISystemBox_p16() : p_p16(0) {}
~AISystemBox_p16() { MemoryManager_TimedFree_p16(p_p16); }
void reset_p16(ThinkBoxBase_p16 *q_p16) {
if (p_p16 != q_p16) { MemoryManager_TimedFree_p16(p_p16); p_p16 = q_p16; }
}
};
struct AISystemInitOwner {
AISystemBox_p16 box_p16;
AISystemInitOwner(void *, void *, int);
};
static inline void ResetRecord_p16(AIPairRecord_p16 *p_p16) {
p_p16->kartId_p16 = -1;
p_p16->driver_p16 = 0;
p_p16->field08_p16 = 0;
p_p16->waypoint_p16 = 0;
p_p16->catchupTimer_p16 = 0;
p_p16->catchupDistanceSq_p16 = lbl_806DA3F4_p16;
p_p16->nearestKart_p16 = -1;
p_p16->nearestDriver_p16 = 0;
p_p16->distanceSquared_p16 = lbl_806DA3F4_p16;
p_p16->avoidState_p16 = 0;
p_p16->avoidTimer_p16 = -1;
}
struct SlotTuning_p16 { char pad_p16[0x50]; int mode_p16; };
static inline SlotTuning_p16 *GetSlotTuning_p16(int i_p16) {
int cup_p16;
int round_p16 = g_roundIndex_p16;
cup_p16 = g_cupId_p16;
return (SlotTuning_p16 *)GetKartTuningEntry_p16(GetEnemyParam_p16(), cup_p16, round_p16, i_p16);
}
static inline void InitializeSlot_p16(int i_p16, int flag_p16) {
ProcessSystemTick_p16(0);
Read_U32_p16[i_p16] = 0;
int driver_p16 = RaceSlot_GetDriverId_p16(i_p16);
if (driver_p16 == 6) {
int character_p16 = GetKartSlotCharId_p16(i_p16);
if (g_pathSystem_p16 && !Read_U32_p16[i_p16]) {
AIKart_p16 *ctrl_p16 = new AIKart_p16((void *)character_p16, i_p16, flag_p16, i_p16);
Read_U32_p16[i_p16] = ctrl_p16;
lbl_806793D8_p16[i_p16].kartId_p16 = fn_801E6E18_p16(ctrl_p16);
lbl_806793D8_p16[i_p16].driver_p16 = KartController_GetRenderObj_p16(ctrl_p16);
if (g_gameMode_p16 == 0) {
SlotTuning_p16 *tuning_p16 = GetSlotTuning_p16(i_p16);
if (tuning_p16->mode_p16 == 1) fn_801E6C68_p16(ctrl_p16, 0);
else fn_801E6C68_p16(ctrl_p16, 1);
} else fn_801E6C68_p16(ctrl_p16, 0);
fn_801E6E20_p16(ctrl_p16);
}
} else if (driver_p16 >= 0 && driver_p16 <= 3) {
lbl_806793D8_p16[i_p16].driver_p16 = CarObjects_FindByEventType_p16(driver_p16, &lbl_806793D8_p16[i_p16].kartId_p16);
}
lbl_806793D8_p16[i_p16].avoidState_p16 = 0;
lbl_806793D8_p16[i_p16].avoidTimer_p16 = -1;
}
AISystemInitOwner::AISystemInitOwner(void *path_p16, void *coll_p16, int flag_p16) {
g_pseudoRandomCounter_p16 = 0;
g_pathSystem_p16 = path_p16;
for (int i_p16 = 0; i_p16 < 8; ++i_p16) ResetRecord_p16(&lbl_806793D8_p16[i_p16]);
if (g_gameMode_p16 != 1) {
lbl_806D1928_p16 = coll_p16;
GetEnemyParam_p16();
fn_801DE1B0_p16();
PathFollower_EnsureGlobalAlloc_p16();
fn_801DC664_p16();
fn_801DB95C_p16();
fn_801DE810_p16();
for (int i_p16 = 0; i_p16 < 8; ++i_p16) InitializeSlot_p16(i_p16, flag_p16);
box_p16.reset_p16(ThinkBox_Create_p16());
} else {
lbl_806D1928_p16 = 0;
if (box_p16.p_p16) { MemoryManager_TimedFree_p16(box_p16.p_p16); box_p16.p_p16 = 0; }
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_SystemDtor.cpp (0x801ebaf4) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
typedef struct AIPairRecord_p15 {
int kartId_p15;
void *driver_p15;
void *field08_p15;
int waypoint_p15;
int nearestKart_p15;
void *nearestDriver_p15;
float distanceSquared_p15;
int catchupTimer_p15;
float catchupDistanceSq_p15;
int avoidState_p15;
int avoidTimer_p15;
int playerDistance_p15;
int inSpeedRange_p15;
float speedBonus_p15;
} AIPairRecord_p15;
class AIOwnedController_p15 {
public:
virtual void v8_p15();
virtual ~AIOwnedController_p15();
};
struct AISystemOwner_p15 { void *storage_p15; };
extern "C"{
extern AIOwnedController_p15 *Read_U32_p15[8];
extern AIPairRecord_p15 lbl_806793D8_p15[8];
extern const float lbl_806DA3F4_p15;
extern void *lbl_806D1928_p15;
extern void *g_pathSystem_p15;
void fn_801DE7DC_p15();
void fn_801DB928_p15();
void fn_801DC630_p15();
void fn_801DC5C0_p15();
void fn_801DE15C_p15();
void fn_801DE6E8_p15();
void fn_801DB8BC_p15();
void MemoryManager_TimedFree_p15(void *);
}

#pragma opt_propagation off

static inline void ResetRecord_p15(AIPairRecord_p15 *p_p15) {
void *empty_p15 = 0;
p_p15->kartId_p15 = -1;
p_p15->driver_p15 = empty_p15;
p_p15->field08_p15 = 0;
p_p15->waypoint_p15 = 0;
p_p15->catchupTimer_p15 = 0;
p_p15->catchupDistanceSq_p15 = lbl_806DA3F4_p15;
p_p15->nearestKart_p15 = -1;
p_p15->nearestDriver_p15 = 0;
p_p15->distanceSquared_p15 = lbl_806DA3F4_p15;
p_p15->avoidState_p15 = 0;
p_p15->avoidTimer_p15 = -1;
}
extern "C"AISystemOwner_p15 *AI_SystemDtor(AISystemOwner_p15 *self_p15, short deleting_p15) {
if (self_p15) {
int offset_p15 = 7 * sizeof(Read_U32_p15[0]);
for (int i_p15 = 7; i_p15 >= 0; --i_p15, offset_p15 -= (int)sizeof(Read_U32_p15[0])) {
AIOwnedController_p15 **slot_p15 = (AIOwnedController_p15 **)((char *)&Read_U32_p15 + offset_p15);
if (*slot_p15) {
delete *slot_p15;
*slot_p15 = 0;
}
}
for (unsigned int offset_p15 = 0; offset_p15 < sizeof(lbl_806793D8_p15); offset_p15 += sizeof(AIPairRecord_p15)) {
ResetRecord_p15((AIPairRecord_p15 *)((char *)&lbl_806793D8_p15 + offset_p15));
}
fn_801DE7DC_p15();
fn_801DB928_p15();
fn_801DC630_p15();
fn_801DC5C0_p15();
fn_801DE15C_p15();
fn_801DE6E8_p15();
fn_801DB8BC_p15();
lbl_806D1928_p15 = 0;
g_pathSystem_p15 = 0;
if (self_p15) MemoryManager_TimedFree_p15(self_p15->storage_p15);
if (deleting_p15 > 0) MemoryManager_TimedFree_p15(self_p15);
}
return self_p15;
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
typedef struct AIPairRecord_p14 {
int kartId_p14;
void *driver_p14;
void *field08_p14;
int waypoint_p14;
int nearestKart_p14;
void *nearestDriver_p14;
float distanceSquared_p14;
int catchupTimer_p14;
float catchupDistanceSq_p14;
int avoidState_p14;
int avoidTimer_p14;
int playerDistance_p14;
int inSpeedRange_p14;
float speedBonus_p14;
} AIPairRecord_p14;
typedef struct AISpeedOwner_p14 {
void *vtable_p14;
void *car_p14;
void *partnerCar_p14;
int frame_p14;
} AISpeedOwner_p14;
typedef struct AISpeedRender_p14 {
char pad_p14[0x1F8];
int state_p14;
char pad1FC_p14[0x40];
int rank_p14;
int lap_p14;
} AISpeedRender_p14;
extern void *Read_U32_p14[8];
extern AIPairRecord_p14 lbl_806793D8_p14[8];
extern int lbl_806D1920_p14;
extern int g_cupId_p14, g_roundIndex_p14, g_totalLaps_p14;
extern const float lbl_806DA3E0_p14, lbl_806DA3E4_p14;
extern void *GetEnemyParam_p14(void);
extern float GetBaseSpeedMax_p14(void *, int, int);
extern float GetBaseSpeedMin_p14(void *, int, int);
extern float *fn_801DE7B8_p14(void);
extern void KartController_SetTargetSpeed_p14(void *, float, float);
extern AISpeedRender_p14 *KartController_GetRenderObj_p14(void *);
extern AISpeedRender_p14 *CarObject_GetRenderObj_p14(void *);
extern int AI_GetLapDifference_p14(void *);
extern float AI_CalcDistanceSpeedBonus_p14(int, int, int);
extern float AI_CalcLapSpeedBonus_p14(int, int, int, int);
static inline void SetSpeed_p14(void *ctrl_p14, float max_p14, float min_p14) {
KartController_SetTargetSpeed_p14(ctrl_p14, lbl_806DA3E0_p14 * (lbl_806DA3E4_p14 * max_p14), lbl_806DA3E0_p14 * (lbl_806DA3E4_p14 * min_p14));
}
static inline void SetInitialSpeed_p14(int kart_p14) {
void *ctrl_p14 = Read_U32_p14[kart_p14];
int cup_p14 = g_cupId_p14;
int round_p14 = g_roundIndex_p14;
float max_p14 = GetBaseSpeedMax_p14(GetEnemyParam_p14(), cup_p14, round_p14);
float min_p14 = GetBaseSpeedMin_p14(GetEnemyParam_p14(), cup_p14, round_p14);
float scale_p14 = fn_801DE7B8_p14()[kart_p14];
SetSpeed_p14(ctrl_p14, max_p14 * scale_p14, min_p14 * scale_p14);
}
static inline float LapBonus_p14(void *ctrl_p14, int kart_p14) {
int rank_p14 = KartController_GetRenderObj_p14(ctrl_p14)->rank_p14;
int lap_p14 = KartController_GetRenderObj_p14(ctrl_p14)->lap_p14;
int difference_p14 = AI_GetLapDifference_p14(ctrl_p14);
return AI_CalcLapSpeedBonus_p14(kart_p14, g_totalLaps_p14 - lap_p14, difference_p14, rank_p14);
}
}
class RankingThinkBox_p14 {
public:
virtual void Update_p14();
virtual void UpdateKart_p14(int);
void *lastCar_p14;
void *firstCar_p14;
};
struct RankingManager_p14 { RankingThinkBox_p14 *box_p14; };
extern "C"{
extern int g_gameMode_p14;
extern void *Read_U32_p14[8];
extern void *lbl_806D1928_p14;
unsigned char IsRaceStarted_p14();
void *GetPlayerCarBySlot_p14(int);
void fn_801DC774_p14();
int fn_801E6DDC_p14(void *);
void fn_80208FA0_p14(void *, int, int);
}
extern "C"{
static inline void *FindLast_p14() {
void *last_p14 = 0;
int worst_p14 = 0;
for (int i_p14 = 0; i_p14 < 4; ++i_p14) {
void *car_p14 = GetPlayerCarBySlot_p14(i_p14);
if (car_p14) {
int rank_p14 = CarObject_GetRenderObj_p14(car_p14)->rank_p14;
if (worst_p14 < rank_p14 || last_p14 == 0) { worst_p14 = rank_p14; last_p14 = car_p14; }
}
}
return last_p14;
}
static inline void *FindFirst_p14() {
void *first_p14 = 0;
int best_p14 = 8;
for (int i_p14 = 0; i_p14 < 4; ++i_p14) {
void *car_p14 = GetPlayerCarBySlot_p14(i_p14);
if (car_p14) {
int rank_p14 = CarObject_GetRenderObj_p14(car_p14)->rank_p14;
if (rank_p14 < best_p14 || first_p14 == 0) { best_p14 = rank_p14; first_p14 = car_p14; }
}
}
return first_p14;
}
static inline void Notify_p14(void *ctrl_p14) {
void *coll_p14 = lbl_806D1928_p14;
if (coll_p14) fn_80208FA0_p14(coll_p14, fn_801E6DDC_p14(ctrl_p14), 0);
}
static inline void UpdateKart_p14(RankingManager_p14 *self_p14, int i_p14) {
void *ctrl_p14 = Read_U32_p14[i_p14];
if (ctrl_p14) {
self_p14->box_p14->UpdateKart_p14(i_p14);
Notify_p14(ctrl_p14);
}
}
static inline void UpdateAll_p14(RankingManager_p14 *self_p14) {
for (int i_p14 = 0; i_p14 < 8; ++i_p14) UpdateKart_p14(self_p14, i_p14);
}
static inline RankingThinkBox_p14 *GetThinkBox_p14(RankingManager_p14 *self_p14) {
return self_p14->box_p14;
}
void RankingMgr_UpdatePositions(RankingManager_p14 *self_p14) {
if (g_gameMode_p14 == 1) return;
if (IsRaceStarted_p14()) {
RankingThinkBox_p14 *box_p14 = GetThinkBox_p14(self_p14);
box_p14->lastCar_p14 = FindLast_p14();
box_p14->firstCar_p14 = FindFirst_p14();
self_p14->box_p14->Update_p14();
fn_801DC774_p14();
}
UpdateAll_p14(self_p14);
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
typedef struct SyncSlot_p12 {
char pad00_p12[0x1B];
unsigned char seed_p12;
} SyncSlot_p12;
extern int g_gameMode_p12;
extern int g_pseudoRandomCounter_p12;
extern SyncSlot_p12 *SyncSlot_GetRecv_p12(void);
float PseudoRandom_Next(void)
{
float tbl_p12[16] = {0.625f, 0.25f, 1.0f, 0.0625f, 0.125f, 0.75f, 0.4375f, 0.9375f,
0.375f, 0.6875f, 0.1875f, 0.875f, 0.5625f, 0.8125f, 0.3125f, 0.5f};
if (g_gameMode_p12 == 2) {
return SyncSlot_GetRecv_p12()->seed_p12 / 255.0f;
}
return tbl_p12[g_pseudoRandomCounter_p12++ % 16];
}
int fn_801EB708(void)
{
int tbl_p12[16] = {13, 7, 8, 9, 10, 12, 2, 1, 3, 14, 11, 4, 6, 0, 15, 5};
if (g_gameMode_p12 == 2) {
return SyncSlot_GetRecv_p12()->seed_p12 % 16;
}
return tbl_p12[g_pseudoRandomCounter_p12++ % 16];
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_UpdatePerFrameState.cpp (0x801eadc8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C"{
typedef struct AIPairRecord_p11 {
int kartId_p11;
void *driver_p11;
void *field08_p11;
int waypoint_p11;
int nearestKart_p11;
void *nearestDriver_p11;
float distanceSquared_p11;
int catchupTimer_p11;
float catchupDistanceSq_p11;
int avoidState_p11;
int avoidTimer_p11;
int playerDistance_p11;
int inSpeedRange_p11;
float speedBonus_p11;
} AIPairRecord_p11;
typedef struct AISpeedOwner_p11 {
void *vtable_p11;
void *car_p11;
void *partnerCar_p11;
int frame_p11;
} AISpeedOwner_p11;
typedef struct AISpeedRender_p11 {
char pad_p11[0x1F8];
int state_p11;
char pad1FC_p11[0x40];
int rank_p11;
int lap_p11;
} AISpeedRender_p11;
extern void *Read_U32_p11[8];
extern AIPairRecord_p11 lbl_806793D8_p11[8];
extern int lbl_806D1920_p11;
extern int g_cupId_p11, g_roundIndex_p11, g_totalLaps_p11;
extern const float lbl_806DA3E0_p11, lbl_806DA3E4_p11;
extern void *GetEnemyParam_p11(void);
extern float GetBaseSpeedMax_p11(void *, int, int);
extern float GetBaseSpeedMin_p11(void *, int, int);
extern float *fn_801DE7B8_p11(void);
extern void KartController_SetTargetSpeed_p11(void *, float, float);
extern AISpeedRender_p11 *KartController_GetRenderObj_p11(void *);
extern AISpeedRender_p11 *CarObject_GetRenderObj_p11(void *);
extern int AI_GetLapDifference_p11(void *);
extern float AI_CalcDistanceSpeedBonus_p11(int, int, int);
extern float AI_CalcLapSpeedBonus_p11(int, int, int, int);
static inline void SetSpeed_p11(void *ctrl_p11, float max_p11, float min_p11) {
KartController_SetTargetSpeed_p11(ctrl_p11, lbl_806DA3E0_p11 * (lbl_806DA3E4_p11 * max_p11), lbl_806DA3E0_p11 * (lbl_806DA3E4_p11 * min_p11));
}
static inline void SetInitialSpeed_p11(int kart_p11) {
void *ctrl_p11 = Read_U32_p11[kart_p11];
int cup_p11 = g_cupId_p11;
int round_p11 = g_roundIndex_p11;
float max_p11 = GetBaseSpeedMax_p11(GetEnemyParam_p11(), cup_p11, round_p11);
float min_p11 = GetBaseSpeedMin_p11(GetEnemyParam_p11(), cup_p11, round_p11);
float scale_p11 = fn_801DE7B8_p11()[kart_p11];
SetSpeed_p11(ctrl_p11, max_p11 * scale_p11, min_p11 * scale_p11);
}
static inline float LapBonus_p11(void *ctrl_p11, int kart_p11) {
int rank_p11 = KartController_GetRenderObj_p11(ctrl_p11)->rank_p11;
int lap_p11 = KartController_GetRenderObj_p11(ctrl_p11)->lap_p11;
int difference_p11 = AI_GetLapDifference_p11(ctrl_p11);
return AI_CalcLapSpeedBonus_p11(kart_p11, g_totalLaps_p11 - lap_p11, difference_p11, rank_p11);
}
}
typedef struct Vec_p11 {
float x_p11;
float y_p11;
float z_p11;
} Vec_p11;
typedef float Mtx_p11[3][4];
extern "C"{
void PSMTXIdentity_p11(Mtx_p11 m_p11);
void PSMTXConcat_p11(const Mtx_p11 a_p11, const Mtx_p11 b_p11, Mtx_p11 ab_p11);
void PSMTXRotRad_p11(Mtx_p11 m_p11, char axis_p11, float rad_p11);
void PSVECAdd_p11(const Vec_p11 *a_p11, const Vec_p11 *b_p11, Vec_p11 *ab_p11);
void PSVECScale_p11(const Vec_p11 *src_p11, Vec_p11 *dst_p11, float scale_p11);
float PSVECSquareDistance_p11(const Vec_p11 *a_p11, const Vec_p11 *b_p11);
void Vec3_Subtract_p11(const Vec_p11 *a_p11, const Vec_p11 *b_p11, Vec_p11 *out_p11);
float Vec3_Magnitude_p11(const Vec_p11 *v_p11);
float Vec3_Dot_p11(const Vec_p11 *a_p11, const Vec_p11 *b_p11);
}
struct CollisionObject_p11 {
unsigned char hit_p11;
CollisionObject_p11 *other_p11;
float depth_p11;
Vec_p11 normal_p11;
Vec_p11 contact_p11;
CollisionObject_p11 *next_p11;
int type_p11;
int playerDistance_p11;
float radius_p11;
Vec_p11 half_p11;
Vec_p11 rot_p11;
Vec_p11 pos_p11;
~CollisionObject_p11();
};
struct AIFrameOwner_p11 : AISpeedOwner_p11 {
char opaque10_p11[8];
unsigned char flag18_p11, flag19_p11;
char opaque1A_p11[0x12];
int selectedKart_p11;
};
struct AIFramePosition_p11 : Vec_p11 {
AIFramePosition_p11(float a_p11, float b_p11, float c_p11) { x_p11=a_p11; y_p11=b_p11; z_p11=c_p11; }
~AIFramePosition_p11() {}
};
static inline float &PlayerDistance_p11(AIPairRecord_p11 *p_p11) { return *(float *)&p_p11->playerDistance_p11; }
static inline unsigned char &InSpeedRange_p11(AIPairRecord_p11 *p_p11) { return *(unsigned char *)&p_p11->inSpeedRange_p11; }
extern "C"{
extern void *g_pathSystem_p11;
extern const float lbl_806DA3E8_p11, lbl_806DA3EC_p11, lbl_806DA3F0_p11, lbl_806DA3F4_p11;
extern const float lbl_806DA40C_p11, lbl_806DA414_p11;
float *KartDriver_GetKartRootMtx_p11(void *);
int Waypoint_FindNearest_p11(void *, int, float, float, float, float);
int Path_GetTotalCount_p11(void *);
void *GetKartTuningGPSpeedParams_p11(void *, int, int, int);
void *fn_801DE1B0_p11();
float fn_801DE074_p11();
float fn_801DDF8C_p11();
int fn_801DCCE4_p11();
float fn_801DCCBC_p11( );
int fn_801DCC94_p11(int);
float fn_801DCC6C_p11(int);
}
struct FramePairRecord_p11 {
int kartId_p11;
AISpeedRender_p11 *driver_p11;
int rankDifference_p11;
int waypoint_p11;
int nearestKart_p11;
AISpeedRender_p11 *nearestDriver_p11;
float distanceSquared_p11;
int catchupTimer_p11;
float catchupDistanceSq_p11;
int avoidState_p11, avoidTimer_p11;
float playerDistance_p11;
unsigned char inSpeedRange_p11;
unsigned char opaque31_p11[3];
float speedBonus_p11;
};
static inline FramePairRecord_p11 *FramePairs_p11() {
return reinterpret_cast<FramePairRecord_p11 *>(lbl_806793D8_p11);
}
static inline void FrameVecSubtract_p11(Vec_p11 *v_p11, const Vec_p11 *p_p11) {
v_p11->x_p11 -= p_p11->x_p11; v_p11->y_p11 -= p_p11->y_p11; v_p11->z_p11 -= p_p11->z_p11;
}
static inline float FrameVecSquare_p11(const Vec_p11 *v_p11) {
float x_p11=v_p11->x_p11*v_p11->x_p11, y_p11=v_p11->y_p11*v_p11->y_p11, z_p11=v_p11->z_p11*v_p11->z_p11;
return (x_p11+y_p11)+z_p11;
}
static inline void FrameUpdatePairs_p11(int &i_p11, AISpeedRender_p11 *player_p11, float px_p11, float py_p11, float pz_p11) {
AISpeedRender_p11 *driver_p11;
FramePairRecord_p11 *p_p11;
for (i_p11=0;i_p11<8;++i_p11) {
p_p11=&FramePairs_p11()[i_p11];
if (p_p11 && p_p11->driver_p11) {
driver_p11 = (AISpeedRender_p11 *)p_p11->driver_p11;
float *mtx_p11 = KartDriver_GetKartRootMtx_p11(driver_p11);
float z_p11, y_p11, x_p11;
x_p11=mtx_p11[3]; y_p11=mtx_p11[7]; z_p11=mtx_p11[11];
p_p11->rankDifference_p11 = driver_p11->rank_p11 - player_p11->rank_p11;
p_p11->waypoint_p11 = Waypoint_FindNearest_p11(g_pathSystem_p11, 0, x_p11,y_p11,z_p11,lbl_806DA3E8_p11);
p_p11->nearestKart_p11 = -1;
p_p11->nearestDriver_p11 = 0;
p_p11->distanceSquared_p11 = lbl_806DA3EC_p11;
p_p11->distanceSquared_p11 *= p_p11->distanceSquared_p11;
p_p11->distanceSquared_p11 *= lbl_806DA3F0_p11;
Vec_p11 pos_p11; pos_p11.x_p11=x_p11;pos_p11.y_p11=y_p11;pos_p11.z_p11=z_p11;
for (int j_p11=0;j_p11<8;++j_p11) {
FramePairRecord_p11 *other_p11 = &FramePairs_p11()[j_p11];
if (p_p11 != other_p11 && other_p11->driver_p11) {
float *m_p11 = KartDriver_GetKartRootMtx_p11(other_p11->driver_p11);
Vec_p11 v_p11;
float y_p11=m_p11[7],z_p11=m_p11[11],x_p11=m_p11[3];
v_p11.x_p11=x_p11;v_p11.y_p11=y_p11;v_p11.z_p11=z_p11;
float d_p11 = PSVECSquareDistance_p11(&v_p11,&pos_p11);
if (d_p11 < p_p11->distanceSquared_p11) {
p_p11->distanceSquared_p11=d_p11;
p_p11->nearestKart_p11=j_p11;
p_p11->nearestDriver_p11=other_p11->driver_p11;
}
}
}
float dz_p11=z_p11-pz_p11;
float dx_p11=x_p11-px_p11;
p_p11->playerDistance_p11=dx_p11*dx_p11+dz_p11*dz_p11;
}
}
}
static inline void FrameFindRank_p11(int &index_p11, int rank_p11, AISpeedRender_p11 *&driver_p11, FramePairRecord_p11 *&record_p11) {
for (; index_p11 < 8; ++index_p11) {
record_p11 = &FramePairs_p11()[index_p11];
if (record_p11 && record_p11->driver_p11 && record_p11->driver_p11->rank_p11 == rank_p11) {
driver_p11 = record_p11->driver_p11;
break;
}
}
}
static inline void FrameRaceProgress_p11(AISpeedRender_p11 *player_p11, int waypoint_p11, AISpeedRender_p11 *rival_p11,
FramePairRecord_p11 *record_p11, int &playerProgress_p11, int &rivalProgress_p11) {
int count_p11 = Path_GetTotalCount_p11(g_pathSystem_p11);
int playerLap_p11 = player_p11->lap_p11;
int total_p11 = g_totalLaps_p11;
int rivalLap_p11 = rival_p11->lap_p11;
playerProgress_p11 = waypoint_p11;
int playerRemaining_p11 = total_p11 - playerLap_p11;
rivalProgress_p11 = record_p11->waypoint_p11;
int rivalRemaining_p11 = total_p11 - rivalLap_p11;
playerRemaining_p11 *= count_p11;
rivalRemaining_p11 *= count_p11;
playerProgress_p11 += playerRemaining_p11;
rivalProgress_p11 += rivalRemaining_p11;
}
#define self_p11 ((AIFrameOwner_p11 *)this)
void clEnemyThinkBoxGrandPrix::Update() {
float distance_p11;
int maxFrames_p11 = lbl_806D1920_p11;
++self_p11->frame_p11;
if (maxFrames_p11 < self_p11->frame_p11) self_p11->frame_p11=maxFrames_p11;
AISpeedRender_p11 *player_p11 = CarObject_GetRenderObj_p11(self_p11->car_p11);
float *mtx_p11 = KartDriver_GetKartRootMtx_p11(player_p11);
float px_p11=mtx_p11[3],py_p11=mtx_p11[7],pz_p11=mtx_p11[11];
int pairIndex_p11;
FrameUpdatePairs_p11(pairIndex_p11, player_p11, px_p11, py_p11, pz_p11);
int waypoint_p11;
if (self_p11->selectedKart_p11 < 0) waypoint_p11=Waypoint_FindNearest_p11(g_pathSystem_p11,0,px_p11,py_p11,pz_p11,lbl_806DA3E8_p11);
else waypoint_p11=lbl_806793D8_p11[self_p11->selectedKart_p11].waypoint_p11;
{
int nearest_p11=-1;
AIFramePosition_p11 pos_p11(mtx_p11[3],mtx_p11[7],mtx_p11[11]);
distance_p11=lbl_806DA414_p11;
for (int i_p11=0;i_p11<8;++i_p11) {
FramePairRecord_p11 *p_p11=&FramePairs_p11()[i_p11];
if (p_p11 && p_p11->driver_p11 && p_p11->driver_p11 != player_p11 && p_p11->catchupTimer_p11 >= 0) {
float *m_p11=KartDriver_GetKartRootMtx_p11(p_p11->driver_p11);
float y_p11=m_p11[7],x_p11=m_p11[3],z_p11=m_p11[11];
AIFramePosition_p11 v_p11(x_p11,y_p11,z_p11);
FrameVecSubtract_p11(&v_p11,&pos_p11);
float d_p11=FrameVecSquare_p11(&v_p11);
if (d_p11 <= distance_p11) { nearest_p11=i_p11;distance_p11=d_p11; }
}
}
if (nearest_p11 >= 0) {
FramePairRecord_p11 *p_p11=&FramePairs_p11()[nearest_p11];
int cup_p11, round_p11;
round_p11=g_roundIndex_p11; cup_p11=g_cupId_p11;
struct Tuning_p11 { char pad_p11[0x18];float duration_p11; };
Tuning_p11 *t_p11=(Tuning_p11 *)GetKartTuningGPSpeedParams_p11(GetEnemyParam_p11(),cup_p11,round_p11,nearest_p11);
if (p_p11->catchupTimer_p11 == 0) p_p11->catchupTimer_p11=(int)(lbl_806DA40C_p11*t_p11->duration_p11);
p_p11->catchupDistanceSq_p11=distance_p11;
} else {
for (int i_p11=0;i_p11<8;++i_p11) {
FramePairRecord_p11 *p_p11=&FramePairs_p11()[i_p11];
if (p_p11->catchupTimer_p11 > 0) p_p11->catchupTimer_p11=0;
p_p11->catchupDistanceSq_p11=lbl_806DA3F4_p11;
}
}
}
int behindIndex_p11;
self_p11->flag18_p11 = behindIndex_p11 = 0;
if (player_p11->rank_p11 == 0) {
AISpeedRender_p11 *behind_p11 = 0;
FramePairRecord_p11 *behindRecord_p11;
FrameFindRank_p11(behindIndex_p11, 1, behind_p11, behindRecord_p11);
if (behind_p11) {
int playerProgress_p11, rivalProgress_p11;
FrameRaceProgress_p11(player_p11, waypoint_p11, behind_p11, behindRecord_p11, playerProgress_p11, rivalProgress_p11);
fn_801DE1B0_p11();
if (fn_801DE074_p11() <= lbl_806DA3E0_p11 * (float)playerProgress_p11 -
lbl_806DA3E0_p11 * (float)rivalProgress_p11) {
self_p11->flag18_p11 = 1;
}
}
}
int aheadIndex_p11;
self_p11->flag19_p11 = aheadIndex_p11 = 0;
if (player_p11->rank_p11 == 5) {
AISpeedRender_p11 *ahead_p11 = 0;
FramePairRecord_p11 *aheadRecord_p11;
FrameFindRank_p11(aheadIndex_p11, 4, ahead_p11, aheadRecord_p11);
if (ahead_p11) {
int playerProgress_p11, rivalProgress_p11;
FrameRaceProgress_p11(player_p11, waypoint_p11, ahead_p11, aheadRecord_p11, playerProgress_p11, rivalProgress_p11);
fn_801DE1B0_p11();
if (fn_801DDF8C_p11() <= lbl_806DA3E0_p11 * (float)rivalProgress_p11 -
lbl_806DA3E0_p11 * (float)playerProgress_p11) {
self_p11->flag19_p11 = 1;
}
}
}
int mode_p11=fn_801DCCE4_p11();
if (mode_p11 >= 0) {
int count_p11=0;
float radius_p11=fn_801DCCBC_p11( );
float radius2_p11=radius_p11*radius_p11;
int state_p11[8];
for (int i_p11=0;i_p11<8;++i_p11) {
FramePairRecord_p11 *p_p11=&FramePairs_p11()[i_p11];
state_p11[i_p11]=0;
if (p_p11 && p_p11->driver_p11) {
unsigned char old_p11=p_p11->inSpeedRange_p11;
float bonus_p11=p_p11->speedBonus_p11;
p_p11->speedBonus_p11=lbl_806DA3F4_p11;
p_p11->inSpeedRange_p11=0;
if (p_p11->playerDistance_p11 < radius2_p11) {
++count_p11;
if (!old_p11) state_p11[i_p11]=2; else state_p11[i_p11]=1;
if (lbl_806DA3F4_p11 != bonus_p11) state_p11[i_p11]=2;
p_p11->inSpeedRange_p11=1;
}
}
}
if (count_p11 > fn_801DCC94_p11(mode_p11)) {
float bonus_p11=fn_801DCC6C_p11(mode_p11);
for (int i_p11=0;i_p11<8;++i_p11) {
FramePairRecord_p11 *p_p11=&FramePairs_p11()[i_p11];
if (p_p11 && state_p11[i_p11]==2) p_p11->speedBonus_p11=bonus_p11;
}
}
} else {
for (int i_p11=0;i_p11<8;++i_p11) {
FramePairRecord_p11 *p_p11=&FramePairs_p11()[i_p11];
if (p_p11) p_p11->speedBonus_p11=lbl_806DA3F4_p11;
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
float v_p10[3];
float speed_p10;
float accel_p10;
int ids_p10[3];
} PathSlot_p10;
class KartAI_p10 {
public:
virtual void v8_p10();
virtual void vC_p10();
virtual void Think_p10(int kart_p10);
};
extern "C"{
extern void *Read_U32_p10[8];
extern int g_cupId_p10;
extern int g_roundIndex_p10;
extern PathSlot_p10 lbl_806792D8_p10[8];
extern const float lbl_806DA3E0_p10;
extern const float lbl_806DA3E4_p10;
void *GetEnemyParam_p10(void);
float GetKartTuningSpeedFactor_p10(void *param_p10, int cup_p10, int round_p10, int kart_p10);
unsigned char IsRaceStarted_p10(void);
void KartController_SetTargetSpeed_p10(void *kart_p10, float a_p10, float b_p10);
void KartController_TimedUpdate_p10(void *kart_p10);
int fn_801DC6FC_p10(int kart_p10);
int fn_801DC72C_p10(int kart_p10);
void fn_801E6B0C_p10(void *kart_p10, float v_p10);
void fn_801E6B38_p10(void *kart_p10, float v_p10);
void fn_801E6B64_p10(void *kart_p10, int v_p10);
void fn_801E6C10_p10(void *kart_p10, int v_p10);
}
static inline float TuningFactor_p10(int kart_p10) {
int cup_p10;
int round_p10;
round_p10 = g_roundIndex_p10;
cup_p10 = g_cupId_p10;
return GetKartTuningSpeedFactor_p10(GetEnemyParam_p10(), cup_p10, round_p10, kart_p10);
}
static inline float StartSpeed_p10(int kart_p10) {
return lbl_806DA3E0_p10 * (lbl_806DA3E4_p10 * TuningFactor_p10(kart_p10));
}
extern "C"{
unsigned char fn_801E6DD4_p10(void *);
void fn_801E6C54_p10(void *, int);
extern int g_gameMode_p10;
int *AI_GetItemList_p10(void *, int, int, int, int);
int ReplayRandCursor_Advance_p10(void *, int, int);
}
static inline int *ItemList_p10(int kart_p10) {
int mode_p10;
int *items_p10;
int round_p10;
int cup_p10;
cup_p10 = g_cupId_p10;
round_p10 = g_roundIndex_p10;
mode_p10 = g_gameMode_p10;
items_p10 = AI_GetItemList_p10(GetEnemyParam_p10(), mode_p10, cup_p10, round_p10, kart_p10);
return items_p10;
}
#define self_p10 ((KartAI_p10 *)this)
void clEnemyThinkBoxGrandPrix::UpdateKart(int kart_p10) {
void *ctrl_p10 = Read_U32_p10[kart_p10];
if (ctrl_p10 == 0) return;
if (!IsRaceStarted_p10()) {
float speed_p10 = StartSpeed_p10(kart_p10);
KartController_SetTargetSpeed_p10(ctrl_p10, speed_p10, speed_p10);
} else {
self_p10->Think_p10(kart_p10);
}
KartController_TimedUpdate_p10(ctrl_p10);
if (fn_801E6DD4_p10(ctrl_p10)) {
fn_801E6C54_p10(ctrl_p10, 0);
int *items_p10 = ItemList_p10(kart_p10);
int *p_p10 = items_p10;
int count_p10 = 0;
while (*p_p10 > -1) { ++p_p10; ++count_p10; }
fn_801E6C10_p10(ctrl_p10, items_p10[ReplayRandCursor_Advance_p10(items_p10, count_p10, 0)]);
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
typedef struct AIPairRecord_p9 {
int kartId_p9;
void *driver_p9;
void *field08_p9;
int waypoint_p9;
int nearestKart_p9;
void *nearestDriver_p9;
float distanceSquared_p9;
int catchupTimer_p9;
float catchupDistanceSq_p9;
int avoidState_p9;
int avoidTimer_p9;
int playerDistance_p9;
int inSpeedRange_p9;
float speedBonus_p9;
} AIPairRecord_p9;
typedef struct AISpeedOwner_p9 {
void *vtable_p9;
void *car_p9;
void *partnerCar_p9;
int frame_p9;
} AISpeedOwner_p9;
typedef struct AISpeedRender_p9 {
char pad_p9[0x1F8];
int state_p9;
char pad1FC_p9[0x40];
int rank_p9;
int lap_p9;
} AISpeedRender_p9;
extern void *Read_U32_p9[8];
extern AIPairRecord_p9 lbl_806793D8_p9[8];
extern int lbl_806D1920_p9;
extern int g_cupId_p9, g_roundIndex_p9, g_totalLaps_p9;
extern const float lbl_806DA3E0_p9, lbl_806DA3E4_p9;
extern void *GetEnemyParam_p9(void);
extern float GetBaseSpeedMax_p9(void *, int, int);
extern float GetBaseSpeedMin_p9(void *, int, int);
extern float *fn_801DE7B8_p9(void);
extern void KartController_SetTargetSpeed_p9(void *, float, float);
extern AISpeedRender_p9 *KartController_GetRenderObj_p9(void *);
extern AISpeedRender_p9 *CarObject_GetRenderObj_p9(void *);
extern int AI_GetLapDifference_p9(void *);
extern float AI_CalcDistanceSpeedBonus_p9(int, int, int);
extern float AI_CalcLapSpeedBonus_p9(int, int, int, int);
static inline void SetSpeed_p9(void *ctrl_p9, float max_p9, float min_p9) {
KartController_SetTargetSpeed_p9(ctrl_p9, lbl_806DA3E0_p9 * (lbl_806DA3E4_p9 * max_p9), lbl_806DA3E0_p9 * (lbl_806DA3E4_p9 * min_p9));
}
static inline void SetInitialSpeed_p9(int kart_p9) {
void *ctrl_p9 = Read_U32_p9[kart_p9];
int cup_p9 = g_cupId_p9;
int round_p9 = g_roundIndex_p9;
float max_p9 = GetBaseSpeedMax_p9(GetEnemyParam_p9(), cup_p9, round_p9);
float min_p9 = GetBaseSpeedMin_p9(GetEnemyParam_p9(), cup_p9, round_p9);
float scale_p9 = fn_801DE7B8_p9()[kart_p9];
SetSpeed_p9(ctrl_p9, max_p9 * scale_p9, min_p9 * scale_p9);
}
static inline float LapBonus_p9(void *ctrl_p9, int kart_p9) {
int rank_p9 = KartController_GetRenderObj_p9(ctrl_p9)->rank_p9;
int lap_p9 = KartController_GetRenderObj_p9(ctrl_p9)->lap_p9;
int difference_p9 = AI_GetLapDifference_p9(ctrl_p9);
return AI_CalcLapSpeedBonus_p9(kart_p9, g_totalLaps_p9 - lap_p9, difference_p9, rank_p9);
}
typedef struct GPOwner_p9 { AISpeedOwner_p9 common_p9; int field10_p9, followDistance_p9; } GPOwner_p9;
typedef struct GPStatus_p9 { char pad_p9[0x10]; unsigned long long flagsA_p9, flagsB_p9; } GPStatus_p9;
typedef struct GPDriver_p9 {
char pad_p9[0x1F4]; int state_p9; char pad1F8_p9[0x44]; int rank_p9;
char pad240_p9[0xC4]; GPStatus_p9 *status_p9;
} GPDriver_p9;
typedef struct GPSpeedParams_p9 { float normalDistance_p9, normalA_p9, normalB_p9, retreatDistance_p9, retreatA_p9, retreatB_p9, cooldown_p9; } GPSpeedParams_p9;
extern GPSpeedParams_p9 *GetKartTuningGPSpeedParams_p9(void *, int, int, int);
extern int abs_p9(int);
extern float AI_CalcItemSpeedBonus_p9(void *, int, float, float);
extern void AI_UpdateItemUseLogic_p9(void *, int);
static inline void GPSetSpeed_p9(void *ctrl_p9, float max_p9, float min_p9) {
KartController_SetTargetSpeed_p9(ctrl_p9, 10.0f * (1000.0f * max_p9), 10.0f * (1000.0f * min_p9));
}
static inline void GPInitialSpeed_p9(int kart_p9) {
void *ctrl_p9 = Read_U32_p9[kart_p9];
int cup_p9 = g_cupId_p9;
int round_p9 = g_roundIndex_p9;
float max_p9 = GetBaseSpeedMax_p9(GetEnemyParam_p9(), cup_p9, round_p9);
float min_p9 = GetBaseSpeedMin_p9(GetEnemyParam_p9(), cup_p9, round_p9);
float scale_p9 = fn_801DE7B8_p9()[kart_p9];
max_p9 *= scale_p9;
min_p9 *= scale_p9;
GPSetSpeed_p9(ctrl_p9, max_p9, min_p9);
}
static inline float GPLapBonus_p9(void *ctrl_p9, int kart_p9) {
int lap_p9;
int rank_p9 = KartController_GetRenderObj_p9(ctrl_p9)->rank_p9;
lap_p9 = KartController_GetRenderObj_p9(ctrl_p9)->lap_p9;
{
int difference_p9 = AI_GetLapDifference_p9(ctrl_p9);
return AI_CalcLapSpeedBonus_p9(kart_p9, g_totalLaps_p9 - lap_p9, difference_p9, rank_p9);
}
}
static inline float GPDistanceBonus_p9(GPOwner_p9 *self_p9, void *ctrl_p9, int kart_p9) {
int rank_p9 = KartController_GetRenderObj_p9(ctrl_p9)->rank_p9;
return AI_CalcDistanceSpeedBonus_p9(kart_p9, CarObject_GetRenderObj_p9(self_p9->common_p9.car_p9)->rank_p9, rank_p9);
}
static inline int HasFlags_p9(GPStatus_p9 *status_p9, unsigned long long mask_p9) {
unsigned long long flags_p9 = status_p9->flagsA_p9;
flags_p9 |= status_p9->flagsB_p9;
return (flags_p9 & mask_p9) != 0;
}
static inline float GPCatchup_p9(AIPairRecord_p9 *record_p9, int kart_p9) {
if (record_p9->catchupTimer_p9 > 0) {
GPSpeedParams_p9 *params_p9 = GetKartTuningGPSpeedParams_p9(GetEnemyParam_p9(), g_cupId_p9, g_roundIndex_p9, kart_p9);
if ((int)record_p9->field08_p9 < 0) {
float distance_p9;
--record_p9->catchupTimer_p9;
if (record_p9->catchupTimer_p9 <= 0) record_p9->catchupTimer_p9 = -(int)(60.0f * (0.25f * params_p9->cooldown_p9));
distance_p9 = 10.0f * (1000.0f * params_p9->retreatDistance_p9);
if (distance_p9 * distance_p9 < record_p9->catchupDistanceSq_p9) return 0.0f;
return params_p9->retreatA_p9 + params_p9->retreatB_p9;
} else {
float distance_p9 = 10.0f * (1000.0f * params_p9->normalDistance_p9);
if (distance_p9 * distance_p9 < record_p9->catchupDistanceSq_p9) return 0.0f;
return params_p9->normalA_p9 + params_p9->normalB_p9;
}
} else {
if (record_p9->catchupTimer_p9 < 0) ++record_p9->catchupTimer_p9;
record_p9->catchupDistanceSq_p9 = 0.0f;
return 0.0f;
}
}
static inline float GPScaleFollowDelta_p9(int delta_p9, float factor_p9) {
float value_p9 = delta_p9;
return factor_p9 * value_p9;
}
static inline float FollowBonus_p9(GPOwner_p9 *self_p9, AIPairRecord_p9 *record_p9, AIPairRecord_p9 *other_p9, int mode_p9) {
int delta_p9;
float bonus_p9;
if (record_p9->avoidState_p9) return 0.0f;
if (mode_p9 == 2) { record_p9->avoidState_p9 = 2; record_p9->avoidTimer_p9 = 120; }
else { record_p9->avoidState_p9 = 1; record_p9->avoidTimer_p9 = 240; }
delta_p9 = abs_p9(record_p9->waypoint_p9 - other_p9->waypoint_p9) - self_p9->followDistance_p9;
bonus_p9 = GPScaleFollowDelta_p9(delta_p9, mode_p9 == 2 ? 2.4f : 4.2000003f);
if (mode_p9 == 2) { if (0.0f < bonus_p9) bonus_p9 = -bonus_p9; }
else { if (bonus_p9 < 0.0f) bonus_p9 = -bonus_p9; }
return bonus_p9;
}
}
#define self_p9 ((GPOwner_p9 *)this)
void clEnemyThinkBoxGrandPrix::CalcTargetSpeed(int kart_p9) {
AIPairRecord_p9 *record_p9 = &lbl_806793D8_p9[kart_p9];
if (self_p9->common_p9.frame_p9 < lbl_806D1920_p9) {
GPInitialSpeed_p9(kart_p9);
record_p9->avoidState_p9 = 2;
record_p9->avoidTimer_p9 = 1;
} else {
void *ctrl_p9 = Read_U32_p9[kart_p9];
void *param_p9 = GetEnemyParam_p9();
int cup_p9;
int round_p9;
float max_p9 = GetBaseSpeedMax_p9(param_p9, cup_p9 = g_cupId_p9, round_p9 = g_roundIndex_p9);
float min_p9 = GetBaseSpeedMin_p9(param_p9, cup_p9, round_p9);
float bonus_p9 = GPCatchup_p9(record_p9, kart_p9);
int rank_p9;
GPDriver_p9 *driver_p9;
int candidateRank_p9;
int targetRank_p9;
int i_p9;
int distance_p9;
AIPairRecord_p9 *base_p9;
max_p9 += bonus_p9; min_p9 += bonus_p9;
rank_p9 = ((GPDriver_p9 *)record_p9->driver_p9)->rank_p9;
if (rank_p9 > 0) {
AIPairRecord_p9 *other_p9 = 0;
distance_p9 = 1;
i_p9 = 0;
base_p9 = lbl_806793D8_p9;
while (i_p9 < 8) {
other_p9 = &base_p9[i_p9];
driver_p9 = (GPDriver_p9 *)other_p9->driver_p9;
if (driver_p9 && (candidateRank_p9 = driver_p9->rank_p9, targetRank_p9 = rank_p9 - distance_p9, targetRank_p9 == candidateRank_p9)) {
if (driver_p9->state_p9 < 0 || driver_p9->state_p9 > 3) break;
if (candidateRank_p9 == 0) {
bonus_p9 = FollowBonus_p9(self_p9, record_p9, other_p9, 1);
max_p9 += bonus_p9; min_p9 += bonus_p9;
break;
} else {
i_p9 = 0; other_p9 = 0; ++distance_p9;
}
} else other_p9 = 0;
++i_p9;
}
if (record_p9->avoidState_p9 == 0) {
if (!other_p9) record_p9->avoidTimer_p9 = -1;
else if (!HasFlags_p9(((GPDriver_p9 *)other_p9->driver_p9)->status_p9, ~(unsigned long long)0)) {
int separation_p9 = abs_p9(record_p9->waypoint_p9 - other_p9->waypoint_p9);
if (separation_p9 < self_p9->followDistance_p9) {
bonus_p9 = FollowBonus_p9(self_p9, record_p9, other_p9, 2);
max_p9 += bonus_p9; min_p9 += bonus_p9;
}
if (self_p9->followDistance_p9 < separation_p9) {
bonus_p9 = FollowBonus_p9(self_p9, record_p9, other_p9, 1);
max_p9 += bonus_p9; min_p9 += bonus_p9;
}
} else record_p9->avoidTimer_p9 = -1;
}
if (record_p9->avoidTimer_p9 > 0) {
--record_p9->avoidTimer_p9;
if (record_p9->avoidTimer_p9 <= 0) { record_p9->avoidState_p9 = 0; record_p9->avoidTimer_p9 = -1; }
}
}
bonus_p9 = GPLapBonus_p9(ctrl_p9, kart_p9);
min_p9 += bonus_p9; max_p9 += bonus_p9;
bonus_p9 = AI_CalcItemSpeedBonus_p9(self_p9, kart_p9, max_p9, min_p9);
max_p9 += bonus_p9; min_p9 += bonus_p9;
bonus_p9 = GPDistanceBonus_p9(self_p9, ctrl_p9, kart_p9);
max_p9 += bonus_p9; min_p9 += bonus_p9;
bonus_p9 = record_p9->speedBonus_p9;
max_p9 += bonus_p9; min_p9 += bonus_p9;
AI_UpdateItemUseLogic_p9(self_p9, kart_p9);
GPSetSpeed_p9(ctrl_p9, max_p9, min_p9);
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_CalcItemSpeedBonus.c (0x801ea500) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus off
typedef unsigned long long ItemEffectMask_p8;
typedef struct ItemEffectBus_p8 {
void *driver_p8;
unsigned char bonkPending_p8;
unsigned char pad05_p8[3];
unsigned int eventFlags_p8;
unsigned int pad0C_p8;
ItemEffectMask_p8 mask_p8;
ItemEffectMask_p8 snapshot_p8;
unsigned char positionPending_p8;
unsigned char pad21_p8[3];
float timer24_p8;
float timer28_p8;
int actionMode_p8;
float position_p8[3];
float bonkPosition_p8[3];
float timer48_p8;
int pad4C_p8;
int tornadoCooldown_p8;
} ItemEffectBus_p8;
struct Accessory_p8;
struct DriverTail_p8;
struct EffectState_p8;
struct HSD_JObj_p8;
struct ItemEffectBus_p8;
struct KartHelper_p8;
struct Normal3D_p8;
struct TireFX_p8;
typedef struct KartDriver_p8 KartDriver_p8;
struct KartDriver_p8 {
struct Normal3D_p8 *model_p8;
struct Normal3D_p8 *lodMid_p8;
struct Normal3D_p8 *lodFar_p8;
struct Normal3D_p8 *driver_p8;
struct Normal3D_p8 *animation_p8;
struct Normal3D_p8 *other_p8;
struct Normal3D_p8 *obj18_p8;
struct Normal3D_p8 *accessory_p8;
struct Normal3D_p8 *extra_p8;
struct Normal3D_p8 *parts_p8[49];
struct HSD_JObj_p8 *wheel_p8[4];
void *ground_p8[4];
void *joint108_p8;
void *engine_p8;
void *body_p8;
void *mufflerL_p8;
void *mufflerR_p8;
void *handNull_p8;
void *teresa_p8;
void *info_p8;
void *head_p8;
void *a12C_p8;
void *handGoo_p8;
void *handPa_p8;
void *a138_p8;
void *joint13C_p8;
void *joint140_p8;
void *joint144_p8;
void *joint148_p8;
void *joint14C_p8;
void *extraEnabled_p8;
void *joint154_p8;
void *joint158_p8;
void *joint15C_p8;
void *joint160_p8;
struct HSD_JObj_p8 *joint164_p8;
struct HSD_JObj_p8 *joint_168_p8;
struct HSD_JObj_p8 *joint16C_p8;
float baseRotZ_p8;
unsigned char showAccessory_p8;
unsigned char pad_175_p8[0x3];
int a178_p8;
void *matrixSource_p8;
unsigned char pad_180_p8[0x68];
int visible_p8;
unsigned char pad_1EC_p8[0x4];
long currentState_p8;
int slot_p8;
int chara_p8;
unsigned char pad_1FC_p8[0x8];
unsigned char flag204_p8;
unsigned char pad_205_p8[0x13];
int contextSlot_p8;
unsigned char pad_21C_p8[0x10];
int a22C_p8;
unsigned char pad_230_p8[0x8];
int visible_238_p8;
int airState_p8;
int lap_p8;
unsigned char pad_244_p8[0x4];
void *raceSlot_p8;
int a24C_p8;
unsigned char pad_250_p8[0x4C];
struct Accessory_p8 *driver_29C_p8;
unsigned char pad_2A0_p8[0x11];
unsigned char noItems_p8;
unsigned char pad_2B2_p8[0xE];
long currentItemId_p8;
unsigned char pad_2C4_p8[0x8];
int coins_p8;
unsigned char forceDraw_p8;
unsigned char pad_2D1_p8[0xB];
void *seSlots_p8[10];
struct ItemEffectBus_p8 *itemBus_p8;
unsigned char pad_308_p8[0x4];
struct TireFX_p8 *tireFX_p8;
unsigned char pad_310_p8[0x8];
float a318_p8;
float a31C_p8;
float a320_p8;
float a324_p8;
float a328_p8;
struct EffectState_p8 *a32C_p8;
unsigned char pad_330_p8[0x8];
float velocity_p8[3];
struct DriverTail_p8 *tail_p8;
unsigned char pad_348_p8[0x14];
struct KartHelper_p8 *helper35C_p8;
struct KartHelper_p8 *helper360_p8;
unsigned char pad_364_p8[0x4];
unsigned char a368_p8;
unsigned char pad_369_p8[0xB];
int a374_p8;
struct KartHelper_p8 *helper378_p8;
unsigned char pad_37C_p8[0x4];
struct KartHelper_p8 *helper380_p8;
};
typedef struct KartObj_p8 KartObj_p8;
struct KartObj_p8 {
unsigned char pad_000_p8[0xF0];
int hitCooldown_p8;
};
typedef struct AIItemState_p8 {
char pad0_p8[0x4];
void *car_p8;
char pad8_p8[0x10];
unsigned char useBoost_p8;
unsigned char useBrake_p8;
char pad1A_p8[2];
int boostTimer_p8;
float boostPenalty_p8;
int hitTimer_p8;
float hitPenalty_p8;
} AIItemState_p8;
extern KartObj_p8 *Read_U32_p8[];
extern void *fn_801DE1B0_p8(void);
extern KartDriver_p8 *CarObject_GetRenderObj_p8(void *car_p8);
extern float fn_801DE0E8_p8(void *param_p8);
extern float fn_801DE000_p8(void *param_p8);
extern int fn_801DDE7C_p8(void *param_p8);
extern float fn_801DDF04_p8(void *param_p8);
extern int fn_801DDD6C_p8(void *param_p8);
extern float fn_801DDDF4_p8(void *param_p8);
extern int AI_GetHitCooldown_p8(int kart_p8);
static inline int KartStatus_HasFlag_p8(ItemEffectBus_p8 *s_p8, unsigned long long mask_p8) {
unsigned long long f_p8 = s_p8->mask_p8;
f_p8 |= s_p8->snapshot_p8;
return (f_p8 & mask_p8) != 0;
}
float AI_CalcItemSpeedBonus(AIItemState_p8 *self_p8, int kart_p8) {
ItemEffectBus_p8 *status_p8;
KartObj_p8 *kartObj_p8;
void *param_p8;
float bonus_p8;
kartObj_p8 = Read_U32_p8[kart_p8];
param_p8 = fn_801DE1B0_p8();
status_p8 = CarObject_GetRenderObj_p8(self_p8->car_p8)->itemBus_p8;
bonus_p8 = 0.0f;
if (self_p8->useBoost_p8) {
bonus_p8 += fn_801DE0E8_p8(param_p8);
}
if (self_p8->useBrake_p8) {
bonus_p8 -= fn_801DE000_p8(param_p8);
}
if (status_p8->bonkPending_p8 && self_p8->boostTimer_p8 <= 0) {
self_p8->boostTimer_p8 = fn_801DDE7C_p8(param_p8);
self_p8->boostPenalty_p8 = fn_801DDF04_p8(param_p8);
}
if (self_p8->boostTimer_p8 > 0) {
bonus_p8 -= self_p8->boostPenalty_p8;
self_p8->boostTimer_p8--;
if (self_p8->boostTimer_p8 <= 0) {
self_p8->boostTimer_p8 = 0;
self_p8->boostPenalty_p8 = 0.0f;
}
}
if (KartStatus_HasFlag_p8(status_p8, 0x10000) && self_p8->hitTimer_p8 <= 0) {
self_p8->hitTimer_p8 = fn_801DDD6C_p8(param_p8);
self_p8->hitPenalty_p8 = fn_801DDDF4_p8(param_p8);
}
if (KartStatus_HasFlag_p8(status_p8, 0x10000)) {
int cooldown_p8 = AI_GetHitCooldown_p8(kart_p8);
if (cooldown_p8 > 0 && kartObj_p8->hitCooldown_p8 < cooldown_p8) {
kartObj_p8->hitCooldown_p8 = cooldown_p8;
}
}
if (self_p8->hitTimer_p8 > 0) {
bonus_p8 -= self_p8->hitPenalty_p8;
self_p8->hitTimer_p8--;
if (self_p8->hitTimer_p8 <= 0) {
self_p8->hitTimer_p8 = 0;
self_p8->hitPenalty_p8 = 0.0f;
}
}
return bonus_p8;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_UpdateItemUseLogic.cpp (0x801ea2fc) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
typedef struct Vec3_p7 {
float x_p7;
float y_p7;
float z_p7;
} Vec3_p7;
typedef struct KartMovement_p7 {
unsigned char _pad00_p7[0x40];
Vec3_p7 posXYZ_p7;
Vec3_p7 prevPos_p7;
unsigned char _pad58_p7[0x88 - 0x58];
Vec3_p7 orientMatTrans_p7;
unsigned char _pad94_p7[0x324 - 0x94];
} KartMovement_p7;
struct AIItemController_p7 {
char pad_p7[0xEC];
int itemTimer_p7;
int hitTimer_p7;
};
struct AIItemOwner_p7 {
void *vtable_p7;
void *car_p7;
};
struct AIItemRender_p7 {
char pad_p7[0x23C];
int rank_p7;
int lap_p7;
};
extern "C"{
extern AIItemController_p7 *Read_U32_p7[8];
extern int g_totalLaps_p7;
AIItemRender_p7 *KartController_GetRenderObj_p7(void *);
AIItemRender_p7 *CarObject_GetRenderObj_p7(void *);
int AI_GetLapDifference_p7(void *);
unsigned char AI_CheckItemSuppression_p7(int, int, int);
unsigned char AI_HasItem_p7(void *);
void *KartDriver_GetJObjRootIfReady_p7(void *);
void Object_GetJObjPositionVec_p7(void *, Vec3_p7 *);
float AI_GetYaw_p7(void *);
int AI_GetItemType_p7(void *);
unsigned char AI_CheckTargetInRange_p7(int, Vec3_p7, Vec3_p7, float);
unsigned char AI_RollItemUseProbability_p7(int);
int GetCourseSectionType_p7(int);
void AI_UseItem_p7(void *, void *);
}
static inline void Decrement_p7(int timer_p7, int &result_p7) {
result_p7 = timer_p7;
if (timer_p7 > 0) result_p7 = timer_p7 - 1;
}
extern "C"void AI_UpdateItemUseLogic(AIItemOwner_p7 *self_p7, int kart_p7) {
AIItemController_p7 *ctrl_p7 = Read_U32_p7[kart_p7];
int rank_p7;
int laps_p7;
int difference_p7;
laps_p7 = g_totalLaps_p7 - KartController_GetRenderObj_p7(ctrl_p7)->lap_p7;
difference_p7 = AI_GetLapDifference_p7(ctrl_p7);
rank_p7 = KartController_GetRenderObj_p7(ctrl_p7)->rank_p7;
if (!AI_CheckItemSuppression_p7(kart_p7, laps_p7, difference_p7)) return;
int hitTimer_p7;
Decrement_p7(ctrl_p7->hitTimer_p7, hitTimer_p7);
ctrl_p7->hitTimer_p7 = hitTimer_p7;
if (!AI_HasItem_p7(ctrl_p7)) return;
int timer_p7;
Decrement_p7(ctrl_p7->itemTimer_p7, timer_p7);
ctrl_p7->itemTimer_p7 = timer_p7;
if (hitTimer_p7 > 0) return;
int use_p7 = 0;
AIItemRender_p7 *target_p7 = KartController_GetRenderObj_p7(ctrl_p7);
if (timer_p7 <= 0) {
use_p7 = 1;
} else {
Vec3_p7 from_p7;
Vec3_p7 to_p7;
Object_GetJObjPositionVec_p7(KartDriver_GetJObjRootIfReady_p7(KartController_GetRenderObj_p7(ctrl_p7)), &from_p7);
float yaw_p7 = AI_GetYaw_p7(ctrl_p7);
Object_GetJObjPositionVec_p7(KartDriver_GetJObjRootIfReady_p7(CarObject_GetRenderObj_p7(self_p7->car_p7)), &to_p7);
if (AI_CheckTargetInRange_p7(AI_GetItemType_p7(ctrl_p7), from_p7, to_p7, yaw_p7)) {
if (AI_RollItemUseProbability_p7(rank_p7)) {
use_p7 = 1;
target_p7 = CarObject_GetRenderObj_p7(self_p7->car_p7);
} else {
ctrl_p7->hitTimer_p7 = 120;
return;
}
}
}
if (use_p7) {
switch (GetCourseSectionType_p7(AI_GetItemType_p7(ctrl_p7))) {
case 1:
case 2:
case 3:
case 4:
AI_UseItem_p7(ctrl_p7, KartController_GetRenderObj_p7(ctrl_p7));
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
AI_UseItem_p7(ctrl_p7, target_p7);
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
typedef struct AIPairRecord_p6 {
int kartId_p6;
void *driver_p6;
void *field08_p6;
int waypoint_p6;
int nearestKart_p6;
void *nearestDriver_p6;
float distanceSquared_p6;
int catchupTimer_p6;
float catchupDistanceSq_p6;
int avoidState_p6;
int avoidTimer_p6;
int playerDistance_p6;
int inSpeedRange_p6;
float speedBonus_p6;
} AIPairRecord_p6;
typedef struct AISpeedOwner_p6 {
void *vtable_p6;
void *car_p6;
void *partnerCar_p6;
int frame_p6;
} AISpeedOwner_p6;
typedef struct AISpeedRender_p6 {
char pad_p6[0x1F8];
int state_p6;
char pad1FC_p6[0x40];
int rank_p6;
int lap_p6;
} AISpeedRender_p6;
extern void *Read_U32_p6[8];
extern AIPairRecord_p6 lbl_806793D8_p6[8];
extern int lbl_806D1920_p6;
extern int g_cupId_p6, g_roundIndex_p6, g_totalLaps_p6;
extern const float lbl_806DA3E0_p6, lbl_806DA3E4_p6;
extern void *GetEnemyParam_p6(void);
extern float GetBaseSpeedMax_p6(void *, int, int);
extern float GetBaseSpeedMin_p6(void *, int, int);
extern float *fn_801DE7B8_p6(void);
extern void KartController_SetTargetSpeed_p6(void *, float, float);
extern AISpeedRender_p6 *KartController_GetRenderObj_p6(void *);
extern AISpeedRender_p6 *CarObject_GetRenderObj_p6(void *);
extern int AI_GetLapDifference_p6(void *);
extern float AI_CalcDistanceSpeedBonus_p6(int, int, int);
extern float AI_CalcLapSpeedBonus_p6(int, int, int, int);
static inline void SetSpeed_p6(void *ctrl_p6, float max_p6, float min_p6) {
KartController_SetTargetSpeed_p6(ctrl_p6, lbl_806DA3E0_p6 * (lbl_806DA3E4_p6 * max_p6), lbl_806DA3E0_p6 * (lbl_806DA3E4_p6 * min_p6));
}
static inline void SetInitialSpeed_p6(int kart_p6) {
void *ctrl_p6 = Read_U32_p6[kart_p6];
int cup_p6 = g_cupId_p6;
int round_p6 = g_roundIndex_p6;
float max_p6 = GetBaseSpeedMax_p6(GetEnemyParam_p6(), cup_p6, round_p6);
float min_p6 = GetBaseSpeedMin_p6(GetEnemyParam_p6(), cup_p6, round_p6);
float scale_p6 = fn_801DE7B8_p6()[kart_p6];
SetSpeed_p6(ctrl_p6, max_p6 * scale_p6, min_p6 * scale_p6);
}
static inline float LapBonus_p6(void *ctrl_p6, int kart_p6) {
int rank_p6 = KartController_GetRenderObj_p6(ctrl_p6)->rank_p6;
int lap_p6 = KartController_GetRenderObj_p6(ctrl_p6)->lap_p6;
int difference_p6 = AI_GetLapDifference_p6(ctrl_p6);
return AI_CalcLapSpeedBonus_p6(kart_p6, g_totalLaps_p6 - lap_p6, difference_p6, rank_p6);
}
typedef struct Vec3_p6 {
float x_p6;
float y_p6;
float z_p6;
} Vec3_p6;
typedef struct KartMovement_p6 {
unsigned char _pad00_p6[0x40];
Vec3_p6 posXYZ_p6;
Vec3_p6 prevPos_p6;
unsigned char _pad58_p6[0x88 - 0x58];
Vec3_p6 orientMatTrans_p6;
unsigned char _pad94_p6[0x324 - 0x94];
} KartMovement_p6;
extern void *GetPlayerCarObject_p6(void);
extern float *KartDriver_GetKartRootMtx_p6(void *);
extern const Vec3_p6 lbl_803BD8A8_p6;
/* With the zero vector defined here, Update matches only with this. */
extern const float lbl_806DA3E8_p6, lbl_806DA3EC_p6, lbl_806DA3F0_p6, lbl_806DA3F4_p6;
extern void *g_pathSystem_p6;
extern int Waypoint_FindNearest_p6(void *, int, float, float, float, float);
extern float PSVECSquareDistance_p6(const Vec3_p6 *, const Vec3_p6 *);
extern int fn_801DCCE4_p6(void);
extern float fn_801DCCBC_p6( );
extern int fn_801DCC94_p6(int);
extern float fn_801DCC6C_p6(int);
static inline void UpdateRecord_p6(AIPairRecord_p6 *record_p6, AIPairRecord_p6 *base_p6, Vec3_p6 *player_p6, float pz_p6) {
if (record_p6 && record_p6->driver_p6) {
float *m_p6 = KartDriver_GetKartRootMtx_p6(record_p6->driver_p6);
float z_p6, y_p6, x_p6;
AIPairRecord_p6 *other_p6;
int i_p6;
Vec3_p6 from_p6;
x_p6 = m_p6[3]; y_p6 = m_p6[7]; z_p6 = m_p6[11];
record_p6->waypoint_p6 = Waypoint_FindNearest_p6(g_pathSystem_p6, 0, x_p6, y_p6, z_p6, lbl_806DA3E8_p6);
record_p6->nearestKart_p6 = -1;
record_p6->nearestDriver_p6 = 0;
record_p6->distanceSquared_p6 = lbl_806DA3EC_p6;
record_p6->distanceSquared_p6 *= record_p6->distanceSquared_p6;
record_p6->distanceSquared_p6 *= lbl_806DA3F0_p6;
from_p6.x_p6 = x_p6; from_p6.y_p6 = y_p6; from_p6.z_p6 = z_p6;
for (i_p6 = 0, other_p6 = base_p6; i_p6 < 8; ++i_p6, ++other_p6) {
if (record_p6 != other_p6 && other_p6->driver_p6) {
float *n_p6 = KartDriver_GetKartRootMtx_p6(other_p6->driver_p6);
Vec3_p6 to_p6;
float distance_p6;
float ny_p6 = n_p6[7];
float nz_p6 = n_p6[11];
float nx_p6 = n_p6[3];
to_p6.x_p6 = nx_p6; to_p6.y_p6 = ny_p6; to_p6.z_p6 = nz_p6;
distance_p6 = PSVECSquareDistance_p6(&to_p6, &from_p6);
if (distance_p6 < record_p6->distanceSquared_p6) {
record_p6->distanceSquared_p6 = distance_p6;
record_p6->nearestKart_p6 = i_p6;
record_p6->nearestDriver_p6 = other_p6->driver_p6;
}
}
}
{
float dz_p6 = z_p6 - pz_p6;
float dx_p6 = x_p6 - player_p6->x_p6;
*(float *)&record_p6->playerDistance_p6 = dx_p6 * dx_p6 + dz_p6 * dz_p6;
}
}
}
static inline void ClassifyRecord_p6(AIPairRecord_p6 *record_p6, float range_p6, int *count_p6, int *result_p6) {
*result_p6 = 0;
if (record_p6 && record_p6->driver_p6) {
unsigned char active_p6 = *(unsigned char *)&record_p6->inSpeedRange_p6;
float previous_p6 = record_p6->speedBonus_p6;
record_p6->speedBonus_p6 = lbl_806DA3F4_p6;
*(unsigned char *)&record_p6->inSpeedRange_p6 = 0;
if (*(float *)&record_p6->playerDistance_p6 < range_p6) {
++*count_p6;
if (!active_p6) *result_p6 = 2;
else *result_p6 = 1;
if (lbl_806DA3F4_p6 != previous_p6) *result_p6 = 2;
*(unsigned char *)&record_p6->inSpeedRange_p6 = 1;
}
}
}
static inline void ResetRecord_p6(AIPairRecord_p6 *record_p6) {
if (record_p6) {
record_p6->speedBonus_p6 = lbl_806DA3F4_p6;
*(unsigned char *)&record_p6->inSpeedRange_p6 = 0;
}
}
static inline float GetRangeSq_p6( ) { float range_p6 = fn_801DCCBC_p6( ); range_p6 *= range_p6; return range_p6; }
}
void clEnemyThinkBoxVSsvr::Update() {
AISpeedOwner_p6 *self_p6 = (AISpeedOwner_p6 *)this;
AISpeedRender_p6 *player_p6;
Vec3_p6 position_p6;
AIPairRecord_p6 *base_p6;
AIPairRecord_p6 *record_p6;
int i_p6;
float zero_p6;
float pz_p6;
base_p6 = (AIPairRecord_p6 *)lbl_806D1920_p6;
++self_p6->frame_p6;
if ((int)base_p6 < self_p6->frame_p6) self_p6->frame_p6 = (int)base_p6;
if (GetPlayerCarObject_p6()) player_p6 = CarObject_GetRenderObj_p6(GetPlayerCarObject_p6());
else player_p6 = 0;
{ struct Words_p6 { int w_p6[3]; }; *(Words_p6 *)&position_p6 = *(const Words_p6 *)&lbl_803BD8A8_p6; }
if (player_p6) {
position_p6.x_p6 = KartDriver_GetKartRootMtx_p6(player_p6)[3];
position_p6.z_p6 = KartDriver_GetKartRootMtx_p6(player_p6)[11];
position_p6.y_p6 = lbl_806DA3F4_p6;
}
base_p6 = lbl_806793D8_p6;
pz_p6 = position_p6.z_p6;
zero_p6 = lbl_806DA3F4_p6;
for (i_p6 = 0; i_p6 < 8; ++i_p6) {
record_p6 = &base_p6[i_p6];
record_p6->speedBonus_p6 = zero_p6;
UpdateRecord_p6(record_p6, base_p6, &position_p6, pz_p6);
}
{
int setting_p6 = fn_801DCCE4_p6();
if (setting_p6 >= 0) {
int states_p6[8];
int count_p6 = 0;
float range_p6 = GetRangeSq_p6( );
for (i_p6 = 0; i_p6 < 8; ++i_p6) {
record_p6 = &base_p6[i_p6];
ClassifyRecord_p6(record_p6, range_p6, &count_p6, &states_p6[i_p6]);
}
if (count_p6 > fn_801DCC94_p6(setting_p6)) {
float bonus_p6 = fn_801DCC6C_p6(setting_p6);
for (i_p6 = 0; i_p6 < 8; ++base_p6, ++i_p6) {
if (base_p6 && states_p6[i_p6] == 2) base_p6->speedBonus_p6 = bonus_p6;
}
}
} else {
for (i_p6 = 0, record_p6 = base_p6; i_p6 < 8; ++i_p6, ++record_p6) ResetRecord_p6(record_p6);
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
float v_p5[3];
float speed_p5;
float accel_p5;
int ids_p5[3];
} PathSlot_p5;
class KartAI_p5 {
public:
virtual void v8_p5();
virtual void vC_p5();
virtual void Think_p5(int kart_p5);
};
extern "C"{
extern void *Read_U32_p5[8];
extern int g_cupId_p5;
extern int g_roundIndex_p5;
extern PathSlot_p5 lbl_806792D8_p5[8];
extern const float lbl_806DA3E0_p5;
extern const float lbl_806DA3E4_p5;
void *GetEnemyParam_p5(void);
float GetKartTuningSpeedFactor_p5(void *param_p5, int cup_p5, int round_p5, int kart_p5);
unsigned char IsRaceStarted_p5(void);
void KartController_SetTargetSpeed_p5(void *kart_p5, float a_p5, float b_p5);
void KartController_TimedUpdate_p5(void *kart_p5);
int fn_801DC6FC_p5(int kart_p5);
int fn_801DC72C_p5(int kart_p5);
void fn_801E6B0C_p5(void *kart_p5, float v_p5);
void fn_801E6B38_p5(void *kart_p5, float v_p5);
void fn_801E6B64_p5(void *kart_p5, int v_p5);
void fn_801E6C10_p5(void *kart_p5, int v_p5);
}
static inline float TuningFactor_p5(int kart_p5) {
int cup_p5;
int round_p5;
round_p5 = g_roundIndex_p5;
cup_p5 = g_cupId_p5;
return GetKartTuningSpeedFactor_p5(GetEnemyParam_p5(), cup_p5, round_p5, kart_p5);
}
static inline float StartSpeed_p5(int kart_p5) {
return lbl_806DA3E0_p5 * (lbl_806DA3E4_p5 * TuningFactor_p5(kart_p5));
}
extern "C"{
unsigned char fn_801E6DD4_p5(void *);
void fn_801E6C54_p5(void *, int);
extern int g_gameMode_p5;
int *AI_GetItemList_p5(void *, int, int, int, int);
int ReplayRandCursor_Advance_p5(void *, int, int);
}
static inline int *ItemList_p5(int kart_p5) {
int mode_p5;
int *items_p5;
int round_p5;
int cup_p5;
cup_p5 = g_cupId_p5;
round_p5 = g_roundIndex_p5;
mode_p5 = g_gameMode_p5;
items_p5 = AI_GetItemList_p5(GetEnemyParam_p5(), mode_p5, cup_p5, round_p5, kart_p5);
return items_p5;
}
extern "C"{
void fn_801DC6B4_p5(int, int);
void fn_801DC740_p5(int, int);
void fn_801DC714_p5(int, int);
int fn_801E6D64_p5(void *);
float fn_801E6CFC_p5(void *);
float fn_801E6CC8_p5(void *);
unsigned char fn_801E6594_p5(void *);
void *KartController_GetRenderObj_p5(void *);
unsigned char KartMovement_CanReceiveItem_p5(void *, int);
}
static inline int ItemAt_p5(const int *items_p5, unsigned int index_p5) {
return items_p5[index_p5];
}
#define self_p5 ((KartAI_p5 *)this)
void clEnemyThinkBoxVSsvr::UpdateKart(int kart_p5) {
void *ctrl_p5 = Read_U32_p5[kart_p5];
if (!ctrl_p5) return;
fn_801DC6B4_p5(kart_p5, -1);
if (!IsRaceStarted_p5()) {
float speed_p5 = StartSpeed_p5(kart_p5);
KartController_SetTargetSpeed_p5(ctrl_p5, speed_p5, speed_p5);
} else {
self_p5->Think_p5(kart_p5);
}
fn_801DC740_p5(kart_p5, fn_801E6D64_p5(ctrl_p5));
lbl_806792D8_p5[kart_p5].speed_p5 = fn_801E6CFC_p5(ctrl_p5);
lbl_806792D8_p5[kart_p5].accel_p5 = fn_801E6CC8_p5(ctrl_p5);
KartController_TimedUpdate_p5(ctrl_p5);
int item_p5 = -1;
if (fn_801E6DD4_p5(ctrl_p5)) {
fn_801E6C54_p5(ctrl_p5, 0);
if (fn_801E6594_p5(ctrl_p5)) {
if (KartMovement_CanReceiveItem_p5(KartController_GetRenderObj_p5(ctrl_p5), 1)) {
int *items_p5 = ItemList_p5(0);
int *p_p5 = items_p5;
int count_p5 = 0;
while (*p_p5 > -1) { ++p_p5; ++count_p5; }
item_p5 = ItemAt_p5(items_p5, ReplayRandCursor_Advance_p5(items_p5, count_p5, 0));
fn_801E6C10_p5(ctrl_p5, item_p5);
}
}
}
fn_801DC714_p5(kart_p5, item_p5);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_CalcTargetSpeed_PairTracking.c (0x801e9a84) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" {
typedef struct AIPairRecord_p4 {
int kartId_p4;
void *driver_p4;
void *field08_p4;
int waypoint_p4;
int nearestKart_p4;
void *nearestDriver_p4;
float distanceSquared_p4;
int catchupTimer_p4;
float catchupDistanceSq_p4;
int avoidState_p4;
int avoidTimer_p4;
int playerDistance_p4;
int inSpeedRange_p4;
float speedBonus_p4;
} AIPairRecord_p4;
typedef struct AISpeedOwner_p4 {
void *vtable_p4;
void *car_p4;
void *partnerCar_p4;
int frame_p4;
} AISpeedOwner_p4;
typedef struct AISpeedRender_p4 {
char pad_p4[0x1F8];
int state_p4;
char pad1FC_p4[0x40];
int rank_p4;
int lap_p4;
} AISpeedRender_p4;
extern void *Read_U32_p4[8];
extern AIPairRecord_p4 lbl_806793D8_p4[8];
extern int lbl_806D1920_p4;
/* s32 (long) in the original: the int conversion of the cup and round
 * reads keeps them in their own registers without opt_propagation off. */
extern long g_cupId_p4, g_roundIndex_p4, g_totalLaps_p4;
extern const float lbl_806DA3E0_p4, lbl_806DA3E4_p4;
extern void *GetEnemyParam_p4(void);
extern float GetBaseSpeedMax_p4(void *, int, int);
extern float GetBaseSpeedMin_p4(void *, int, int);
extern float *fn_801DE7B8_p4(void);
extern void KartController_SetTargetSpeed_p4(void *, float, float);
extern AISpeedRender_p4 *KartController_GetRenderObj_p4(void *);
extern AISpeedRender_p4 *CarObject_GetRenderObj_p4(void *);
extern int AI_GetLapDifference_p4(void *);
extern float AI_CalcDistanceSpeedBonus_p4(int, int, int);
extern float AI_CalcLapSpeedBonus_p4(int, int, int, int);
static inline void SetSpeed_p4(void *ctrl_p4, float max_p4, float min_p4) {
KartController_SetTargetSpeed_p4(ctrl_p4, lbl_806DA3E0_p4 * (lbl_806DA3E4_p4 * max_p4), lbl_806DA3E0_p4 * (lbl_806DA3E4_p4 * min_p4));
}
static inline void SetInitialSpeed_p4(int kart_p4) {
void *ctrl_p4 = Read_U32_p4[kart_p4];
int cup_p4 = g_cupId_p4;
int round_p4 = g_roundIndex_p4;
float max_p4 = GetBaseSpeedMax_p4(GetEnemyParam_p4(), cup_p4, round_p4);
float min_p4 = GetBaseSpeedMin_p4(GetEnemyParam_p4(), cup_p4, round_p4);
float scale_p4 = fn_801DE7B8_p4()[kart_p4];
SetSpeed_p4(ctrl_p4, max_p4 * scale_p4, min_p4 * scale_p4);
}
static inline float LapBonus_p4(void *ctrl_p4, int kart_p4) {
int rank_p4 = KartController_GetRenderObj_p4(ctrl_p4)->rank_p4;
int lap_p4 = KartController_GetRenderObj_p4(ctrl_p4)->lap_p4;
int difference_p4 = AI_GetLapDifference_p4(ctrl_p4);
return AI_CalcLapSpeedBonus_p4(kart_p4, g_totalLaps_p4 - lap_p4, difference_p4, rank_p4);
}


static inline void PairSetSpeed_p4(void *ctrl_p4, float max_p4, float min_p4) {
KartController_SetTargetSpeed_p4(ctrl_p4, 10.0f * (1000.0f * max_p4), 10.0f * (1000.0f * min_p4));
}
extern void AI_DecideAndUseItem_PairTracking_p4(AISpeedOwner_p4 *, int);
static inline float PairLapBonus_p4(void *ctrl_p4, int kart_p4, int rank_p4, int lap_p4) {
int difference_p4 = AI_GetLapDifference_p4(ctrl_p4);
return AI_CalcLapSpeedBonus_p4(kart_p4, g_totalLaps_p4 - lap_p4, difference_p4, rank_p4);
}
static inline void Pair_p4(AISpeedOwner_p4 *self_p4, int kart_p4) {
AIPairRecord_p4 *record_p4;
void *ctrl_p4;
int i_p4;
unsigned char usePrimary_p4;
int round_p4;
int off_p4;
int cup_p4;
void *param_p4;
int drank_p4;
void **p_p4;
AISpeedRender_p4 *reference_p4;
int lap_p4;
int rank_p4;
float min_p4;
float max_p4;
float bonus_p4;
void *ictrl_p4;
int icup_p4;
int iround_p4;
if (self_p4->frame_p4 < lbl_806D1920_p4) {
float imax_p4, imin_p4, scale_p4;
off_p4 = kart_p4 * 4;
ictrl_p4 = *(void **)((char *)Read_U32_p4 + off_p4);
icup_p4 = g_cupId_p4;
iround_p4 = g_roundIndex_p4;
imax_p4 = GetBaseSpeedMax_p4(GetEnemyParam_p4(), icup_p4, iround_p4);
imin_p4 = GetBaseSpeedMin_p4(GetEnemyParam_p4(), icup_p4, iround_p4);
scale_p4 = *(float *)((char *)fn_801DE7B8_p4() + off_p4);
imax_p4 *= scale_p4;
imin_p4 *= scale_p4;
PairSetSpeed_p4(ictrl_p4, imax_p4, imin_p4);
} else {
ctrl_p4 = Read_U32_p4[kart_p4];
record_p4 = &lbl_806793D8_p4[kart_p4];
param_p4 = GetEnemyParam_p4();
cup_p4 = g_cupId_p4;
round_p4 = g_roundIndex_p4;
max_p4 = GetBaseSpeedMax_p4(param_p4, cup_p4, round_p4);
min_p4 = GetBaseSpeedMin_p4(param_p4, cup_p4, round_p4);
drank_p4 = KartController_GetRenderObj_p4(ctrl_p4)->rank_p4;
usePrimary_p4 = 1;
p_p4 = Read_U32_p4;
for (i_p4 = 0; i_p4 < 8; ++i_p4, ++p_p4) {
void *other_p4 = *p_p4;
if (other_p4 && ctrl_p4 != other_p4) {
if (KartController_GetRenderObj_p4(other_p4)->state_p4 == 6) {
if (drank_p4 < KartController_GetRenderObj_p4(ctrl_p4)->rank_p4) usePrimary_p4 = 0;
}
}
}
if (usePrimary_p4) reference_p4 = CarObject_GetRenderObj_p4(self_p4->car_p4);
else reference_p4 = CarObject_GetRenderObj_p4(self_p4->partnerCar_p4);
bonus_p4 = AI_CalcDistanceSpeedBonus_p4(kart_p4, reference_p4->rank_p4, drank_p4);
max_p4 += bonus_p4; min_p4 += bonus_p4;
rank_p4 = KartController_GetRenderObj_p4(ctrl_p4)->rank_p4;
lap_p4 = KartController_GetRenderObj_p4(ctrl_p4)->lap_p4;
bonus_p4 = PairLapBonus_p4(ctrl_p4, kart_p4, rank_p4, lap_p4);
max_p4 += bonus_p4; min_p4 += bonus_p4;
AI_DecideAndUseItem_PairTracking_p4(self_p4, kart_p4);
bonus_p4 = record_p4->speedBonus_p4;
max_p4 += bonus_p4; min_p4 += bonus_p4;
PairSetSpeed_p4(ctrl_p4, max_p4, min_p4);
}
}
}
#define self_p4 ((AISpeedOwner_p4 *)this)
void clEnemyThinkBoxVSsvr::CalcTargetSpeed(int kart_p4) {
Pair_p4(self_p4, kart_p4);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/AI_DecideAndUseItem_PairTracking.cpp (0x801e9840) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C"{
typedef struct AIPairRecord_p3 {
int kartId_p3;
void *driver_p3;
void *field08_p3;
int waypoint_p3;
int nearestKart_p3;
void *nearestDriver_p3;
float distanceSquared_p3;
int catchupTimer_p3;
float catchupDistanceSq_p3;
int avoidState_p3;
int avoidTimer_p3;
int playerDistance_p3;
int inSpeedRange_p3;
float speedBonus_p3;
} AIPairRecord_p3;
typedef struct AISpeedOwner_p3 {
void *vtable_p3;
void *car_p3;
void *partnerCar_p3;
int frame_p3;
} AISpeedOwner_p3;
typedef struct AISpeedRender_p3 {
char pad_p3[0x1F8];
int state_p3;
char pad1FC_p3[0x40];
int rank_p3;
int lap_p3;
} AISpeedRender_p3;
extern void *Read_U32_p3[8];
extern AIPairRecord_p3 lbl_806793D8_p3[8];
extern int lbl_806D1920_p3;
extern int g_cupId_p3, g_roundIndex_p3, g_totalLaps_p3;
extern const float lbl_806DA3E0_p3, lbl_806DA3E4_p3;
extern void *GetEnemyParam_p3(void);
extern float GetBaseSpeedMax_p3(void *, int, int);
extern float GetBaseSpeedMin_p3(void *, int, int);
extern float *fn_801DE7B8_p3(void);
extern void KartController_SetTargetSpeed_p3(void *, float, float);
extern AISpeedRender_p3 *KartController_GetRenderObj_p3(void *);
extern AISpeedRender_p3 *CarObject_GetRenderObj_p3(void *);
extern int AI_GetLapDifference_p3(void *);
extern float AI_CalcDistanceSpeedBonus_p3(int, int, int);
extern float AI_CalcLapSpeedBonus_p3(int, int, int, int);
static inline void SetSpeed_p3(void *ctrl_p3, float max_p3, float min_p3) {
KartController_SetTargetSpeed_p3(ctrl_p3, lbl_806DA3E0_p3 * (lbl_806DA3E4_p3 * max_p3), lbl_806DA3E0_p3 * (lbl_806DA3E4_p3 * min_p3));
}
static inline void SetInitialSpeed_p3(int kart_p3) {
void *ctrl_p3 = Read_U32_p3[kart_p3];
int cup_p3 = g_cupId_p3;
int round_p3 = g_roundIndex_p3;
float max_p3 = GetBaseSpeedMax_p3(GetEnemyParam_p3(), cup_p3, round_p3);
float min_p3 = GetBaseSpeedMin_p3(GetEnemyParam_p3(), cup_p3, round_p3);
float scale_p3 = fn_801DE7B8_p3()[kart_p3];
SetSpeed_p3(ctrl_p3, max_p3 * scale_p3, min_p3 * scale_p3);
}
static inline float LapBonus_p3(void *ctrl_p3, int kart_p3) {
int rank_p3 = KartController_GetRenderObj_p3(ctrl_p3)->rank_p3;
int lap_p3 = KartController_GetRenderObj_p3(ctrl_p3)->lap_p3;
int difference_p3 = AI_GetLapDifference_p3(ctrl_p3);
return AI_CalcLapSpeedBonus_p3(kart_p3, g_totalLaps_p3 - lap_p3, difference_p3, rank_p3);
}
typedef struct Vec3_p3 {
float x_p3;
float y_p3;
float z_p3;
} Vec3_p3;
typedef struct KartMovement_p3 {
unsigned char _pad00_p3[0x40];
Vec3_p3 posXYZ_p3;
Vec3_p3 prevPos_p3;
unsigned char _pad58_p3[0x88 - 0x58];
Vec3_p3 orientMatTrans_p3;
unsigned char _pad94_p3[0x324 - 0x94];
} KartMovement_p3;
typedef struct PairItemController_p3 { char pad_p3[0xEC]; int itemTimer_p3, hitTimer_p3; } PairItemController_p3;
typedef struct PairItemRender_p3 { char pad_p3[0x248]; int kartId_p3; } PairItemRender_p3;
extern unsigned char AI_HasItem_p3(void *);
extern unsigned char AI_CheckItemSuppression_p3(int, int, int);
extern void *KartDriver_GetJObjRootIfReady_p3(void *);
extern void Object_GetJObjPositionVec_p3(void *, Vec3_p3 *);
extern float AI_GetYaw_p3(void *);
extern int AI_GetItemType_p3(void *);
extern unsigned char AI_CheckTargetInRange_p3(int, Vec3_p3, Vec3_p3, float);
extern unsigned char AI_RollItemUseProbability_p3(int);
extern void fn_801DC6B4_p3(int, int);
extern void fn_801DC6E4_p3(int, int);
extern int GetCourseSectionType_p3(int);
extern void AI_UseItem_p3(void *, void *);
static inline void Decrement_p3(int timer_p3, int &result_p3) {
result_p3 = timer_p3;
if (timer_p3 > 0) result_p3 = timer_p3 - 1;
}
void AI_DecideAndUseItem_PairTracking(AISpeedOwner_p3 *self_p3, int kart_p3) {
PairItemController_p3 *ctrl_p3 = (PairItemController_p3 *)Read_U32_p3[kart_p3];
AIPairRecord_p3 *record_p3 = &lbl_806793D8_p3[kart_p3];
int decisionValue_p3;
Decrement_p3(ctrl_p3->hitTimer_p3, decisionValue_p3);
ctrl_p3->hitTimer_p3 = decisionValue_p3;
if (AI_HasItem_p3(ctrl_p3)) {
int timer_p3;
Decrement_p3(ctrl_p3->itemTimer_p3, timer_p3);
ctrl_p3->itemTimer_p3 = timer_p3;
if (decisionValue_p3 <= 0) {
int laps_p3 = g_totalLaps_p3 - KartController_GetRenderObj_p3(ctrl_p3)->lap_p3;
int use_p3;
int difference_p3 = AI_GetLapDifference_p3(ctrl_p3);
void *target_p3;
decisionValue_p3 = KartController_GetRenderObj_p3(ctrl_p3)->rank_p3;
use_p3 = 0;
target_p3 = KartController_GetRenderObj_p3(ctrl_p3);
if (AI_CheckItemSuppression_p3(kart_p3, laps_p3, difference_p3)) {
if (timer_p3 <= 0) use_p3 = 1;
else if (record_p3->nearestDriver_p3) {
Vec3_p3 from_p3, to_p3;
float yaw_p3;
Object_GetJObjPositionVec_p3(KartDriver_GetJObjRootIfReady_p3(KartController_GetRenderObj_p3(ctrl_p3)), &from_p3);
yaw_p3 = AI_GetYaw_p3(ctrl_p3);
Object_GetJObjPositionVec_p3(KartDriver_GetJObjRootIfReady_p3(record_p3->nearestDriver_p3), &to_p3);
if (AI_CheckTargetInRange_p3(AI_GetItemType_p3(ctrl_p3), from_p3, to_p3, yaw_p3)) {
if (AI_RollItemUseProbability_p3(decisionValue_p3)) { use_p3 = 1; target_p3 = record_p3->nearestDriver_p3; }
else { ctrl_p3->hitTimer_p3 = 120; return; }
}
}
}
if (use_p3) {
fn_801DC6B4_p3(kart_p3, 1);
switch (GetCourseSectionType_p3(AI_GetItemType_p3(ctrl_p3))) {
case 1: case 2: case 3: case 4:
AI_UseItem_p3(ctrl_p3, KartController_GetRenderObj_p3(ctrl_p3));
fn_801DC6E4_p3(kart_p3, ((PairItemRender_p3 *)KartController_GetRenderObj_p3(ctrl_p3))->kartId_p3);
return;
case 5: case 6: case 7: break;
case 9: break;
default: break;
}
AI_UseItem_p3(ctrl_p3, target_p3);
fn_801DC6E4_p3(kart_p3, ((PairItemRender_p3 *)target_p3)->kartId_p3);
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
typedef struct AIPairRecord_p2 {
int kartId_p2;
void *driver_p2;
void *field08_p2;
int waypoint_p2;
int nearestKart_p2;
void *nearestDriver_p2;
float distanceSquared_p2;
int catchupTimer_p2;
float catchupDistanceSq_p2;
int avoidState_p2;
int avoidTimer_p2;
int playerDistance_p2;
int inSpeedRange_p2;
float speedBonus_p2;
} AIPairRecord_p2;
typedef struct Vec3_p2 {
float x_p2;
float y_p2;
float z_p2;
} Vec3_p2;
typedef struct KartMovement_p2 {
unsigned char _pad00_p2[0x40];
Vec3_p2 posXYZ_p2;
Vec3_p2 prevPos_p2;
unsigned char _pad58_p2[0x88 - 0x58];
Vec3_p2 orientMatTrans_p2;
unsigned char _pad94_p2[0x324 - 0x94];
} KartMovement_p2;
typedef struct AISystemState_p2 {
void *vtable_p2;
void *car_p2;
int field08_p2;
int frame_p2;
} AISystemState_p2;
typedef Vec3_p2 AIVec_p2;
extern AIPairRecord_p2 lbl_806793D8_p2[8];
extern int lbl_806D1920_p2;
extern void *g_pathSystem_p2;
extern const float lbl_806DA3E8_p2;
extern const float lbl_806DA3EC_p2;
extern const float lbl_806DA3F0_p2;
extern float *KartDriver_GetKartRootMtx_p2(void *);
extern int Waypoint_FindNearest_p2(void *, int, float, float, float, float);
extern float PSVECSquareDistance_p2(const AIVec_p2 *, const AIVec_p2 *);
static inline void FindNearestKart_p2(AIPairRecord_p2 *record_p2, AIPairRecord_p2 *base_p2, const AIVec_p2 *pos_p2, AIVec_p2 *p_p2) {
AIPairRecord_p2 *other_p2;
int j_p2;
float *m_p2;
j_p2 = 0;
record_p2->nearestKart_p2 = -1;
record_p2->nearestDriver_p2 = (void *)j_p2;
record_p2->distanceSquared_p2 = lbl_806DA3EC_p2;
record_p2->distanceSquared_p2 *= record_p2->distanceSquared_p2;
record_p2->distanceSquared_p2 *= lbl_806DA3F0_p2;
other_p2 = base_p2;
for (; j_p2 < 8; ++j_p2, ++other_p2) {
if (record_p2 != other_p2 && other_p2->driver_p2) {
float d_p2;
float px_p2, py_p2, pz_p2;
m_p2 = KartDriver_GetKartRootMtx_p2(other_p2->driver_p2);
px_p2 = m_p2[3]; py_p2 = m_p2[7]; pz_p2 = m_p2[11];
p_p2->x_p2 = px_p2; p_p2->y_p2 = py_p2; p_p2->z_p2 = pz_p2;
d_p2 = PSVECSquareDistance_p2(p_p2, pos_p2);
if (d_p2 < record_p2->distanceSquared_p2) {
record_p2->distanceSquared_p2 = d_p2;
record_p2->nearestKart_p2 = j_p2;
record_p2->nearestDriver_p2 = other_p2->driver_p2;
}
}
}
}
}
#define self_p2 ((AISystemState_p2 *)this)
void clEnemyThinkBoxVScli::Update() {
AIPairRecord_p2 *record_p2;
AIPairRecord_p2 *base_p2;
int i_p2;
AIVec_p2 p_p2;
AIVec_p2 pos_p2;
base_p2 = (AIPairRecord_p2 *)lbl_806D1920_p2;
self_p2->frame_p2++;
if ((int)base_p2 < self_p2->frame_p2) self_p2->frame_p2 = (int)base_p2;
base_p2 = lbl_806793D8_p2;
for (i_p2 = 0; i_p2 < 8; ++i_p2) {
record_p2 = &base_p2[i_p2];
if (record_p2 && record_p2->driver_p2) {
float *m_p2 = KartDriver_GetKartRootMtx_p2(record_p2->driver_p2);
float x_p2 = m_p2[3];
float y_p2 = m_p2[7];
float z_p2 = m_p2[11];
record_p2->waypoint_p2 = Waypoint_FindNearest_p2(g_pathSystem_p2, 0, x_p2, y_p2, z_p2, lbl_806DA3E8_p2);
pos_p2.x_p2 = x_p2; pos_p2.y_p2 = y_p2; pos_p2.z_p2 = z_p2;
FindNearestKart_p2(record_p2, base_p2, &pos_p2, &p_p2);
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
typedef struct PathSlot_p1 {
float v_p1[3];
float speed_p1;
float accel_p1;
int ids_p1[3];
} PathSlot_p1;
class KartAI_p1 {
public:
virtual void v8_p1();
virtual void vC_p1();
virtual void Think_p1(int kart_p1);
};
extern "C"{
extern void *Read_U32_p1[8];
extern int g_cupId_p1;
extern int g_roundIndex_p1;
extern PathSlot_p1 lbl_806792D8_p1[8];
extern const float lbl_806DA3E0_p1;
extern const float lbl_806DA3E4_p1;
void *GetEnemyParam_p1(void);
float GetKartTuningSpeedFactor_p1(void *param_p1, int cup_p1, int round_p1, int kart_p1);
unsigned char IsRaceStarted_p1(void);
void KartController_SetTargetSpeed_p1(void *kart_p1, float a_p1, float b_p1);
void KartController_TimedUpdate_p1(void *kart_p1);
int fn_801DC6FC_p1(int kart_p1);
int fn_801DC72C_p1(int kart_p1);
void fn_801E6B0C_p1(void *kart_p1, float v_p1);
void fn_801E6B38_p1(void *kart_p1, float v_p1);
void fn_801E6B64_p1(void *kart_p1, int v_p1);
void fn_801E6C10_p1(void *kart_p1, int v_p1);
}
static inline float TuningFactor_p1(int kart_p1) {
int cup_p1;
int round_p1;
round_p1 = g_roundIndex_p1;
cup_p1 = g_cupId_p1;
return GetKartTuningSpeedFactor_p1(GetEnemyParam_p1(), cup_p1, round_p1, kart_p1);
}
static inline float StartSpeed_p1(int kart_p1) {
return lbl_806DA3E0_p1 * (lbl_806DA3E4_p1 * TuningFactor_p1(kart_p1));
}
#define self_p1 ((KartAI_p1 *)this)
void clEnemyThinkBoxVScli::UpdateKart(int kart_p1) {
void *ctrl_p1 = Read_U32_p1[kart_p1];
int target_p1;
if (ctrl_p1 == 0) {
return;
}
if (!IsRaceStarted_p1()) {
float speed_p1 = StartSpeed_p1(kart_p1);
KartController_SetTargetSpeed_p1(ctrl_p1, speed_p1, speed_p1);
} else {
self_p1->Think_p1(kart_p1);
}
fn_801E6B64_p1(ctrl_p1, fn_801DC72C_p1(kart_p1));
fn_801E6B38_p1(ctrl_p1, lbl_806792D8_p1[kart_p1].speed_p1);
fn_801E6B0C_p1(ctrl_p1, lbl_806792D8_p1[kart_p1].accel_p1);
KartController_TimedUpdate_p1(ctrl_p1);
target_p1 = fn_801DC6FC_p1(kart_p1);
if (target_p1 != -1) {
fn_801E6C10_p1(ctrl_p1, target_p1);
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
typedef struct AIPairRecord_p0 {
int kartId_p0;
void *driver_p0;
void *field08_p0;
int waypoint_p0;
int nearestKart_p0;
void *nearestDriver_p0;
float distanceSquared_p0;
int catchupTimer_p0;
float catchupDistanceSq_p0;
int avoidState_p0;
int avoidTimer_p0;
int playerDistance_p0;
int inSpeedRange_p0;
float speedBonus_p0;
} AIPairRecord_p0;
typedef struct AISpeedOwner_p0 {
void *vtable_p0;
void *car_p0;
void *partnerCar_p0;
int frame_p0;
} AISpeedOwner_p0;
typedef struct AISpeedRender_p0 {
char pad_p0[0x1F8];
int state_p0;
char pad1FC_p0[0x40];
int rank_p0;
int lap_p0;
} AISpeedRender_p0;
extern void *Read_U32_p0[8];
extern AIPairRecord_p0 lbl_806793D8_p0[8];
extern int lbl_806D1920_p0;
extern int g_cupId_p0, g_roundIndex_p0, g_totalLaps_p0;
extern const float lbl_806DA3E0_p0, lbl_806DA3E4_p0;
extern void *GetEnemyParam_p0(void);
extern float GetBaseSpeedMax_p0(void *, int, int);
extern float GetBaseSpeedMin_p0(void *, int, int);
extern float *fn_801DE7B8_p0(void);
extern void KartController_SetTargetSpeed_p0(void *, float, float);
extern AISpeedRender_p0 *KartController_GetRenderObj_p0(void *);
extern AISpeedRender_p0 *CarObject_GetRenderObj_p0(void *);
extern int AI_GetLapDifference_p0(void *);
extern float AI_CalcDistanceSpeedBonus_p0(int, int, int);
extern float AI_CalcLapSpeedBonus_p0(int, int, int, int);
static inline void SetSpeed_p0(void *ctrl_p0, float max_p0, float min_p0) {
KartController_SetTargetSpeed_p0(ctrl_p0, lbl_806DA3E0_p0 * (lbl_806DA3E4_p0 * max_p0), lbl_806DA3E0_p0 * (lbl_806DA3E4_p0 * min_p0));
}
static inline void SetInitialSpeed_p0(int kart_p0) {
void *ctrl_p0 = Read_U32_p0[kart_p0];
int cup_p0 = g_cupId_p0;
int round_p0 = g_roundIndex_p0;
float max_p0 = GetBaseSpeedMax_p0(GetEnemyParam_p0(), cup_p0, round_p0);
float min_p0 = GetBaseSpeedMin_p0(GetEnemyParam_p0(), cup_p0, round_p0);
float scale_p0 = fn_801DE7B8_p0()[kart_p0];
SetSpeed_p0(ctrl_p0, max_p0 * scale_p0, min_p0 * scale_p0);
}
static inline float LapBonus_p0(void *ctrl_p0, int kart_p0) {
int rank_p0 = KartController_GetRenderObj_p0(ctrl_p0)->rank_p0;
int lap_p0 = KartController_GetRenderObj_p0(ctrl_p0)->lap_p0;
int difference_p0 = AI_GetLapDifference_p0(ctrl_p0);
return AI_CalcLapSpeedBonus_p0(kart_p0, g_totalLaps_p0 - lap_p0, difference_p0, rank_p0);
}


extern int fn_801DC69C_p0(int);
extern int fn_801DC6CC_p0(int);
extern void *GetKartSlotKartVariant_p0(int);
extern void AI_UseItem_p0(void *, void *);
static inline void VSSetSpeed_p0(void *ctrl_p0, float max_p0, float min_p0) {
KartController_SetTargetSpeed_p0(ctrl_p0, 10.0f * (1000.0f * max_p0), 10.0f * (1000.0f * min_p0));
}
static inline void Speed_p0(AISpeedOwner_p0 *self_p0, int kart_p0) {
int round_p0;
float min_p0;
AIPairRecord_p0 *record_p0;
void *param_p0;
float bonus_p0;
void *ctrl_p0;
int off_p0;
int lap_p0;
int rank_p0;
float max_p0;
int cup_p0;
int rank1_p0;
void *ictrl_p0;
int icup_p0;
int iround_p0;
if (self_p0->frame_p0 < lbl_806D1920_p0) {
float imax_p0, imin_p0, scale_p0;
off_p0 = kart_p0 * 4;
ictrl_p0 = *(void **)((char *)Read_U32_p0 + off_p0);
icup_p0 = g_cupId_p0;
iround_p0 = g_roundIndex_p0;
imax_p0 = GetBaseSpeedMax_p0(GetEnemyParam_p0(), icup_p0, iround_p0);
imin_p0 = GetBaseSpeedMin_p0(GetEnemyParam_p0(), icup_p0, iround_p0);
scale_p0 = *(float *)((char *)fn_801DE7B8_p0() + off_p0);
imax_p0 *= scale_p0;
imin_p0 *= scale_p0;
VSSetSpeed_p0(ictrl_p0, imax_p0, imin_p0);
} else {
ctrl_p0 = Read_U32_p0[kart_p0];
record_p0 = &lbl_806793D8_p0[kart_p0];
param_p0 = GetEnemyParam_p0();
max_p0 = GetBaseSpeedMax_p0(param_p0, cup_p0 = g_cupId_p0, round_p0 = g_roundIndex_p0);
min_p0 = GetBaseSpeedMin_p0(param_p0, cup_p0, round_p0);
{ rank1_p0 = KartController_GetRenderObj_p0(ctrl_p0)->rank_p0;
bonus_p0 = AI_CalcDistanceSpeedBonus_p0(kart_p0, CarObject_GetRenderObj_p0(self_p0->car_p0)->rank_p0, rank1_p0); }
max_p0 += bonus_p0; min_p0 += bonus_p0;
rank_p0 = KartController_GetRenderObj_p0(ctrl_p0)->rank_p0;
lap_p0 = KartController_GetRenderObj_p0(ctrl_p0)->lap_p0;
bonus_p0 = AI_CalcLapSpeedBonus_p0(kart_p0, g_totalLaps_p0 - lap_p0, AI_GetLapDifference_p0(ctrl_p0), rank_p0);
max_p0 += bonus_p0; min_p0 += bonus_p0;
if (fn_801DC69C_p0(kart_p0) != -1) {
AI_UseItem_p0(Read_U32_p0[kart_p0], GetKartSlotKartVariant_p0(fn_801DC6CC_p0(kart_p0)));
}
bonus_p0 = record_p0->speedBonus_p0;
max_p0 += bonus_p0; min_p0 += bonus_p0;
KartController_SetTargetSpeed_p0(ctrl_p0, 10.0f * (1000.0f * max_p0), 10.0f * (1000.0f * min_p0));
}
}
}
#define self_p0 ((AISpeedOwner_p0 *)this)
void clEnemyThinkBoxVScli::CalcTargetSpeed(int kart_p0) {
Speed_p0(self_p0, kart_p0);
}
#pragma opt_propagation reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


#pragma cplusplus on
extern "C" const Vec3_p6 lbl_803BD8A8_p6 = {0.0f, 0.0f, 0.0f};
#pragma cplusplus reset
