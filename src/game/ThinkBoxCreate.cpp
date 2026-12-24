/*
 * 0x801E93AC..0x801EC404: the enemy (CPU kart) think boxes. One TU: the
 * three race kinds derive from clEnemyThinkBoxInterface and the unit emits
 * their tables and RTTI. -inline deferred, so the parts are in reverse
 * address order. The parts are the old units (tools/merge_tus.py); their
 * part suffixes are gone and each extern has one prototype. The members
 * and the C helpers (AI_CalcItemSpeedBonus, AI_UpdateItemUseLogic,
 * AI_DecideAndUseItem_PairTracking, RankingMgr_UpdatePositions) take the
 * think box classes below; the sizes follow from ThinkBox_Create's new
 * (GrandPrix 0x30, the others 0x14).
 */
#include "game/types/clCarObject.h"
#include "game/GameIds.h"
#include "game/KartItem.h"
class clEnemyThinkBoxInterface {
public:
    clEnemyThinkBoxInterface();
    virtual void Update() = 0;
    virtual void UpdateKart(int kart) = 0;
    virtual void CalcTargetSpeed(int kart) = 0;
    clCarObject *car;         /* the human player's car ranked last (RankingMgr_UpdatePositions) */
    clCarObject *partnerCar;  /* and the one ranked first */
    int frame, characterCount;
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
    int followDistance;      /* a tenth of the path, in waypoints */
    unsigned char useBoost;  /* Update: a kart is behind the player */
    unsigned char useBrake;  /* Update: a kart is ahead */
    int boostTimer;          /* AI_CalcItemSpeedBonus: bonk penalty frames left */
    float boostPenalty;
    int hitTimer;            /* hit penalty frames left */
    float hitPenalty;
    int selectedKart;
};
/* 19 TUs merged by tools/merge_tus.py, .text 0x801e93ac..0x801ec404.
 * Each section is the preprocessed original TU with its names suffixed _pN
 * (tools/extab_user_renames.json maps the symbols back). */
/* ==== game/fn_801EC3DC.c (0x801ec3dc) ==== */
#pragma cplusplus off
#include "game/types/c_region.h"
#include "game/types/KartTuningEntry.h"
C_REGION_BEGIN
typedef int s32;
s32 EnemyParam_GetStartPhaseSeconds();
int g_pseudoRandomCounter;
void *g_aiCollisionMgr;
void *g_pathSystem;
int g_aiStartPhaseFrames;
#include "game/ThinkBoxSinit.h"
__declspec(section ".ctors") static void (*const s_fn_801EC3DC_ctor)(void) = __sinit_ThinkBoxCreate_cpp;
C_REGION_END
#pragma cplusplus reset

/* ==== game/ThinkBoxCreate.cpp (0x801ebf48) ==== */
#include "game/types/size_t.h"
#include "game/types/AIPairRecord.h"
#include "game/types/AIItemSlot.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
void *operator new(size_t);
void operator delete(void *) throw();
extern "C"{
extern int g_gameMode;
extern unsigned char g_isCommHost;
AIItemSlot g_aiItemSlots[8];
AIPairRecord g_aiPairRecords[8];
void *Read_U32[8];
#include "game/clGame.h"
int Path_GetTotalCount(void *);
void AIItemSlot_ResetAll();
#include "game/MemoryManager_Alloc.h"
}
inline clEnemyThinkBoxInterface::clEnemyThinkBoxInterface() {
    car = 0;
    partnerCar = 0;
    frame = 0;
    characterCount = 0;
    for (int i = 0; i < 8; ++i)
        if (GetKartSlotCharId(i) == 6) ++characterCount;
}
inline clEnemyThinkBoxGrandPrix::clEnemyThinkBoxGrandPrix() {
    followDistance = Path_GetTotalCount(g_pathSystem) / 10;
    useBoost = 0;
    useBrake = 0;
    boostTimer = 0;
    boostPenalty = 0.0f;
    hitTimer = 0;
    hitPenalty = 0.0f;
    selectedKart = -1;
    for (int i = 0; i < 8; ++i) {
        KartDriver *driver = (KartDriver *)g_aiPairRecords[i].driver;
        if (driver && driver->slot >= 0 && driver->slot <= 3) {
            selectedKart = i;
            break;
        }
    }
}
inline clEnemyThinkBoxVSsvr::clEnemyThinkBoxVSsvr() { AIItemSlot_ResetAll(); }
inline clEnemyThinkBoxVScli::clEnemyThinkBoxVScli() { AIItemSlot_ResetAll(); }
extern "C" clEnemyThinkBoxInterface *ThinkBox_Create() {
    if (g_gameMode == GAMEMODE_GP) return new clEnemyThinkBoxGrandPrix;
    if (g_isCommHost) {
        if (g_gameMode == GAMEMODE_VS) return new clEnemyThinkBoxVSsvr;
        return new clEnemyThinkBoxGrandPrix;
    }
    return new clEnemyThinkBoxVScli;
}

/* ==== game/AI_SystemInit.cpp (0x801ebc8c) ==== */
#pragma use_lmw_stmw on
void *operator new(size_t);
void operator delete(void *) throw();
#include "game/types/EnemyKartParts.h"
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
struct AIItem {
    virtual ~AIItem();
    char opaque[0x28];
    AIItem(KartDriver *, TornadoEffect *, int, int);
};
#include "game/AIOwn.h"
struct AIKart : AIResponder, AIWarpResponder {
    AIOwn<KartDriver> driver;
    AIOwn<TornadoEffect> tornado;
    AIOwn<KartAudioChannel> audio;
    AIOwn<CollisionObject> extra;
    AIOwn<clEnemyRunInterface> run;
    AIOwn<AIItem> item;
    AIOwn<SteerMgr> steering;
    AIOwn<DriveBehavior> aux;
    AIPosition position;
    AIPosition previous;
    float matrix[12];
    void *path;
    int pathId, kartId, characterId, arg7;
    float maxSpeed, minSpeed;
    unsigned char flag94;
    /* 0x98..0xF0: clEnemyThink's names (clEnemyThink.cpp, the same class) */
    int restoreTimer, restoreItem, cooldown;
    float fa4;
    int category;
    int timer52, timer1B, timer23, timer1D, timer1C;
    int timer1A, timer22, timer55, timer75, speedTimer;
    int timer26, timer99, timer9A, timer8C, timer9B, timer9D;
    int itemTimer, hitTimer; /* count down each frame in the item-use logic */
    AIKart(int, int, int, int);
};
extern "C"{
extern int g_gameMode, g_roundIndex, g_cupId, g_pseudoRandomCounter;
extern void *g_pathSystem, *g_aiCollisionMgr;
void *GetEnemyParam();
void *clEnemyParam4Player_Get();
void *PathFollower_EnsureGlobalAlloc();
void PathFollower_EnsureAuxAlloc();
void EnemyItemTable_GetAux();
void EnemyParam_GetAux();
int AI_GetPathId(AIKart *);
KartDriver *KartController_GetRenderObj(void *);
#include "game/clEnemyParam.h"
void AI_SetAvoidance(AIKart *, unsigned char);
void AI_PickRunChance(AIKart *);
KartDriver *CarObjects_FindByEventType(int, int *);
}
#include "game/types/AISystem.h"
static inline void ResetRecord(AIPairRecord *p) {
    p->kartId = -1;
    p->driver = 0;
    p->rankDifference = 0;
    p->waypoint = 0;
    p->catchupTimer = 0;
    p->catchupDistanceSq = 0.0f;
    p->nearestKart = -1;
    p->nearestDriver = 0;
    p->distanceSquared = 0.0f;
    p->avoidState = 0;
    p->avoidTimer = -1;
}
static inline KartTuningEntry *GetSlotTuning(int i) {
    int cup;
    int round = g_roundIndex;
    cup = g_cupId;
    return GetKartTuningEntry(GetEnemyParam(), cup, round, i);
}
static inline void InitializeSlot(int i, int flag) {
    ProcessSystemTick(0);
    Read_U32[i] = 0;
    int driver = RaceSlot_GetDriverId(i);
    if (driver == 6) {
        int character = GetKartSlotCharId(i);
        if (g_pathSystem && !Read_U32[i]) {
            AIKart *ctrl = new AIKart(character, i, flag, i);
            Read_U32[i] = ctrl;
            g_aiPairRecords[i].kartId = AI_GetPathId(ctrl);
            g_aiPairRecords[i].driver = KartController_GetRenderObj(ctrl);
            if (g_gameMode == GAMEMODE_GP) {
                KartTuningEntry *tuning = GetSlotTuning(i);
                if (tuning->avoidMode == 1)
                    AI_SetAvoidance(ctrl, 0);
                else
                    AI_SetAvoidance(ctrl, 1);
            } else
                AI_SetAvoidance(ctrl, 0);
            AI_PickRunChance(ctrl);
        }
    } else if (driver >= 0 && driver <= 3) {
        g_aiPairRecords[i].driver = CarObjects_FindByEventType(driver, &g_aiPairRecords[i].kartId);
    }
    g_aiPairRecords[i].avoidState = 0;
    g_aiPairRecords[i].avoidTimer = -1;
}
AISystem::AISystem(PathManager *path, clObjCollChecker *coll, int flag) {
    g_pseudoRandomCounter = 0;
    g_pathSystem = path;
    for (int i = 0; i < 8; ++i) ResetRecord(&g_aiPairRecords[i]);
    if (g_gameMode != GAMEMODE_TA) {
        g_aiCollisionMgr = coll;
        GetEnemyParam();
        clEnemyParam4Player_Get();
        PathFollower_EnsureGlobalAlloc();
        PathFollower_EnsureAuxAlloc();
        EnemyItemTable_GetAux();
        EnemyParam_GetAux();
        for (int i = 0; i < 8; ++i) InitializeSlot(i, flag);
        box.reset(ThinkBox_Create());
    } else {
        g_aiCollisionMgr = 0;
        box.reset();
    }
}
#pragma use_lmw_stmw reset

/* ==== game/AI_SystemDtor.cpp (0x801ebaf4) ==== */
#pragma use_lmw_stmw on
class AIOwnedController {
public:
    virtual void v8();
    virtual ~AIOwnedController();
};
extern "C" {
void EnemyParam_ReleaseAux();
void EnemyItemTable_ReleaseAux();
void PathFollower_ReleaseAuxAlloc();
void PathFollower_ReleaseGlobalAlloc();
void clEnemyParam4Player_Release();
void clEnemyParam_Release();
#include "game/EnemyItemTable.h"
}

#pragma opt_propagation off
/* fakematch (permuter): propagation off, the 0 held in a local and both
 * loops stepped by byte offset. natural: indexed loops over Read_U32 and
 * g_aiPairRecords with propagation on; that swaps the registers of the 0 and
 * -1 constants in the unrolled record reset.
 * Tried 12-24 with propagation on: the indexed loops give the target's code
 * for both loops, controller loop included; what is left is exactly that
 * swap (`li r4, -1; li r3, 0` for the target's `li r4, 0; li r3, -1`, 36
 * lines of stores follow). It does not depend on the first loop's zero, on
 * NULL for the pointers, on an inline around either loop, on a setter
 * taking (-1, 0) as arguments, or on the loop's shape (shared index,
 * unsigned, a pointer stepped beside the index). The constructor's copy of
 * the same reset (ResetRecord above) matches as written. Tried 12-24
 * (lane 3): writing driver before kartId gives the target's registers, and
 * then only the driver store sits one slot early in each of the four
 * unrolled records (8 lines); a `KartDriver *empty` local, a chained
 * `= 0`, a default argument for the -1, a reference parameter or the
 * constructor's ResetRecord give the swap back. */
static inline void ResetRecordSlot(AIPairRecord *p)
{
    KartDriver *empty = 0;
    p->kartId = -1;
    p->driver = empty;
    p->rankDifference = 0;
    p->waypoint = 0;
    p->catchupTimer = 0;
    p->catchupDistanceSq = 0.0f;
    p->nearestKart = -1;
    p->nearestDriver = 0;
    p->distanceSquared = 0.0f;
    p->avoidState = 0;
    p->avoidTimer = -1;
}

AISystem::~AISystem()
{
    int offset = 7 * sizeof(Read_U32[0]);
    for (int i = 7; i >= 0; --i, offset -= (int)sizeof(Read_U32[0])) {
        AIOwnedController **slot = (AIOwnedController **)((char *)&Read_U32 + offset);
        if (*slot) {
            delete *slot;
            *slot = 0;
        }
    }
    for (unsigned int offset = 0; offset < sizeof(g_aiPairRecords); offset += sizeof(AIPairRecord)) {
        ResetRecordSlot((AIPairRecord *)((char *)&g_aiPairRecords + offset));
    }
    EnemyParam_ReleaseAux();
    EnemyItemTable_ReleaseAux();
    PathFollower_ReleaseAuxAlloc();
    PathFollower_ReleaseGlobalAlloc();
    clEnemyParam4Player_Release();
    clEnemyParam_Release();
    EnemyItemTable_Release();
    g_aiCollisionMgr = 0;
    g_pathSystem = 0;
}
#pragma opt_propagation reset
#pragma use_lmw_stmw reset

/* ==== game/RankingMgr_UpdatePositions.cpp (0x801eb99c) ==== */
#pragma use_lmw_stmw on
extern "C"{
extern int g_cupId, g_roundIndex, g_totalLaps;
extern float GetBaseSpeedMin(void *, int, int);
extern float GetBaseSpeedMax(void *, int, int);
extern float *EnemyParam_GetKartSpeedScales(void);
extern void KartController_SetTargetSpeed(void *, float, float);
extern KartDriver *KartController_GetRenderObj(void *);
extern int AI_GetLapDifference(void *);
extern float AI_CalcDistanceSpeedBonus(int, int, int);
extern float AI_CalcLapSpeedBonus(int, int, int, int);
static inline void SetSpeed(void *ctrl, float min, float max) {
    KartController_SetTargetSpeed(ctrl, 10.0f * (1000.0f * min), 10.0f * (1000.0f * max));
}
static inline void SetInitialSpeed(int kart) {
    void *ctrl = Read_U32[kart];
    int cup = g_cupId;
    int round = g_roundIndex;
    float min = GetBaseSpeedMin(GetEnemyParam(), cup, round);
    float max = GetBaseSpeedMax(GetEnemyParam(), cup, round);
    float scale = EnemyParam_GetKartSpeedScales()[kart];
    SetSpeed(ctrl, min * scale, max * scale);
}
static inline float LapBonus(void *ctrl, int kart) {
    int rank = KartController_GetRenderObj(ctrl)->rank;
    int lap = KartController_GetRenderObj(ctrl)->lap;
    int difference = AI_GetLapDifference(ctrl);
    return AI_CalcLapSpeedBonus(kart, g_totalLaps - lap, difference, rank);
}
}
extern "C"{
clCarObject *GetPlayerCarBySlot(int);
void AIItemSlot_UpdateAll();
int AI_GetCollidedObject(void *);
}
extern "C"{
static inline clCarObject *FindLast() {
    clCarObject *last = 0;
    int worst = 0;
    for (int i = 0; i < 4; ++i) {
        clCarObject *car = GetPlayerCarBySlot(i);
        if (car) {
            int rank = car->GetDriver()->rank;
            if (worst < rank || last == 0) {
                worst = rank;
                last = car;
            }
        }
    }
    return last;
}
static inline clCarObject *FindFirst() {
    clCarObject *first = 0;
    int best = 8;
    for (int i = 0; i < 4; ++i) {
        clCarObject *car = GetPlayerCarBySlot(i);
        if (car) {
            int rank = car->GetDriver()->rank;
            if (rank < best || first == 0) {
                best = rank;
                first = car;
            }
        }
    }
    return first;
}
static inline void Notify(void *ctrl) {
    void *coll = g_aiCollisionMgr;
    if (coll) ((clObjCollChecker *)coll)->Add((CollisionObject *)AI_GetCollidedObject(ctrl), 0);
}
static inline void UpdateKart(AISystem *self, int i) {
    void *ctrl = Read_U32[i];
    if (ctrl) {
        self->box->UpdateKart(i);
        Notify(ctrl);
    }
}
static inline void UpdateAll(AISystem *self) {
    for (int i = 0; i < 8; ++i) UpdateKart(self, i);
}
static inline clEnemyThinkBoxInterface *GetThinkBox(AISystem *self) {
    return self->box.get();
}
void RankingMgr_UpdatePositions(AISystem *self) {
    if (g_gameMode == GAMEMODE_TA) return;
    if (IsRaceStarted()) {
        clEnemyThinkBoxInterface *box = GetThinkBox(self);
        box->car = FindLast();
        box->partnerCar = FindFirst();
        self->box->Update();
        AIItemSlot_UpdateAll();
    }
    UpdateAll(self);
}
}
#pragma use_lmw_stmw reset

/* ==== game/AISystem_RenderAll.c (0x801eb91c) ==== */
#pragma cplusplus off
C_REGION_BEGIN
extern void *PathFollower_EnsureGlobalAlloc(void);
extern void PathFollower_Render(void *pf, int arg);
extern void AI_Render(void *kart, int arg);
void AISystem_RenderAll(void *self, int arg) {
    int i;
    if (g_gameMode != GAMEMODE_TA) {
        for (i = 0; i < 8; i++) {
            if (Read_U32[i] != 0) {
                AI_Render(Read_U32[i], arg);
            }
        }
        PathFollower_Render(PathFollower_EnsureGlobalAlloc(), 0);
    }
}
C_REGION_END
#pragma cplusplus reset

/* ==== game/PseudoRandom_NextIndex.c (0x801eb708) ==== */
#pragma use_lmw_stmw on
#pragma cplusplus off
C_REGION_BEGIN
#include "game/types/PcbLinkSlot.h"
extern PcbSyncSnapshot *SyncSlot_GetRecv(void);
float PseudoRandom_Next(void) {
    float tbl[16] = {0.625f, 0.25f, 1.0f, 0.0625f, 0.125f, 0.75f, 0.4375f, 0.9375f,
        0.375f, 0.6875f, 0.1875f, 0.875f, 0.5625f, 0.8125f, 0.3125f, 0.5f};
    if (g_gameMode == GAMEMODE_VS) {
        return SyncSlot_GetRecv()->randomSeed / 255.0f;
    }
    return tbl[g_pseudoRandomCounter++ % 16];
}
int PseudoRandom_NextIndex(void) {
    int tbl[16] = {13, 7, 8, 9, 10, 12, 2, 1, 3, 14, 11, 4, 6, 0, 15, 5};
    if (g_gameMode == GAMEMODE_VS) {
        return SyncSlot_GetRecv()->randomSeed % 16;
    }
    return tbl[g_pseudoRandomCounter++ % 16];
}
C_REGION_END
#pragma cplusplus reset
#pragma use_lmw_stmw reset

/* ==== game/AI_UpdatePerFrameState.cpp (0x801eadc8) ==== */
#pragma use_lmw_stmw on
#include "game/types/Vec.h"
typedef float Mtx[3][4];
extern "C"{
void PSMTXIdentity(Mtx m);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void PSMTXRotRad(Mtx m, char axis, float rad);
void PSVECAdd(const Vec *a, const Vec *b, Vec *ab);
void PSVECScale(const Vec *src, Vec *dst, float scale);
float PSVECSquareDistance(const Vec *a, const Vec *b);
void Vec3_Subtract(const Vec *a, const Vec *b, Vec *out);
#include "game/PathCursor.h"
}
struct AIFramePosition : Vec {
    AIFramePosition(float a, float b, float c) {
        x = a;
        y = b;
        z = c;
    }
    ~AIFramePosition() {}
};
extern "C"{
int Waypoint_FindNearest(void *, int, float, float, float, float);
int Path_GetTotalCount(void *);
struct GPSpeedParams *GetKartTuningGPSpeedParams(void *, int, int, int);
void *clEnemyParam4Player_Get();
float clEnemyParam4Player_GetLeadGap();
float clEnemyParam4Player_GetTrailGap();
int GroupBonusRule_Find();
float GroupBonusRule_GetRadius(int);
int GroupBonusRule_GetMinCount(int);
float GroupBonusRule_GetBonus(int);
}
static inline void FrameVecSubtract(Vec *v, const Vec *p) {
    v->x -= p->x;
    v->y -= p->y;
    v->z -= p->z;
}
static inline float FrameVecSquare(const Vec *v) {
    float x = v->x * v->x, y = v->y * v->y, z = v->z * v->z;
    return (x + y) + z;
}
static inline void FrameUpdatePairs(int &i, KartDriver *player, float px, float py, float pz) {
    KartDriver *driver;
    AIPairRecord *p;
    for (i = 0; i < 8; ++i) {
        p = &g_aiPairRecords[i];
        if (p && p->driver) {
            driver = (KartDriver *)p->driver;
            float *mtx = KartDriver_GetKartRootMtx(driver);
            float z, y, x;
            x = mtx[3];
            y = mtx[7];
            z = mtx[11];
            p->rankDifference = driver->rank - player->rank;
            p->waypoint = Waypoint_FindNearest(g_pathSystem, 0, x, y, z, 400.0f);
            p->nearestKart = -1;
            p->nearestDriver = 0;
            p->distanceSquared = 1000000.0f;
            p->distanceSquared *= p->distanceSquared;
            p->distanceSquared *= 3.0f;
            Vec pos;
            pos.x = x;
            pos.y = y;
            pos.z = z;
            for (int j = 0; j < 8; ++j) {
                AIPairRecord *other = &g_aiPairRecords[j];
                if (p != other && other->driver) {
                    float *m = KartDriver_GetKartRootMtx(other->driver);
                    Vec v;
                    float y = m[7], z = m[11], x = m[3];
                    v.x = x;
                    v.y = y;
                    v.z = z;
                    float d = PSVECSquareDistance(&v, &pos);
                    if (d < p->distanceSquared) {
                        p->distanceSquared = d;
                        p->nearestKart = j;
                        p->nearestDriver = other->driver;
                    }
                }
            }
            float dz = z - pz;
            float dx = x - px;
            p->playerDistance = dx * dx + dz * dz;
        }
    }
}
static inline void FrameFindRank(int &index, int rank, KartDriver *&driver, AIPairRecord *&record) {
    for (; index < 8; ++index) {
        record = &g_aiPairRecords[index];
        if (record && record->driver && record->driver->rank == rank) {
            driver = record->driver;
            break;
        }
    }
}
static inline void FrameRaceProgress(KartDriver *player, int waypoint, KartDriver *rival,
    AIPairRecord *record, int &playerProgress, int &rivalProgress) {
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
void clEnemyThinkBoxGrandPrix::Update() {
    float distance;
    int maxFrames = g_aiStartPhaseFrames;
    ++this->frame;
    if (maxFrames < this->frame) this->frame = maxFrames;
    KartDriver *player = this->car->GetDriver();
    float *mtx = KartDriver_GetKartRootMtx(player);
    float px = mtx[3], py = mtx[7], pz = mtx[11];
    int pairIndex;
    FrameUpdatePairs(pairIndex, player, px, py, pz);
    int waypoint;
    if (this->selectedKart < 0)
        waypoint = Waypoint_FindNearest(g_pathSystem, 0, px, py, pz, 400.0f);
    else
        waypoint = g_aiPairRecords[this->selectedKart].waypoint;
    {
        int nearest = -1;
        AIFramePosition pos(mtx[3], mtx[7], mtx[11]);
        distance = 10000000.0f;
        for (int i = 0; i < 8; ++i) {
            AIPairRecord *p = &g_aiPairRecords[i];
            if (p && p->driver && p->driver != player && p->catchupTimer >= 0) {
                float *m = KartDriver_GetKartRootMtx(p->driver);
                float y = m[7], x = m[3], z = m[11];
                AIFramePosition v(x, y, z);
                FrameVecSubtract(&v, &pos);
                float d = FrameVecSquare(&v);
                if (d <= distance) {
                    nearest = i;
                    distance = d;
                }
            }
        }
        if (nearest >= 0) {
            AIPairRecord *p = &g_aiPairRecords[nearest];
            int cup, round;
            round = g_roundIndex;
            cup = g_cupId;
            GPSpeedParams *t = GetKartTuningGPSpeedParams(GetEnemyParam(), cup, round, nearest);
            if (p->catchupTimer == 0) p->catchupTimer = (int)(60.0f * t->cooldown);
            p->catchupDistanceSq = distance;
        } else {
            for (int i = 0; i < 8; ++i) {
                AIPairRecord *p = &g_aiPairRecords[i];
                if (p->catchupTimer > 0) p->catchupTimer = 0;
                p->catchupDistanceSq = 0.0f;
            }
        }
    }
    int behindIndex;
    this->useBoost = behindIndex = 0;
    if (player->rank == 0) {
        KartDriver *behind = 0;
        AIPairRecord *behindRecord;
        FrameFindRank(behindIndex, 1, behind, behindRecord);
        if (behind) {
            int playerProgress, rivalProgress;
            FrameRaceProgress(player, waypoint, behind, behindRecord, playerProgress, rivalProgress);
            clEnemyParam4Player_Get();
            if (clEnemyParam4Player_GetLeadGap() <= 10.0f * (float)playerProgress -
                    10.0f * (float)rivalProgress) {
                this->useBoost = 1;
            }
        }
    }
    int aheadIndex;
    this->useBrake = aheadIndex = 0;
    if (player->rank == 5) {
        KartDriver *ahead = 0;
        AIPairRecord *aheadRecord;
        FrameFindRank(aheadIndex, 4, ahead, aheadRecord);
        if (ahead) {
            int playerProgress, rivalProgress;
            FrameRaceProgress(player, waypoint, ahead, aheadRecord, playerProgress, rivalProgress);
            clEnemyParam4Player_Get();
            if (clEnemyParam4Player_GetTrailGap() <= 10.0f * (float)rivalProgress -
                    10.0f * (float)playerProgress) {
                this->useBrake = 1;
            }
        }
    }
    int mode = GroupBonusRule_Find();
    if (mode >= 0) {
        int count = 0;
        float radius = GroupBonusRule_GetRadius(mode);
        float radius2 = radius * radius;
        int state[8];
        for (int i = 0; i < 8; ++i) {
            AIPairRecord *p = &g_aiPairRecords[i];
            state[i] = 0;
            if (p && p->driver) {
                unsigned char old = p->inSpeedRange;
                float bonus = p->speedBonus;
                p->speedBonus = 0.0f;
                p->inSpeedRange = 0;
                if (p->playerDistance < radius2) {
                    ++count;
                    if (!old)
                        state[i] = 2;
                    else
                        state[i] = 1;
                    if (0.0f != bonus) state[i] = 2;
                    p->inSpeedRange = 1;
                }
            }
        }
        if (count > GroupBonusRule_GetMinCount(mode)) {
            float bonus = GroupBonusRule_GetBonus(mode);
            for (int i = 0; i < 8; ++i) {
                AIPairRecord *p = &g_aiPairRecords[i];
                if (p && state[i] == 2) p->speedBonus = bonus;
            }
        }
    } else {
        for (int i = 0; i < 8; ++i) {
            AIPairRecord *p = &g_aiPairRecords[i];
            if (p) p->speedBonus = 0.0f;
        }
    }
}
#pragma use_lmw_stmw reset

/* ==== game/AI_PerKartUpdate.cpp (0x801eaca0) ==== */
#pragma use_lmw_stmw on
#include "game/types/AIItemSlot.h"
extern "C"{
extern int g_cupId;
extern int g_roundIndex;
float GetKartTuningSpeedFactor(void *param, int cup, int round, int kart);
void KartController_SetTargetSpeed(void *kart, float a, float b);
void KartController_TimedUpdate(void *kart);
void AI_SetMatrixYaw(void *kart, float v);
void AI_SetYaw(void *kart, float v);
void AI_SetPosition(void *kart, int v);
void AI_SetItemRestore(void *kart, int v);
}
static inline float TuningFactor(int kart) {
    int cup;
    int round;
    round = g_roundIndex;
    cup = g_cupId;
    return GetKartTuningSpeedFactor(GetEnemyParam(), cup, round, kart);
}
static inline float StartSpeed(int kart) {
    return 10.0f * (1000.0f * TuningFactor(kart));
}
extern "C"{
unsigned char AI_HasItemBoxHit(void *);
void AI_SetItemBoxHit(void *, int);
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
void clEnemyThinkBoxGrandPrix::UpdateKart(int kart) {
    void *ctrl = Read_U32[kart];
    if (ctrl == 0) return;
    if (!IsRaceStarted()) {
        float speed = StartSpeed(kart);
        KartController_SetTargetSpeed(ctrl, speed, speed);
    } else {
        CalcTargetSpeed(kart);
    }
    KartController_TimedUpdate(ctrl);
    if (AI_HasItemBoxHit(ctrl)) {
        AI_SetItemBoxHit(ctrl, 0);
        int *items = ItemList(kart);
        int *p = items;
        int count = 0;
        while (*p > -1) {
            ++p;
            ++count;
        }
        AI_SetItemRestore(ctrl, items[ReplayRandCursor_Advance(items, count, 0)]);
    }
}
#pragma use_lmw_stmw reset

/* ==== game/AI_CalcGPTargetSpeed.c (0x801ea6f0) ==== */
#pragma use_lmw_stmw on
extern "C" {
extern GPSpeedParams *GetKartTuningGPSpeedParams(void *, int, int, int);
extern int abs(int);
extern float AI_CalcItemSpeedBonus(struct clEnemyThinkBoxGrandPrix *, int, float, float);
extern void AI_UpdateItemUseLogic(clEnemyThinkBoxInterface *, int);
static inline void GPSetSpeed(void *ctrl, float min, float max) {
    KartController_SetTargetSpeed(ctrl, 10.0f * (1000.0f * min), 10.0f * (1000.0f * max));
}
static inline void GPInitialSpeed(int kart) {
    void *ctrl = Read_U32[kart];
    int cup = g_cupId;
    int round = g_roundIndex;
    float min = GetBaseSpeedMin(GetEnemyParam(), cup, round);
    float max = GetBaseSpeedMax(GetEnemyParam(), cup, round);
    float scale = EnemyParam_GetKartSpeedScales()[kart];
    min *= scale;
    max *= scale;
    GPSetSpeed(ctrl, min, max);
}
static inline float GPLapBonus(void *ctrl, int kart) {
    int lap;
    int rank = KartController_GetRenderObj(ctrl)->rank;
    lap = KartController_GetRenderObj(ctrl)->lap;
    {
        int difference = AI_GetLapDifference(ctrl);
        return AI_CalcLapSpeedBonus(kart, g_totalLaps - lap, difference, rank);
    }
}
static inline float GPDistanceBonus(clEnemyThinkBoxGrandPrix *self, void *ctrl, int kart) {
    int rank = KartController_GetRenderObj(ctrl)->rank;
    return AI_CalcDistanceSpeedBonus(kart, self->car->GetDriver()->rank, rank);
}
static inline int HasFlags(ItemEffectBus *status, unsigned long long mask) {
    unsigned long long flags = status->mask;
    flags |= status->snapshot;
    return (flags & mask) != 0;
}
static inline float GPCatchup(AIPairRecord *record, int kart) {
    if (record->catchupTimer > 0) {
        GPSpeedParams *params = GetKartTuningGPSpeedParams(GetEnemyParam(), g_cupId, g_roundIndex, kart);
        if (record->rankDifference < 0) {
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
static float FollowBonusFar(clEnemyThinkBoxGrandPrix *self, AIPairRecord *record, AIPairRecord *other);
static float FollowBonusNear(clEnemyThinkBoxGrandPrix *self, AIPairRecord *record, AIPairRecord *other);
}
void clEnemyThinkBoxGrandPrix::CalcTargetSpeed(int kart) {
    AIPairRecord *record = &g_aiPairRecords[kart];
    if (this->frame < g_aiStartPhaseFrames) {
        GPInitialSpeed(kart);
        record->avoidState = 2;
        record->avoidTimer = 1;
    } else {
        void *ctrl = Read_U32[kart];
        void *param = GetEnemyParam();
        int cup;
        int round;
        float min = GetBaseSpeedMin(param, cup = g_cupId, round = g_roundIndex);
        float max = GetBaseSpeedMax(param, cup, round);
        float bonus = GPCatchup(record, kart);
        int rank;
        KartDriver *driver;
        int candidateRank;
        int targetRank;
        int i;
        int distance;
        AIPairRecord *base;
        min += bonus;
        max += bonus;
        rank = ((KartDriver *)record->driver)->rank;
        if (rank > 0) {
            AIPairRecord *other = 0;
            distance = 1;
            i = 0;
            base = g_aiPairRecords;
            while (i < 8) {
                other = &base[i];
                driver = (KartDriver *)other->driver;
                if (driver && (candidateRank = driver->rank, targetRank = rank - distance, targetRank == candidateRank)) {
                    if (driver->slot < 0 || driver->slot > 3) break;
                    if (candidateRank == 0) {
                        bonus = FollowBonusFar(this, record, other);
                        min += bonus;
                        max += bonus;
                        break;
                    } else {
                        i = 0;
                        other = 0;
                        ++distance;
                    }
                } else
                    other = 0;
                ++i;
            }
            if (record->avoidState == 0) {
                if (!other)
                    record->avoidTimer = -1;
                else if (!HasFlags(((KartDriver *)other->driver)->itemBus, ~(unsigned long long)0)) {
                    int separation = abs(record->waypoint - other->waypoint);
                    if (separation < this->followDistance) {
                        bonus = FollowBonusNear(this, record, other);
                        min += bonus;
                        max += bonus;
                    }
                    if (this->followDistance < separation) {
                        bonus = FollowBonusFar(this, record, other);
                        min += bonus;
                        max += bonus;
                    }
                } else
                    record->avoidTimer = -1;
            }
            if (record->avoidTimer > 0) {
                --record->avoidTimer;
                if (record->avoidTimer <= 0) {
                    record->avoidState = 0;
                    record->avoidTimer = -1;
                }
            }
        }
        bonus = GPLapBonus(ctrl, kart);
        max += bonus;
        min += bonus;
        bonus = AI_CalcItemSpeedBonus(this, kart, min, max);
        min += bonus;
        max += bonus;
        bonus = GPDistanceBonus(this, ctrl, kart);
        min += bonus;
        max += bonus;
        bonus = record->speedBonus;
        min += bonus;
        max += bonus;
        AI_UpdateItemUseLogic(this, kart);
        GPSetSpeed(ctrl, min, max);
    }
}
/* ASSUMED function boundaries: FollowBonusFar and FollowBonusNear. The float
 * pool has 2.4 and the int-to-float constant, then 4.2, in front of
 * CalcTargetSpeed's own 60 and 0.25, so the two bonuses were ordinary
 * functions defined after it (-inline deferred compiles the file from the
 * bottom up, automatic inlining expands them, the linker drops the copies).
 * The far factor has the bits of 2.4f * 1.75f, not of 4.2f; that product is
 * ASSUMED too. */
static float FollowBonusFar(clEnemyThinkBoxGrandPrix *self, AIPairRecord *record, AIPairRecord *other) {
    int delta;
    float bonus;
    if (record->avoidState) return 0.0f;
    record->avoidState = 1;
    record->avoidTimer = 240;
    delta = abs(record->waypoint - other->waypoint) - self->followDistance;
    bonus = 2.4f * 1.75f * (float)delta;
    if (bonus < 0.0f) bonus = -bonus;
    return bonus;
}
static float FollowBonusNear(clEnemyThinkBoxGrandPrix *self, AIPairRecord *record, AIPairRecord *other) {
    int delta;
    float bonus;
    if (record->avoidState) return 0.0f;
    record->avoidState = 2;
    record->avoidTimer = 120;
    delta = abs(record->waypoint - other->waypoint) - self->followDistance;
    bonus = 2.4f * (float)delta;
    if (0.0f < bonus) bonus = -bonus;
    return bonus;
}
#pragma use_lmw_stmw reset

/* ==== game/AI_CalcItemSpeedBonus.c (0x801ea500) ==== */
#pragma use_lmw_stmw on
#pragma cplusplus off
C_REGION_BEGIN
extern void *clEnemyParam4Player_Get(void);
extern float clEnemyParam4Player_GetBoostBonus(void *param);
extern float clEnemyParam4Player_GetBrakePenalty(void *param);
extern int clEnemyParam4Player_GetBonkPenaltyFrames(void *param);
extern float clEnemyParam4Player_GetBonkPenalty(void *param);
extern int clEnemyParam4Player_GetHitPenaltyFrames(void *param);
extern float clEnemyParam4Player_GetHitPenalty(void *param);
extern int AI_GetHitCooldown(int kart);
static inline int KartStatus_HasFlag(ItemEffectBus *s, unsigned long long mask) {
    unsigned long long f = s->mask;
    f |= s->snapshot;
    return (f & mask) != 0;
}
float AI_CalcItemSpeedBonus(struct clEnemyThinkBoxGrandPrix *self, int kart, float min, float max) {
    ItemEffectBus *status;
    struct AIKart *kartObj;
    void *param;
    float bonus;
    kartObj = (struct AIKart *)Read_U32[kart];
    param = clEnemyParam4Player_Get();
    status = self->car->GetDriver()->itemBus;
    bonus = 0.0f;
    if (self->useBoost) {
        bonus += clEnemyParam4Player_GetBoostBonus(param);
    }
    if (self->useBrake) {
        bonus -= clEnemyParam4Player_GetBrakePenalty(param);
    }
    if (status->bonkPending && self->boostTimer <= 0) {
        self->boostTimer = clEnemyParam4Player_GetBonkPenaltyFrames(param);
        self->boostPenalty = clEnemyParam4Player_GetBonkPenalty(param);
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
        self->hitTimer = clEnemyParam4Player_GetHitPenaltyFrames(param);
        self->hitPenalty = clEnemyParam4Player_GetHitPenalty(param);
    }
    if (KartStatus_HasFlag(status, 0x10000)) {
        int cooldown = AI_GetHitCooldown(kart);
        if (cooldown > 0 && kartObj->hitTimer < cooldown) {
            kartObj->hitTimer = cooldown;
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
C_REGION_END
#pragma cplusplus reset
#pragma use_lmw_stmw reset

/* ==== game/AI_UpdateItemUseLogic.cpp (0x801ea2fc) ==== */
#pragma use_lmw_stmw on
#include "game/types/Vec3.h"
#include "game/clNormal3D.h"
#include "game/car.h"
#include "game/AIItemSlot.h"
extern "C"{
extern int g_totalLaps;
KartDriver *KartController_GetRenderObj(void *);
int AI_GetLapDifference(void *);
unsigned char AI_CheckItemSuppression(int, int, int);
unsigned char AI_HasItem(void *);
float AI_GetYaw(void *);
int AI_GetItemType(void *);
#ifdef __MWERKS__
unsigned char AI_CheckTargetInRange(int, Vec3, Vec3, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern unsigned char AI_CheckTargetInRange(int, Vec3 *, Vec3 *, float);
static inline unsigned char AI_CheckTargetInRange_ByValue(int a0, Vec3 a1, Vec3 a2, float a3) { return AI_CheckTargetInRange(a0, &a1, &a2, a3); }
#define AI_CheckTargetInRange AI_CheckTargetInRange_ByValue
#endif
unsigned char AI_RollItemUseProbability(int);
int GetCourseSectionType(int);
void AI_UseItem(void *, void *);
}
static inline void Decrement(int timer, int &result) {
    result = timer;
    if (timer > 0) result = timer - 1;
}
extern "C" void AI_UpdateItemUseLogic(clEnemyThinkBoxInterface *self, int kart) {
    AIKart *ctrl = (AIKart *)Read_U32[kart];
    int rank;
    int laps;
    int difference;
    laps = g_totalLaps - KartController_GetRenderObj(ctrl)->lap;
    difference = AI_GetLapDifference(ctrl);
    rank = KartController_GetRenderObj(ctrl)->rank;
    if (!AI_CheckItemSuppression(kart, laps, difference)) return;
    int hitTimer;
    Decrement(ctrl->hitTimer, hitTimer);
    ctrl->hitTimer = hitTimer;
    if (!AI_HasItem(ctrl)) return;
    int timer;
    Decrement(ctrl->itemTimer, timer);
    ctrl->itemTimer = timer;
    if (hitTimer > 0) return;
    int use = 0;
    KartDriver *target = KartController_GetRenderObj(ctrl);
    if (timer <= 0) {
        use = 1;
    } else {
        Vec3 from;
        Vec3 to;
        Object_GetJObjPositionVec(KartDriver_GetJObjRootIfReady(KartController_GetRenderObj(ctrl)), &from);
        float yaw = AI_GetYaw(ctrl);
        Object_GetJObjPositionVec(KartDriver_GetJObjRootIfReady(self->car->GetDriver()), &to);
        if (AI_CheckTargetInRange(AI_GetItemType(ctrl), from, to, yaw)) {
            if (AI_RollItemUseProbability(rank)) {
                use = 1;
                target = self->car->GetDriver();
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
            AI_UseItem(ctrl, KartController_GetRenderObj(ctrl));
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
#pragma use_lmw_stmw reset

/* ==== game/fn_801E9E74.c (0x801e9e74) ==== */
#pragma use_lmw_stmw on
extern "C" {
extern const Vec3 kThinkBoxZero;
/* With the zero vector defined here, Update matches only with this. */
extern int Waypoint_FindNearest(void *, int, float, float, float, float);
extern int GroupBonusRule_Find(void);
extern float GroupBonusRule_GetRadius(int);
extern int GroupBonusRule_GetMinCount(int);
extern float GroupBonusRule_GetBonus(int);
static inline void UpdateRecord(AIPairRecord *record, AIPairRecord *base, Vec3 *player, float pz) {
    if (record && record->driver) {
        float *m = KartDriver_GetKartRootMtx(record->driver);
        float z, y, x;
        AIPairRecord *other;
        int i;
        Vec3 from;
        x = m[3];
        y = m[7];
        z = m[11];
        record->waypoint = Waypoint_FindNearest(g_pathSystem, 0, x, y, z, 400.0f);
        record->nearestKart = -1;
        record->nearestDriver = 0;
        record->distanceSquared = 1000000.0f;
        record->distanceSquared *= record->distanceSquared;
        record->distanceSquared *= 3.0f;
        from.x = x;
        from.y = y;
        from.z = z;
        for (i = 0, other = base; i < 8; ++i, ++other) {
            if (record != other && other->driver) {
                float *n = KartDriver_GetKartRootMtx(other->driver);
                Vec3 to;
                float distance;
                float ny = n[7];
                float nz = n[11];
                float nx = n[3];
                to.x = nx;
                to.y = ny;
                to.z = nz;
                distance = PSVECSquareDistance((Vec *)&to, (Vec *)&from);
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
            record->playerDistance = dx * dx + dz * dz;
        }
    }
}
static inline void ClassifyRecord(AIPairRecord *record, float range, int *count, int *result) {
    *result = 0;
    if (record && record->driver) {
        unsigned char active = record->inSpeedRange;
        float previous = record->speedBonus;
        record->speedBonus = 0.0f;
        record->inSpeedRange = 0;
        if (record->playerDistance < range) {
            ++*count;
            if (!active)
                *result = 2;
            else
                *result = 1;
            if (0.0f != previous) *result = 2;
            record->inSpeedRange = 1;
        }
    }
}
static inline void ResetSpeedBonus(AIPairRecord *record) {
    if (record) {
        record->speedBonus = 0.0f;
        record->inSpeedRange = 0;
    }
}
static inline void UpdateRecords(int &i, AIPairRecord *base, Vec3 *position, float bonus, float pz) {
    for (i = 0; i < 8; ++i) {
        AIPairRecord *record = &base[i];
        record->speedBonus = bonus;
        UpdateRecord(record, base, position, pz);
    }
}
static inline float GetRangeSq(int setting) { float range = GroupBonusRule_GetRadius(setting); range *= range; return range; }
}
void clEnemyThinkBoxVSsvr::Update() {
    clEnemyThinkBoxVSsvr *self = this;
    KartDriver *player;
    Vec3 position;
    AIPairRecord *base;
    AIPairRecord *record;
    int i;
    base = (AIPairRecord *)g_aiStartPhaseFrames;
    ++self->frame;
    if ((int)base < self->frame) self->frame = (int)base;
    if (GetPlayerCarObject())
        player = (GetPlayerCarObject())->GetDriver();
    else
        player = 0;
    {
        struct Words {
            int w[3];
        };
        *(Words *)&position = *(const Words *)&kThinkBoxZero;
    }
    if (player) {
        position.x = KartDriver_GetKartRootMtx(player)[3];
        position.z = KartDriver_GetKartRootMtx(player)[11];
        position.y = 0.0f;
    }
    base = g_aiPairRecords;
    UpdateRecords(i, base, &position, 0.0f, position.z);
    {
        int setting = GroupBonusRule_Find();
        if (setting >= 0) {
            int states[8];
            int count = 0;
            float range = GetRangeSq(setting);
            for (i = 0; i < 8; ++i) {
                record = &base[i];
                ClassifyRecord(record, range, &count, &states[i]);
            }
            if (count > GroupBonusRule_GetMinCount(setting)) {
                float bonus = GroupBonusRule_GetBonus(setting);
                for (i = 0; i < 8; ++base, ++i) {
                    if (base && states[i] == 2) base->speedBonus = bonus;
                }
            }
        } else {
            for (i = 0, record = base; i < 8; ++i, ++record) ResetSpeedBonus(record);
        }
    }
}
#pragma use_lmw_stmw reset

/* ==== game/fn_801E9CBC.cpp (0x801e9cbc) ==== */
#pragma use_lmw_stmw on
extern "C"{
float GetKartTuningSpeedFactor(void *param, int cup, int round, int kart);
void KartController_SetTargetSpeed(void *kart, float a, float b);
void KartController_TimedUpdate(void *kart);
void AI_SetMatrixYaw(void *kart, float v);
void AI_SetYaw(void *kart, float v);
void AI_SetPosition(void *kart, int v);
void AI_SetItemRestore(void *kart, int v);
}
extern "C"{
unsigned char AI_HasItemBoxHit(void *);
void AI_SetItemBoxHit(void *, int);
int ReplayRandCursor_Advance(void *, int, int);
}
extern "C"{
int AI_GetPosition(void *);
float AI_GetYawF(void *);
float AI_GetMatrixYaw(void *);
unsigned char AI_IsItemIdle(void *);
KartDriver *KartController_GetRenderObj(void *);
}
static inline int ItemAt(const int *items, unsigned int index) {
    return items[index];
}
void clEnemyThinkBoxVSsvr::UpdateKart(int kart) {
    void *ctrl = Read_U32[kart];
    if (!ctrl) return;
    AIItemSlot_SetItemUse(kart, -1);
    if (!IsRaceStarted()) {
        float speed = StartSpeed(kart);
        KartController_SetTargetSpeed(ctrl, speed, speed);
    } else {
        CalcTargetSpeed(kart);
    }
    AIItemSlot_SetPosition(kart, AI_GetPosition(ctrl));
    g_aiItemSlots[kart].speed = AI_GetYawF(ctrl);
    g_aiItemSlots[kart].accel = AI_GetMatrixYaw(ctrl);
    KartController_TimedUpdate(ctrl);
    int item = -1;
    if (AI_HasItemBoxHit(ctrl)) {
        AI_SetItemBoxHit(ctrl, 0);
        if (AI_IsItemIdle(ctrl)) {
            if (KartMovement_CanReceiveItem(KartController_GetRenderObj(ctrl), 1)) {
                int *items = ItemList(0);
                int *p = items;
                int count = 0;
                while (*p > -1) {
                    ++p;
                    ++count;
                }
                item = ItemAt(items, ReplayRandCursor_Advance(items, count, 0));
                AI_SetItemRestore(ctrl, item);
            }
        }
    }
    AIItemSlot_SetGrantedItem(kart, item);
}
#pragma use_lmw_stmw reset

/* ==== game/AI_CalcTargetSpeed_PairTracking.c (0x801e9a84) ==== */
#pragma use_lmw_stmw on
extern "C" {
/* s32 (long) in the original: the int conversion of the cup and round
 * reads keeps them in their own registers without opt_propagation off. */

static inline void PairSetSpeed(void *ctrl, float min, float max) {
    KartController_SetTargetSpeed(ctrl, 10.0f * (1000.0f * min), 10.0f * (1000.0f * max));
}
extern void AI_DecideAndUseItem_PairTracking(clEnemyThinkBoxInterface *, int);
static inline float PairLapBonus(void *ctrl, int kart, int rank, int lap) {
    int difference = AI_GetLapDifference(ctrl);
    return AI_CalcLapSpeedBonus(kart, (long)g_totalLaps - lap, difference, rank);
}
static inline void Pair(clEnemyThinkBoxVSsvr *self, int kart) {
    AIPairRecord *record;
    void *ctrl;
    int i;
    unsigned char usePrimary;
    int round;
    /* fakematch (regalloc): MWCC keeps one float-table byte offset across the calls.
 * natural: index both Read_U32 and the speed scale table with kart.
 * Measured 12-24: the natural form has every instruction of the target and
 * shares `kart << 2` between the two tables by itself; the shared offset is
 * then in r24 where the target has r26 (3 lines). A compiler-made value is
 * numbered after every declared local; the target's register is that of a
 * local declared here, between `round` and `cup` (docs/thread_tips.md, "A
 * value in the wrong saved register"). The start phase through an inline
 * helper like SetInitialSpeed gives 10 lines. */
    unsigned int scaleOffset;
    int cup;
    void *param;
    int drank;
    void **p;
    KartDriver *reference;
    int lap;
    int rank;
    float max;
    float min;
    float bonus;
    void *ictrl;
    int icup;
    int iround;
    if (self->frame < g_aiStartPhaseFrames) {
        float imin, imax, scale;
        scaleOffset = kart * sizeof(float);
        ictrl = Read_U32[scaleOffset / sizeof(float)];
        icup = (long)g_cupId;
        iround = (long)g_roundIndex;
        imin = GetBaseSpeedMin(GetEnemyParam(), icup, iround);
        imax = GetBaseSpeedMax(GetEnemyParam(), icup, iround);
        scale = *(float *)((char *)EnemyParam_GetKartSpeedScales() + scaleOffset);
        imin *= scale;
        imax *= scale;
        PairSetSpeed(ictrl, imin, imax);
    } else {
        ctrl = Read_U32[kart];
        record = &g_aiPairRecords[kart];
        param = GetEnemyParam();
        cup = (long)g_cupId;
        round = (long)g_roundIndex;
        min = GetBaseSpeedMin(param, cup, round);
        max = GetBaseSpeedMax(param, cup, round);
        drank = KartController_GetRenderObj(ctrl)->rank;
        usePrimary = 1;
        p = Read_U32;
        for (i = 0; i < 8; ++i, ++p) {
            void *other = *p;
            if (other && ctrl != other) {
                if (KartController_GetRenderObj(other)->chara == CHARA_DK) {
                    if (drank < KartController_GetRenderObj(ctrl)->rank) usePrimary = 0;
                }
            }
        }
        if (usePrimary)
            reference = self->car->GetDriver();
        else
            reference = self->partnerCar->GetDriver();
        bonus = AI_CalcDistanceSpeedBonus(kart, reference->rank, drank);
        min += bonus;
        max += bonus;
        rank = KartController_GetRenderObj(ctrl)->rank;
        lap = KartController_GetRenderObj(ctrl)->lap;
        bonus = PairLapBonus(ctrl, kart, rank, lap);
        min += bonus;
        max += bonus;
        AI_DecideAndUseItem_PairTracking((clEnemyThinkBoxInterface *)self, kart);
        bonus = record->speedBonus;
        min += bonus;
        max += bonus;
        PairSetSpeed(ctrl, min, max);
    }
}
}
void clEnemyThinkBoxVSsvr::CalcTargetSpeed(int kart) {
    Pair(this, kart);
}
#pragma use_lmw_stmw reset

/* ==== game/AI_DecideAndUseItem_PairTracking.cpp (0x801e9840) ==== */
#pragma use_lmw_stmw on
extern "C"{
extern unsigned char AI_HasItem(void *);
extern unsigned char AI_CheckItemSuppression(int, int, int);
extern float AI_GetYaw(void *);
extern int AI_GetItemType(void *);
#ifdef __MWERKS__
extern unsigned char AI_CheckTargetInRange(int, Vec3, Vec3, float);
#endif
extern unsigned char AI_RollItemUseProbability(int);
extern int GetCourseSectionType(int);
extern void AI_UseItem(void *, void *);
void AI_DecideAndUseItem_PairTracking(clEnemyThinkBoxInterface *self, int kart) {
    AIKart *ctrl = (AIKart *)Read_U32[kart];
    AIPairRecord *record = &g_aiPairRecords[kart];
    int decisionValue;
    Decrement(ctrl->hitTimer, decisionValue);
    ctrl->hitTimer = decisionValue;
    if (AI_HasItem(ctrl)) {
        int timer;
        Decrement(ctrl->itemTimer, timer);
        ctrl->itemTimer = timer;
        if (decisionValue <= 0) {
            int laps = g_totalLaps - KartController_GetRenderObj(ctrl)->lap;
            int use;
            int difference = AI_GetLapDifference(ctrl);
            void *target;
            decisionValue = KartController_GetRenderObj(ctrl)->rank;
            use = 0;
            target = KartController_GetRenderObj(ctrl);
            if (AI_CheckItemSuppression(kart, laps, difference)) {
                if (timer <= 0)
                    use = 1;
                else if (record->nearestDriver) {
                    Vec3 from, to;
                    float yaw;
                    Object_GetJObjPositionVec(KartDriver_GetJObjRootIfReady(KartController_GetRenderObj(ctrl)), &from);
                    yaw = AI_GetYaw(ctrl);
                    Object_GetJObjPositionVec(KartDriver_GetJObjRootIfReady(record->nearestDriver), &to);
                    if (AI_CheckTargetInRange(AI_GetItemType(ctrl), from, to, yaw)) {
                        if (AI_RollItemUseProbability(decisionValue)) {
                            use = 1;
                            target = record->nearestDriver;
                        } else {
                            ctrl->hitTimer = 120;
                            return;
                        }
                    }
                }
            }
            if (use) {
                AIItemSlot_SetItemUse(kart, 1);
                switch (GetCourseSectionType(AI_GetItemType(ctrl))) {
                case 1:
                case 2:
                case 3:
                case 4:
                    AI_UseItem(ctrl, KartController_GetRenderObj(ctrl));
                    AIItemSlot_SetItemTarget(kart, KartController_GetRenderObj(ctrl)->raceSlot);
                    return;
                case 5:
                case 6:
                case 7: break;
                case 9: break;
                default: break;
                }
                AI_UseItem(ctrl, target);
                AIItemSlot_SetItemTarget(kart, ((KartDriver *)target)->raceSlot);
            }
        }
    }
}
}
#pragma use_lmw_stmw reset

/* ==== game/fn_801E96BC.c (0x801e96bc) ==== */
#pragma use_lmw_stmw on
extern "C" {
typedef Vec3 AIVec;
static inline void FindNearestKart(AIPairRecord *record, AIPairRecord *base, const AIVec *pos, AIVec *p) {
    AIPairRecord *other;
    int j;
    float *m;
    j = 0;
    record->nearestKart = -1;
    record->nearestDriver = (KartDriver *)j;
    record->distanceSquared = 1000000.0f;
    record->distanceSquared *= record->distanceSquared;
    record->distanceSquared *= 3.0f;
    other = base;
    for (; j < 8; ++j, ++other) {
        if (record != other && other->driver) {
            float d;
            float px, py, pz;
            m = KartDriver_GetKartRootMtx(other->driver);
            px = m[3];
            py = m[7];
            pz = m[11];
            p->x = px;
            p->y = py;
            p->z = pz;
            d = PSVECSquareDistance((const Vec *)p, (const Vec *)pos);
            if (d < record->distanceSquared) {
                record->distanceSquared = d;
                record->nearestKart = j;
                record->nearestDriver = other->driver;
            }
        }
    }
}
}
void clEnemyThinkBoxVScli::Update() {
    AIPairRecord *record;
    AIPairRecord *base;
    int i;
    AIVec p;
    AIVec pos;
    base = (AIPairRecord *)g_aiStartPhaseFrames;
    this->frame++;
    if ((int)base < this->frame) this->frame = (int)base;
    base = g_aiPairRecords;
    for (i = 0; i < 8; ++i) {
        record = &base[i];
        if (record && record->driver) {
            float *m = KartDriver_GetKartRootMtx(record->driver);
            float x = m[3];
            float y = m[7];
            float z = m[11];
            record->waypoint = Waypoint_FindNearest(g_pathSystem, 0, x, y, z, 400.0f);
            pos.x = x;
            pos.y = y;
            pos.z = z;
            FindNearestKart(record, base, &pos, &p);
        }
    }
}
#pragma use_lmw_stmw reset

/* ==== game/fn_801E9594.cpp (0x801e9594) ==== */
extern "C"{
float GetKartTuningSpeedFactor(void *param, int cup, int round, int kart);
void KartController_SetTargetSpeed(void *kart, float a, float b);
void KartController_TimedUpdate(void *kart);
void AI_SetMatrixYaw(void *kart, float v);
void AI_SetYaw(void *kart, float v);
void AI_SetPosition(void *kart, int v);
void AI_SetItemRestore(void *kart, int v);
}
void clEnemyThinkBoxVScli::UpdateKart(int kart) {
    void *ctrl = Read_U32[kart];
    int target;
    if (ctrl == 0) {
        return;
    }
    if (!IsRaceStarted()) {
        float speed = StartSpeed(kart);
        KartController_SetTargetSpeed(ctrl, speed, speed);
    } else {
        CalcTargetSpeed(kart);
    }
    AI_SetPosition(ctrl, AIItemSlot_GetEntry(kart));
    AI_SetYaw(ctrl, g_aiItemSlots[kart].speed);
    AI_SetMatrixYaw(ctrl, g_aiItemSlots[kart].accel);
    KartController_TimedUpdate(ctrl);
    target = AIItemSlot_GetGrantedItem(kart);
    if (target != -1) {
        AI_SetItemRestore(ctrl, target);
    }
}

/* ==== game/AI_CalcVSTargetSpeed.c (0x801e93ac) ==== */
#pragma use_lmw_stmw on
extern "C" {

static inline void VSSetSpeed(void *ctrl, float min, float max) {
    KartController_SetTargetSpeed(ctrl, 10.0f * (1000.0f * min), 10.0f * (1000.0f * max));
}
static inline void Speed(clEnemyThinkBoxVScli *self, int kart) {
    int round;
    float max;
    AIPairRecord *record;
    void *param;
    float bonus;
    void *ctrl;
    unsigned int scaleOffset;
    int lap;
    int rank;
    float min;
    int cup;
    int rank1;
    void *ictrl;
    int icup;
    int iround;
    if (self->frame < g_aiStartPhaseFrames) {
        float imin, imax, scale;
        scaleOffset = kart * sizeof(float);
        ictrl = Read_U32[scaleOffset / sizeof(float)];
        icup = g_cupId;
        iround = g_roundIndex;
        imin = GetBaseSpeedMin(GetEnemyParam(), icup, iround);
        imax = GetBaseSpeedMax(GetEnemyParam(), icup, iround);
        scale = *(float *)((char *)EnemyParam_GetKartSpeedScales() + scaleOffset);
        imin *= scale;
        imax *= scale;
        VSSetSpeed(ictrl, imin, imax);
    } else {
        ctrl = Read_U32[kart];
        record = &g_aiPairRecords[kart];
        param = GetEnemyParam();
        min = GetBaseSpeedMin(param, cup = g_cupId, round = g_roundIndex);
        max = GetBaseSpeedMax(param, cup, round);
        {
            rank1 = KartController_GetRenderObj(ctrl)->rank;
            bonus = AI_CalcDistanceSpeedBonus(kart, self->car->GetDriver()->rank, rank1);
        }
        min += bonus;
        max += bonus;
        rank = KartController_GetRenderObj(ctrl)->rank;
        lap = KartController_GetRenderObj(ctrl)->lap;
        bonus = AI_CalcLapSpeedBonus(kart, g_totalLaps - lap, AI_GetLapDifference(ctrl), rank);
        min += bonus;
        max += bonus;
        if (AIItemSlot_GetItemUse(kart) != -1) {
            AI_UseItem(Read_U32[kart], GetKartSlotKartVariant(AIItemSlot_GetItemTarget(kart)));
        }
        bonus = record->speedBonus;
        min += bonus;
        max += bonus;
        KartController_SetTargetSpeed(ctrl, 10.0f * (1000.0f * min), 10.0f * (1000.0f * max));
    }
}
}
void clEnemyThinkBoxVScli::CalcTargetSpeed(int kart) {
    Speed(this, kart);
}
#pragma use_lmw_stmw reset

extern "C" const Vec3 kThinkBoxZero = {0.0f, 0.0f, 0.0f};
