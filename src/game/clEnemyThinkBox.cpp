/*
 * 0x801E93AC..0x801EC404: the enemy (CPU kart) think boxes. One TU: the
 * three race kinds derive from clEnemyThinkBoxInterface and the unit emits
 * their tables and RTTI. -inline deferred, so the parts are in reverse
 * address order. The parts are the old units (tools/merge_tus.py); their
 * part suffixes are gone and each extern has one prototype. The members
 * and the helpers (CalcItemSpeedBonus, UpdateItemUseLogic,
 * DecideAndUseItem) and AISystem::Update take the
 * think box classes below; the sizes follow from ThinkBox_Create's new
 * (GrandPrix 0x30, the others 0x14).
 */
#include "game/types/PathManager.h"
#include "game/types/clCarObject.h"
#include "game/GameIds.h"
#include "game/KartItem.h"
#include "game/types/KartTuningEntry.h"
#include "game/types/size_t.h"
#include "game/types/AIPairRecord.h"
#include "game/types/AIItemSlot.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/types/operator_new.h"
#include "game/AIItemSlot.h"
#include "game/PathCursor.h"
#include "game/types/clEnemyThink.h"
#include "game/types/AISystem.h"
#include "game/EnemyParamAux.h"
#include "game/types/Vec.h"
#include "game/types/MtxTypes.h"
#include "game/types/mtx_fns.h"
#include "game/types/Vec3c.h"
#include "game/clNormal3D.h"
#include "game/car.h"
class clEnemyThinkBoxInterface {
public:
    clEnemyThinkBoxInterface();
    virtual void Update() = 0;
    virtual void UpdateKart(int kart) = 0;
    virtual void CalcTargetSpeed(int kart) = 0;
    void UpdateItemUseLogic(int kart);
    void DecideAndUseItem(int kart);
    clCarObject *car;         /* the human player's car ranked last (AISystem::Update) */
    clCarObject *partnerCar;  /* and the one ranked first */
    int frame, characterCount;
    float DistanceBonus(clEnemyThink *ctrl, int kart);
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
    float CalcItemSpeedBonus(int kart, float min, float max);
    int followDistance;      /* a tenth of the path, in waypoints */
    unsigned char useBoost;  /* Update: a kart is behind the player */
    unsigned char useBrake;  /* Update: a kart is ahead */
    int boostTimer;          /* CalcItemSpeedBonus: bonk penalty frames left */
    float boostPenalty;
    int hitTimer;            /* hit penalty frames left */
    float hitPenalty;
    int selectedKart;
};
/* 19 TUs merged by tools/merge_tus.py, .text 0x801e93ac..0x801ec404.
 * Each section is the preprocessed original TU with its names suffixed _pN
 * (tools/extab_user_renames.json maps the symbols back). */
extern "C" {
#include "game/EnemyParamAux.h"
int g_aiStartPhaseFrames;
PathManager *g_pathSystem;
clObjCollChecker *g_aiCollisionMgr;
int g_pseudoRandomCounter;
#include "game/ThinkBoxSinit.h"
__declspec(section ".ctors") static void (*const s_fn_801EC3DC_ctor)(void) = __sinit_ThinkBoxCreate_cpp;
}

extern "C"{
AIItemSlot g_aiItemSlots[8];
AIPairRecord g_aiPairRecords[8];
clEnemyThink *g_enemyThinks[8];
#include "game/clGame.h"
#include "game/types/operator_new.h"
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
    followDistance = g_pathSystem->cursor.GetTotalCount() / 10;
    useBoost = 0;
    useBrake = 0;
    boostTimer = 0;
    boostPenalty = 0.0f;
    hitTimer = 0;
    hitPenalty = 0.0f;
    selectedKart = -1;
    for (int i = 0; i < 8; ++i) {
        KartDriver *driver = g_aiPairRecords[i].driver;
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

extern "C"{
#include "game/ThinkBoxCreate.h"
#include "game/PathData.h"
#include "game/PathFollowerAux.h"
#include "game/EnemyItemTableAux.h"
#include "game/clEnemyParam.h"
#include "game/clGameMain.h"
}
static inline void ResetPairRecords()
{
    for (int i = 0; i < 8; i++) {
        g_aiPairRecords[i].kartId = -1;
        g_aiPairRecords[i].driver = 0;
        g_aiPairRecords[i].rankDifference = 0;
        g_aiPairRecords[i].waypoint = 0;
        g_aiPairRecords[i].nearPlayerTimer = 0;
        g_aiPairRecords[i].nearPlayerDistSq = 0.0f;
        g_aiPairRecords[i].nearestKart = -1;
        g_aiPairRecords[i].nearestDriver = 0;
        g_aiPairRecords[i].distanceSquared = 0.0f;
        g_aiPairRecords[i].paceState = AI_PACE_FREE;
        g_aiPairRecords[i].paceTimer = -1;
    }
}
static inline KartTuningEntry *GetSlotTuning(int i) {
    int cup;
    int round = g_roundIndex;
    cup = g_cupId;
    return GetEnemyParam()->GetKartTuningEntry(cup, round, i);
}
/* Sets up race slot i: a clEnemyThink for a computer kart (driver 6), with
 * avoidance off when the GP tuning's avoidMode is 1 and a start dash picked;
 * for a player kart (driver 0-3) only its pair record. */
static inline void InitializeSlot(int i, int flag) {
    ProcessSystemTick(0);
    g_enemyThinks[i] = 0;
    int driver = RaceSlot_GetDriverId(i);
    if (driver == 6) {
        int character = GetKartSlotCharId(i);
        if (g_pathSystem && !g_enemyThinks[i]) {
            clEnemyThink *ctrl = new clEnemyThink(character, i, flag, i);
            g_enemyThinks[i] = ctrl;
            g_aiPairRecords[i].kartId = ctrl->GetPathId();
            g_aiPairRecords[i].driver = ctrl->GetDriver();
            if (g_gameMode == GAMEMODE_GP) {
                KartTuningEntry *tuning = GetSlotTuning(i);
                if (tuning->avoidMode == 1)
                    ctrl->SetAvoidance(0);
                else
                    ctrl->SetAvoidance(1);
            } else
                ctrl->SetAvoidance(0);
            ctrl->PickStartDash();
        }
    } else if (driver >= 0 && driver <= 3) {
        g_aiPairRecords[i].driver = CarObjects_FindBySlot(driver, &g_aiPairRecords[i].kartId);
    }
    g_aiPairRecords[i].paceState = AI_PACE_FREE;
    g_aiPairRecords[i].paceTimer = -1;
}
/* No computer karts in time attack: then nothing is loaded and box stays empty. */
AISystem::AISystem(PathManager *path, clObjCollChecker *coll, int flag) {
    g_pseudoRandomCounter = 0;
    g_pathSystem = path;
    ResetPairRecords();
    if (g_gameMode != GAMEMODE_TA) {
        g_aiCollisionMgr = coll;
        GetEnemyParam();
        clEnemyParam4Player::Get();
        PathData::Get();
        PathDataAux::Get();
        EnemyItemTableAux::Get();
        EnemyParam_GetAux();
        for (int i = 0; i < 8; ++i) InitializeSlot(i, flag);
        box.reset(ThinkBox_Create());
    } else {
        g_aiCollisionMgr = 0;
        box.reset();
    }
}

extern "C" {
#include "game/EnemyItemTable.h"
}

AISystem::~AISystem()
{
    for (int i = 7; i >= 0; i--) {
        if (g_enemyThinks[i] != 0) {
            delete g_enemyThinks[i];
            g_enemyThinks[i] = 0;
        }
    }
    ResetPairRecords();
    EnemyParam_ReleaseAux();
    EnemyItemTableAux::Release();
    PathDataAux::Release();
    PathData::Release();
    clEnemyParam4Player::Release();
    clEnemyParam_Release();
    EnemyItemTable::Release();
    g_aiCollisionMgr = 0;
    g_pathSystem = 0;
}

extern "C"{
#include "game/RaceClock.h"
inline void clEnemyThink::SetSpeed(float min, float max) {
    SetTargetSpeed(10.0f * (1000.0f * min), 10.0f * (1000.0f * max));
}
}
extern "C"{
/* The player kart in last place (FindFirst: in first place) among slots 0-3. */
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
inline void clEnemyThink::Notify() {
    clObjCollChecker *coll = g_aiCollisionMgr;
    if (coll) coll->Add(GetCollidedObject(), 0);
}
static inline void UpdateKart(AISystem *self, int i) {
    clEnemyThink *ctrl = g_enemyThinks[i];
    if (ctrl) {
        self->box->UpdateKart(i);
        ctrl->Notify();
    }
}
inline void AISystem::UpdateAll() {
    for (int i = 0; i < 8; ++i) UpdateKart(this, i);
}
inline clEnemyThinkBoxInterface *AISystem::GetThinkBox() {
    return box.get();
}
/* Once a frame. The think box paces the computer karts against the last
 * player kart (car) and, in linked games, the first one (partnerCar). */
void AISystem::Update() {
    if (g_gameMode == GAMEMODE_TA) return;
    if (IsRaceStarted()) {
        clEnemyThinkBoxInterface *tb = GetThinkBox();
        tb->car = FindLast();
        tb->partnerCar = FindFirst();
        box->Update();
        AIItemSlot_UpdateAll();
    }
    UpdateAll();
}
}

extern "C" {
#include "game/PathData.h"
void AISystem::RenderAll(int arg) {
    int i;
    if (g_gameMode != GAMEMODE_TA) {
        for (i = 0; i < 8; i++) {
            if (g_enemyThinks[i] != 0) {
                g_enemyThinks[i]->Render(arg);
            }
        }
        PathData::Get()->Render(0);
    }
}
}

extern "C" {
#include "game/types/PcbLinkSlot.h"
/* The AI's random numbers: a fixed 16-step sequence. In a linked game every
 * call returns the seed of this frame's sync packet, so all cabinets agree
 * (and two calls in one frame give the same value). */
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
/* Refreshes every pair record against the player kart: rank difference,
 * nearest waypoint, nearest other kart and the squared ground distance. */
static inline void FrameUpdatePairs(int &i, KartDriver *player, float px, float py, float pz) {
    KartDriver *driver;
    AIPairRecord *p;
    for (i = 0; i < 8; ++i) {
        p = &g_aiPairRecords[i];
        if (p && p->driver) {
            driver = p->driver;
            float (*mtx)[4] = driver->GetKartRootMtx();
            float z, y, x;
            x = mtx[0][3];
            y = mtx[1][3];
            z = mtx[2][3];
            p->rankDifference = driver->rank - player->rank;
            p->waypoint = g_pathSystem->cursor.FindNearest(0, x, y, z, 400.0f);
            p->nearestKart = -1;
            p->nearestDriver = 0;
            p->distanceSquared = 1000000.0f;
            p->distanceSquared *= p->distanceSquared;
            p->distanceSquared *= 3.0f;
            Vec pos;
            SetVec(&pos, x, y, z);
            for (int j = 0; j < 8; ++j) {
                AIPairRecord *other = &g_aiPairRecords[j];
                if (p != other && other->driver) {
                    float (*m)[4] = other->driver->GetKartRootMtx();
                    Vec v;
                    float y = m[1][3], z = m[2][3], x = m[0][3];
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
/* Both karts' progress as waypoint + (total laps - lap) * waypoints per lap. */
static inline void FrameRaceProgress(KartDriver *player, int waypoint, KartDriver *rival,
    AIPairRecord *record, int &playerProgress, int &rivalProgress) {
    int count = g_pathSystem->cursor.GetTotalCount();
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
/* Once a frame in GP, against the last-placed player kart (car): starts the
 * near-player timer of the kart closest to it, sets useBoost when that player
 * leads 2nd place by GetLeadGap or more and useBrake when it is 6th and
 * GetTrailGap or more behind 5th, and gives the group bonus to the karts that
 * just came within the rule's radius when more than its minCount are there. */
void clEnemyThinkBoxGrandPrix::Update() {
    float distance;
    int maxFrames = g_aiStartPhaseFrames;
    ++this->frame;
    if (maxFrames < this->frame) this->frame = maxFrames;
    KartDriver *player = this->car->GetDriver();
    float (*mtx)[4] = player->GetKartRootMtx();
    float px = mtx[0][3], py = mtx[1][3], pz = mtx[2][3];
    int pairIndex;
    FrameUpdatePairs(pairIndex, player, px, py, pz);
    int waypoint;
    if (this->selectedKart < 0)
        waypoint = g_pathSystem->cursor.FindNearest(0, px, py, pz, 400.0f);
    else
        waypoint = g_aiPairRecords[this->selectedKart].waypoint;
    {
        int nearest = -1;
        Vec3c pos(mtx[0][3], mtx[1][3], mtx[2][3]);
        distance = 10000000.0f;
        for (int i = 0; i < 8; ++i) {
            AIPairRecord *p = &g_aiPairRecords[i];
            if (p && p->driver && p->driver != player && p->nearPlayerTimer >= 0) {
                float (*m)[4] = p->driver->GetKartRootMtx();
                float y = m[1][3], x = m[0][3], z = m[2][3];
                Vec3c v(x, y, z);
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
            GPSpeedParams *t = GetEnemyParam()->GetKartTuningGPSpeedParams(cup, round, nearest);
            if (p->nearPlayerTimer == 0) p->nearPlayerTimer = (int)(60.0f * t->duration);
            p->nearPlayerDistSq = distance;
        } else {
            for (int i = 0; i < 8; ++i) {
                AIPairRecord *p = &g_aiPairRecords[i];
                if (p->nearPlayerTimer > 0) p->nearPlayerTimer = 0;
                p->nearPlayerDistSq = 0.0f;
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
            if (clEnemyParam4Player::Get()->GetLeadGap() <= 10.0f * (float)playerProgress -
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
            if (clEnemyParam4Player::Get()->GetTrailGap() <= 10.0f * (float)rivalProgress -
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

static inline float TuningFactor(int kart) {
    int cup;
    int round;
    round = g_roundIndex;
    cup = g_cupId;
    return GetEnemyParam()->GetKartTuningSpeedFactor(cup, round, kart);
}
static inline float StartSpeed(int kart) {
    return 10.0f * (1000.0f * TuningFactor(kart));
}
extern "C"{
#include "game/Rand.h"
}
static inline int *ItemList(int kart) {
    int mode;
    int *items;
    int round;
    int cup;
    cup = g_cupId;
    round = g_roundIndex;
    mode = g_gameMode;
    items = GetEnemyParam()->GetItemList(mode, cup, round, kart);
    return items;
}
/* Before the start a computer kart holds its tuning's start speed; after it,
 * CalcTargetSpeed. An item box hit gives it an item from its list. */
void clEnemyThinkBoxGrandPrix::UpdateKart(int kart) {
    clEnemyThink *ctrl = g_enemyThinks[kart];
    if (ctrl == 0) return;
    if (!IsRaceStarted()) {
        float speed = StartSpeed(kart);
        ctrl->SetTargetSpeed(speed, speed);
    } else {
        CalcTargetSpeed(kart);
    }
    ctrl->TimedUpdate();
    if (ctrl->HasItemBoxHit()) {
        ctrl->SetItemBoxHit(0);
        int *items = ItemList(kart);
        int *p = items;
        int count = 0;
        while (*p > -1) {
            ++p;
            ++count;
        }
        ctrl->SetPendingItem(items[ReplayRandCursor_Advance(items, count, 0)]);
    }
}

extern "C" {
#include "MSL_C/arith.h"
static inline void SetInitialSpeed(int kart) {
    clEnemyThink *ctrl = g_enemyThinks[kart];
    int cup = g_cupId;
    int round = g_roundIndex;
    float min = GetEnemyParam()->GetBaseSpeedMin(cup, round);
    float max = GetEnemyParam()->GetBaseSpeedMax(cup, round);
    float scale = EnemyParam_GetKartSpeedScales()[kart];
    min *= scale;
    max *= scale;
    ctrl->SetSpeed(min, max);
}
inline float clEnemyThink::LapBonus(int kart) {
    int lap;
    int rank = GetDriver()->rank;
    lap = GetDriver()->lap;
    {
        int difference = GetWaypointIndex();
        return AI_CalcLapSpeedBonus(kart, g_totalLaps - lap, difference, rank);
    }
}
inline float clEnemyThinkBoxInterface::DistanceBonus(clEnemyThink *ctrl, int kart) {
    int rank = ctrl->GetDriver()->rank;
    return AI_CalcDistanceSpeedBonus(kart, car->GetDriver()->rank, rank);
}
/* While the kart's near-player timer runs it gets the "ahead" bonus when it is
 * ahead of the player and within aheadDistance, the "behind" one when behind.
 * Once the ahead timer runs out the kart rests for a quarter of the duration
 * (the timer counts up from minus that). */
static inline float NearPlayerBonus(AIPairRecord *record, int kart) {
    if (record->nearPlayerTimer > 0) {
        GPSpeedParams *params = GetEnemyParam()->GetKartTuningGPSpeedParams(g_cupId, g_roundIndex, kart);
        if (record->rankDifference < 0) {
            float distance;
            --record->nearPlayerTimer;
            if (record->nearPlayerTimer <= 0) record->nearPlayerTimer = -(int)(60.0f * (0.25f * params->duration));
            distance = 10.0f * (1000.0f * params->aheadDistance);
            if (distance * distance < record->nearPlayerDistSq) return 0.0f;
            return params->aheadA + params->aheadB;
        } else {
            float distance = 10.0f * (1000.0f * params->behindDistance);
            if (distance * distance < record->nearPlayerDistSq) return 0.0f;
            return params->behindA + params->behindB;
        }
    } else {
        if (record->nearPlayerTimer < 0) ++record->nearPlayerTimer;
        record->nearPlayerDistSq = 0.0f;
        return 0.0f;
    }
}
static float CatchUpBonus(clEnemyThinkBoxGrandPrix *self, AIPairRecord *record, AIPairRecord *other);
static float HoldBackBonus(clEnemyThinkBoxGrandPrix *self, AIPairRecord *record, AIPairRecord *other);
}
/* The kart's speed range this frame: the base range during the start phase,
 * then the base range plus the near-player, pacing, lap, item, distance and
 * group bonuses. Pacing is against the first computer kart ahead (player karts
 * in between are skipped); with only players ahead it catches up to the leader.
 * Note: CatchUpBonus / HoldBackBonus add their bonus only on the frame the pace
 * state starts; for the rest of paceTimer they give 0. */
void clEnemyThinkBoxGrandPrix::CalcTargetSpeed(int kart) {
    AIPairRecord *record = &g_aiPairRecords[kart];
    if (this->frame < g_aiStartPhaseFrames) {
        SetInitialSpeed(kart);
        record->paceState = AI_PACE_HOLD_BACK;
        record->paceTimer = 1;
    } else {
        clEnemyThink *ctrl = g_enemyThinks[kart];
        clEnemyParam *param = GetEnemyParam();
        int cup;
        int round;
        float min = param->GetBaseSpeedMin(cup = g_cupId, round = g_roundIndex);
        float max = param->GetBaseSpeedMax(cup, round);
        float bonus = NearPlayerBonus(record, kart);
        int rank;
        KartDriver *driver;
        int candidateRank;
        int targetRank;
        int i;
        int distance;
        AIPairRecord *base;
        min += bonus;
        max += bonus;
        rank = record->driver->rank;
        if (rank > 0) {
            AIPairRecord *other = 0;
            distance = 1;
            i = 0;
            base = g_aiPairRecords;
            while (i < 8) {
                other = &base[i];
                driver = other->driver;
                if (driver && (candidateRank = driver->rank, targetRank = rank - distance, targetRank == candidateRank)) {
                    if (driver->slot < 0 || driver->slot > 3) break;
                    if (candidateRank == 0) {
                        bonus = CatchUpBonus(this, record, other);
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
            if (record->paceState == AI_PACE_FREE) {
                if (!other)
                    record->paceTimer = -1;
                else if (!other->driver->itemBus->HasOrHadFlag(~(unsigned long long)0)) {
                    int separation = abs(record->waypoint - other->waypoint);
                    if (separation < this->followDistance) {
                        bonus = HoldBackBonus(this, record, other);
                        min += bonus;
                        max += bonus;
                    }
                    if (this->followDistance < separation) {
                        bonus = CatchUpBonus(this, record, other);
                        min += bonus;
                        max += bonus;
                    }
                } else
                    record->paceTimer = -1;
            }
            if (record->paceTimer > 0) {
                --record->paceTimer;
                if (record->paceTimer <= 0) {
                    record->paceState = AI_PACE_FREE;
                    record->paceTimer = -1;
                }
            }
        }
        bonus = ctrl->LapBonus(kart);
        max += bonus;
        min += bonus;
        bonus = CalcItemSpeedBonus(kart, min, max);
        min += bonus;
        max += bonus;
        bonus = DistanceBonus(ctrl, kart);
        min += bonus;
        max += bonus;
        bonus = record->speedBonus;
        min += bonus;
        max += bonus;
        UpdateItemUseLogic(kart);
        ctrl->SetSpeed(min, max);
    }
}
/* ASSUMED function boundaries: CatchUpBonus and HoldBackBonus. The float
 * pool has 2.4 and the int-to-float constant, then 4.2, in front of
 * CalcTargetSpeed's own 60 and 0.25, so the two bonuses were ordinary
 * functions defined after it (-inline deferred compiles the file from the
 * bottom up, automatic inlining expands them, the linker drops the copies).
 * The catch-up factor has the bits of 2.4f * 1.75f, not of 4.2f; that product is
 * ASSUMED too.
 *
 * CatchUpBonus starts catching up for 240 frames: + 4.2 per waypoint past
 * followDistance. HoldBackBonus starts holding back for 120 frames: - 2.4 per
 * waypoint. */
static float CatchUpBonus(clEnemyThinkBoxGrandPrix *self, AIPairRecord *record, AIPairRecord *other) {
    int delta;
    float bonus;
    if (record->paceState != AI_PACE_FREE) return 0.0f;
    record->paceState = AI_PACE_CATCH_UP;
    record->paceTimer = 240;
    delta = abs(record->waypoint - other->waypoint) - self->followDistance;
    bonus = 2.4f * 1.75f * (float)delta;
    if (bonus < 0.0f) bonus = -bonus;
    return bonus;
}
static float HoldBackBonus(clEnemyThinkBoxGrandPrix *self, AIPairRecord *record, AIPairRecord *other) {
    int delta;
    float bonus;
    if (record->paceState != AI_PACE_FREE) return 0.0f;
    record->paceState = AI_PACE_HOLD_BACK;
    record->paceTimer = 120;
    delta = abs(record->waypoint - other->waypoint) - self->followDistance;
    bonus = 2.4f * (float)delta;
    if (0.0f < bonus) bonus = -bonus;
    return bonus;
}

extern "C" {
/* Rubber-banding on the last player kart's state: + boost bonus while that
 * player leads, - brake penalty while it trails; slower for a while after it
 * bonks or is struck by an item (and the kart holds its items at least
 * AI_GetHitCooldown frames). Note: boostTimer and hitTimer belong to the think
 * box, so with several computer karts they count down once per kart a frame. */
float clEnemyThinkBoxGrandPrix::CalcItemSpeedBonus(int kart, float min, float max) {
    ItemEffectBus *status;
    clEnemyThink *kartObj;
    clEnemyParam4Player *param;
    float bonus;
    kartObj = g_enemyThinks[kart];
    param = clEnemyParam4Player::Get();
    status = car->GetDriver()->itemBus;
    bonus = 0.0f;
    if (useBoost) {
        bonus += param->GetBoostBonus();
    }
    if (useBrake) {
        bonus -= param->GetBrakePenalty();
    }
    if (status->bonkPending && boostTimer <= 0) {
        boostTimer = param->GetBonkPenaltyFrames();
        boostPenalty = param->GetBonkPenalty();
    }
    if (boostTimer > 0) {
        bonus -= boostPenalty;
        boostTimer--;
        if (boostTimer <= 0) {
            boostTimer = 0;
            boostPenalty = 0.0f;
        }
    }
    if (status->HasOrHadFlag(ITEMFX_ITEM_STRUCK) && hitTimer <= 0) {
        hitTimer = param->GetHitPenaltyFrames();
        hitPenalty = param->GetHitPenalty();
    }
    if (status->HasOrHadFlag(ITEMFX_ITEM_STRUCK)) {
        int cooldown = AI_GetHitCooldown(kart);
        if (cooldown > 0 && kartObj->hitTimer < cooldown) {
            kartObj->hitTimer = cooldown;
        }
    }
    if (hitTimer > 0) {
        bonus -= hitPenalty;
        hitTimer--;
        if (hitTimer <= 0) {
            hitTimer = 0;
            hitPenalty = 0.0f;
        }
    }
    return bonus;
}
}

extern "C"{
#include "game/ItemUnlockGrid.h"
}
static inline void Decrement(int timer, int &result) {
    result = timer;
    if (timer > 0) result = timer - 1;
}
/* Whether a GP computer kart uses its item now: when its item timer has run
 * out (any target), or when the last player kart is in the item's reach and the
 * rank's chance roll succeeds (a failed roll waits 120 frames). Nothing while
 * a rule (laps left, waypoint index) forbids items or after a hit. Item
 * categories 1-4 are used on the kart itself. */
void clEnemyThinkBoxInterface::UpdateItemUseLogic(int kart) {
    clEnemyThink *ctrl = g_enemyThinks[kart];
    int rank;
    int laps;
    int difference;
    laps = g_totalLaps - ctrl->GetDriver()->lap;
    difference = ctrl->GetWaypointIndex();
    rank = ctrl->GetDriver()->rank;
    if (!AI_CheckItemSuppression(kart, laps, difference)) return;
    int hitTimer;
    Decrement(ctrl->hitTimer, hitTimer);
    ctrl->hitTimer = hitTimer;
    if (!ctrl->HasItem()) return;
    int timer;
    Decrement(ctrl->itemTimer, timer);
    ctrl->itemTimer = timer;
    if (hitTimer > 0) return;
    int use = 0;
    KartDriver *target = ctrl->GetDriver();
    if (timer <= 0) {
        use = 1;
    } else {
        Vec from;
        Vec to;
        ctrl->GetDriver()->GetJObjRootIfReady()->GetJObjPositionVec(&from);
        float yaw = ctrl->GetYaw();
        car->GetDriver()->GetJObjRootIfReady()->GetJObjPositionVec(&to);
        if (AI_CheckTargetInRange(ctrl->GetItemType(), from, to, yaw)) {
            if (AI_RollItemUseProbability(rank)) {
                use = 1;
                target = car->GetDriver();
            } else {
                ctrl->hitTimer = 120;
                return;
            }
        }
    }
    if (use) {
        switch (Item_GetCategory(ctrl->GetItemType())) {
        case 1:
        case 2:
        case 3:
        case 4:
            ctrl->SetItemTarget(ctrl->GetDriver());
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
        ctrl->SetItemTarget(target);
    }
}

extern "C" {
/* With the zero vector defined here, Update matches only with this. */
/* FrameUpdatePairs for the linked games, without the rank difference. */
static inline void UpdateRecord(AIPairRecord *record, AIPairRecord *base, Vec *player, float pz) {
    if (record && record->driver) {
        float (*m)[4] = record->driver->GetKartRootMtx();
        float z, y, x;
        AIPairRecord *other;
        int i;
        Vec from;
        x = m[0][3];
        y = m[1][3];
        z = m[2][3];
        record->waypoint = g_pathSystem->cursor.FindNearest(0, x, y, z, 400.0f);
        record->nearestKart = -1;
        record->nearestDriver = 0;
        record->distanceSquared = 1000000.0f;
        record->distanceSquared *= record->distanceSquared;
        record->distanceSquared *= 3.0f;
        SetVec(&from, x, y, z);
        for (i = 0, other = base; i < 8; ++i, ++other) {
            if (record != other && other->driver) {
                float (*n)[4] = other->driver->GetKartRootMtx();
                Vec to;
                float distance;
                float ny = n[1][3];
                float nz = n[2][3];
                float nx = n[0][3];
                to.x = nx;
                to.y = ny;
                to.z = nz;
                distance = PSVECSquareDistance(&to, &from);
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
/* ClassifyRecord's result: whether the kart gets the group bonus this frame.
 * It does when it has just come within range or already had it. */
enum GroupBonusState {
    GROUP_OUT = 0,     /* out of range (or no kart) */
    GROUP_NO_BONUS = 1,
    GROUP_BONUS = 2
};
static inline void ClassifyRecord(AIPairRecord *record, float range, int *count, int *result) {
    *result = GROUP_OUT;
    if (record && record->driver) {
        unsigned char active = record->inSpeedRange;
        float previous = record->speedBonus;
        record->speedBonus = 0.0f;
        record->inSpeedRange = 0;
        if (record->playerDistance < range) {
            ++*count;
            if (!active)
                *result = GROUP_BONUS;
            else
                *result = GROUP_NO_BONUS;
            if (0.0f != previous) *result = GROUP_BONUS;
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
static inline void UpdateRecords(int &i, AIPairRecord *base, Vec *position, float bonus, float pz) {
    for (i = 0; i < 8; ++i) {
        AIPairRecord *record = &base[i];
        record->speedBonus = bonus;
        UpdateRecord(record, base, position, pz);
    }
}
static inline float GetRangeSq(int setting) { float range = GroupBonusRule_GetRadius(setting); range *= range; return range; }
}
/* The hosting cabinet's frame: refresh the pair records and hand out the group bonus. */
void clEnemyThinkBoxVSsvr::Update() {
    KartDriver *player;
    AIPairRecord *base;
    AIPairRecord *record;
    int i;
    /* fakematch (cast): the frame limit borrows base's register. natural: `int
     * maxFrames = g_aiStartPhaseFrames;` as in the GP box's Update, 5 lines
     * off, base and record change registers. 12-28: all orders of the four
     * locals. */
    base = (AIPairRecord *)g_aiStartPhaseFrames;
    ++this->frame;
    if ((int)base < this->frame) this->frame = (int)base;
    if (GetPlayerCarObject())
        player = (GetPlayerCarObject())->GetDriver();
    else
        player = 0;
    Vec position = {0.0f, 0.0f, 0.0f};
    if (player) {
        position.x = player->GetKartRootMtx()[0][3];
        position.z = player->GetKartRootMtx()[2][3];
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
                    if (base && states[i] == GROUP_BONUS) base->speedBonus = bonus;
                }
            }
        } else {
            for (i = 0, record = base; i < 8; ++i, ++record) ResetSpeedBonus(record);
        }
    }
}

static inline int ItemAt(const int *items, unsigned int index) {
    return items[index];
}
/* The host runs the computer karts and writes their position, yaw, item use
 * and granted item to g_aiItemSlots for the other cabinets. Note: every kart
 * draws from kart 0's item list. */
void clEnemyThinkBoxVSsvr::UpdateKart(int kart) {
    clEnemyThink *ctrl = g_enemyThinks[kart];
    if (!ctrl) return;
    AIItemSlot_SetItemUse(kart, -1);
    if (!IsRaceStarted()) {
        float speed = StartSpeed(kart);
        ctrl->SetTargetSpeed(speed, speed);
    } else {
        CalcTargetSpeed(kart);
    }
    AIItemSlot_SetPosition(kart, ctrl->GetPosition());
    g_aiItemSlots[kart].speed = ctrl->GetYawF();
    g_aiItemSlots[kart].accel = ctrl->GetMatrixYaw();
    ctrl->TimedUpdate();
    int item = -1;
    if (ctrl->HasItemBoxHit()) {
        ctrl->SetItemBoxHit(0);
        if (ctrl->IsItemIdle()) {
            if (ctrl->GetDriver()->CanReceiveItem(1)) {
                int *items = ItemList(0);
                int *p = items;
                int count = 0;
                while (*p > -1) {
                    ++p;
                    ++count;
                }
                item = ItemAt(items, ReplayRandCursor_Advance(items, count, 0));
                ctrl->SetPendingItem(item);
            }
        }
    }
    AIItemSlot_SetGrantedItem(kart, item);
}

/* Like the GP version without pacing and item bonuses, against the last player
 * kart, or the first one if another computer DK is ahead (meant so).
 * Bug: the check compares the kart's own rank with itself, so it is never true. */
void clEnemyThinkBoxVSsvr::CalcTargetSpeed(int kart) {
    clEnemyThink *ctrl;
    AIPairRecord *record;
    clEnemyParam *param;
    int cup;
    int drank;
    int round;
    unsigned char usePrimary;
    int i;
    KartDriver *reference;
    float bonus;
    float min;
    float max;
    if (this->frame < g_aiStartPhaseFrames) {
        SetInitialSpeed(kart);
    } else {
        ctrl = g_enemyThinks[kart];
        record = &g_aiPairRecords[kart];
        param = GetEnemyParam();
        min = param->GetBaseSpeedMin(cup = g_cupId, round = g_roundIndex);
        max = param->GetBaseSpeedMax(cup, round);
        drank = ctrl->GetDriver()->rank;
        usePrimary = 1;
        for (i = 0; i < 8; ++i) {
            clEnemyThink *other = g_enemyThinks[i];
            if (other && ctrl != other) {
                if (other->GetDriver()->chara == CHARA_DK) {
                    if (drank < ctrl->GetDriver()->rank) usePrimary = 0;
                }
            }
        }
        if (usePrimary)
            reference = this->car->GetDriver();
        else
            reference = this->partnerCar->GetDriver();
        bonus = AI_CalcDistanceSpeedBonus(kart, reference->rank, drank);
        min += bonus;
        max += bonus;
        bonus = ctrl->LapBonus(kart);
        min += bonus;
        max += bonus;
        DecideAndUseItem(kart);
        bonus = record->speedBonus;
        min += bonus;
        max += bonus;
        ctrl->SetSpeed(min, max);
    }
}

extern "C"{
/* UpdateItemUseLogic for the host: the target is the nearest kart, and the
 * use and target are published in g_aiItemSlots. */
void clEnemyThinkBoxInterface::DecideAndUseItem(int kart) {
    clEnemyThink *ctrl = g_enemyThinks[kart];
    AIPairRecord *record = &g_aiPairRecords[kart];
    int decisionValue;
    Decrement(ctrl->hitTimer, decisionValue);
    ctrl->hitTimer = decisionValue;
    if (ctrl->HasItem()) {
        int timer;
        Decrement(ctrl->itemTimer, timer);
        ctrl->itemTimer = timer;
        if (decisionValue <= 0) {
            int laps = g_totalLaps - ctrl->GetDriver()->lap;
            int use;
            int difference = ctrl->GetWaypointIndex();
            KartDriver *target;
            decisionValue = ctrl->GetDriver()->rank;
            use = 0;
            target = ctrl->GetDriver();
            if (AI_CheckItemSuppression(kart, laps, difference)) {
                if (timer <= 0)
                    use = 1;
                else if (record->nearestDriver) {
                    Vec from, to;
                    float yaw;
                    ctrl->GetDriver()->GetJObjRootIfReady()->GetJObjPositionVec(&from);
                    yaw = ctrl->GetYaw();
                    record->nearestDriver->GetJObjRootIfReady()->GetJObjPositionVec(&to);
                    if (AI_CheckTargetInRange(ctrl->GetItemType(), from, to, yaw)) {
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
                switch (Item_GetCategory(ctrl->GetItemType())) {
                case 1:
                case 2:
                case 3:
                case 4:
                    ctrl->SetItemTarget(ctrl->GetDriver());
                    AIItemSlot_SetItemTarget(kart, ctrl->GetDriver()->raceSlot);
                    return;
                case 5:
                case 6:
                case 7: break;
                case 9: break;
                default: break;
                }
                ctrl->SetItemTarget(target);
                AIItemSlot_SetItemTarget(kart, target->raceSlot);
            }
        }
    }
}
}

extern "C" {
typedef Vec AIVec;
/* The nearest other kart of record (into record), with p as scratch. */
static inline void FindNearestKart(AIPairRecord *record, AIPairRecord *base, const AIVec *pos, AIVec *p) {
    AIPairRecord *other;
    int j;
    float (*m)[4];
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
            m = other->driver->GetKartRootMtx();
            px = m[0][3];
            py = m[1][3];
            pz = m[2][3];
            p->x = px;
            p->y = py;
            p->z = pz;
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
/* A client cabinet's frame: only waypoints and nearest karts; the host decides the rest. */
void clEnemyThinkBoxVScli::Update() {
    AIPairRecord *record;
    AIPairRecord *base;
    int i;
    AIVec p;
    AIVec pos;
    /* fakematch (cast): as in clEnemyThinkBoxVSsvr::Update. natural: 4 lines
     * off, base and the loop's record change registers. 12-28: 600 forms of
     * the locals, the loop and the position. */
    base = (AIPairRecord *)g_aiStartPhaseFrames;
    this->frame++;
    if ((int)base < this->frame) this->frame = (int)base;
    base = g_aiPairRecords;
    for (i = 0; i < 8; ++i) {
        record = &base[i];
        if (record && record->driver) {
            float (*m)[4] = record->driver->GetKartRootMtx();
            float x = m[0][3];
            float y = m[1][3];
            float z = m[2][3];
            record->waypoint = g_pathSystem->cursor.FindNearest(0, x, y, z, 400.0f);
            SetVec(&pos, x, y, z);
            FindNearestKart(record, base, &pos, &p);
        }
    }
}

/* A client copies each computer kart's position, yaw and granted item from
 * the host's g_aiItemSlots. */
void clEnemyThinkBoxVScli::UpdateKart(int kart) {
    clEnemyThink *ctrl = g_enemyThinks[kart];
    int target;
    if (ctrl == 0) {
        return;
    }
    if (!IsRaceStarted()) {
        float speed = StartSpeed(kart);
        ctrl->SetTargetSpeed(speed, speed);
    } else {
        CalcTargetSpeed(kart);
    }
    ctrl->SetPosition(AIItemSlot_GetEntry(kart)->pos);
    ctrl->SetYaw(g_aiItemSlots[kart].speed);
    ctrl->SetMatrixYaw(g_aiItemSlots[kart].accel);
    ctrl->TimedUpdate();
    target = AIItemSlot_GetGrantedItem(kart);
    if (target != -1) {
        ctrl->SetPendingItem(target);
    }
}

/* The client's speed range (distance and lap bonuses), and the item target the host chose. */
void clEnemyThinkBoxVScli::CalcTargetSpeed(int kart) {
    clEnemyThink *ctrl;
    AIPairRecord *record;
    clEnemyParam *param;
    int cup;
    int round;
    float bonus;
    float min;
    float max;
    if (this->frame < g_aiStartPhaseFrames) {
        SetInitialSpeed(kart);
    } else {
        ctrl = g_enemyThinks[kart];
        record = &g_aiPairRecords[kart];
        param = GetEnemyParam();
        min = param->GetBaseSpeedMin(cup = g_cupId, round = g_roundIndex);
        max = param->GetBaseSpeedMax(cup, round);
        bonus = DistanceBonus(ctrl, kart);
        min += bonus;
        max += bonus;
        bonus = ctrl->LapBonus(kart);
        min += bonus;
        max += bonus;
        if (AIItemSlot_GetItemUse(kart) != -1) {
            g_enemyThinks[kart]->SetItemTarget(RaceSlot_GetDriverPtr(AIItemSlot_GetItemTarget(kart)));
        }
        bonus = record->speedBonus;
        min += bonus;
        max += bonus;
        ctrl->SetSpeed(min, max);
    }
}

