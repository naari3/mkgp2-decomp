/* PathManager: the path manager of a race (cursor at 0, eight participants),
 * 0x8003B314..0x8003D2FC. */
extern "C" {
#include "game/types/RaceContextSlot.h"
#include "game/PathManager.h"
#include "game/types/clCarObject.h"
#include "game/GameIds.h"
#include "game/PathManager_UpdateAllPrivate.h"
#include "game/types/PathCursor.h"
#include "game/types/PathEntry.h"
#include "game/types/PathManager.h"

/* Set by SceneFlow while the attract demo runs (.sbss 0x806D1048). */
unsigned char g_playDemoActive;

#include "game/PathCursor.h"

#include "game/KartItem.h"

static inline int FindNode(PathCursor &cursor, PathEntry *e, int start, int from, int to) {
    return cursor.FindBestAhead(start, from, to, *e->px, *e->py, *e->pz, &e->distance);
}
#define NORMAL() do { if (e->lap >= 0) node = FindNode(this->cursor, e, e->node, -2, 4); else node = FindNode(this->cursor, e, e->node, 0, 4); } while (0)
#define RANGE(lo, hi) (e->node >= (lo) && e->node <= (hi))

/* One sixtieth of a second: the time a frame adds to a lap. */
#define FRAME_TIME (1.0f / 60.0f)

#include "game/MathInline.h"

}

extern "C" {
#include "MSL_C/arith.h"

}

/* Defined below. */
extern "C" unsigned char Math_Segment2DIntersect(float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy, float *outT, float *outPos);
float Point_Distance(float ax, float ay, float az, float bx, float by, float bz);

/* PathManager::PathManager @ 0x8003D1F4. The path
 * manager embeds the path cursor at offset 0 (PathManager.h
 * has the layout). */
PathManager::PathManager(Waypoint *path, clCarObject *car, KartDriver *driver, float *x, float *y, float *z) : cursor(0)
{
    DetachAll();
    DetachAll();
    cursor.ResetToPath(path);
    if (x != 0) {
        RegisterCarObject(x, y, z, car, driver, 0);
    }
}

/* 0x8003D158: detaches all eight karts first. */
PathManager::~PathManager()
{
    DetachAll();
}

/* PathManager::RegisterCarObject @ 0x8003CF44: claim a path participant slot
 * (first free one when slot == -1) for a car and reset its progress.
 * The free-slot search is a plain loop; mwcc fully unrolls it. */
int PathManager::RegisterCarObject(float *px, float *py, float *pz, clCarObject *car, KartDriver *kart, int slot)
{
    PathEntry *e;

    if (cursor.HasPathLoaded() == 0) {
        return -1;
    }
    if (slot == -1) {
        int i;
        for (i = 0; i < PATH_KARTS; i++) {
            if (this->entries[i].node < 0) {
                slot = i;
                break;
            }
        }
    }
    if (slot == -1) {
        return -1;
    }
    e = &this->entries[slot];
    this->bonusLap = 0;
    e->node = cursor.FindBestAhead(0, 0, 3, *px, *py, *pz, &e->distance);
    e->unused08 = 0;
    e->px = px;
    e->py = py;
    e->pz = pz;
    e->previous[0] = *px;
    e->previous[1] = *py;
    e->previous[2] = *pz;
    e->maxNode = 0;
    e->unused74 = 0;
    e->unused94 = 0;
    e->unused44 = 0;
    e->crossedEnd = 1;
    e->progress = 0;
    e->maxProgress = cursor.GetTotalCount();
    e->lap = -1;
    e->rank = -1;
    e->unused5C = -1;
    e->unused60 = 1;
    e->bestLap = 0.0f;
    e->rankImproved = 0;
    e->totalTime = 0.0f;
    e->unused78 = 0;
    e->pathVariant = 0;
    e->item = car;
    e->kart = kart;
    for (int i = 0; i < 10; i++) {
        e->lapTimes[i] = 0.0f;
    }
    if (kart != 0) {
        kart->SetParticipantIndex(slot);
    }
    return slot;
}

/* 0x8003CEE4: forget the path node of kart `kart` (0..7). */
void PathManager::ResetCursorForKart(int kart)
{
    if (cursor.HasPathLoaded() && kart >= 0 && kart < PATH_KARTS) {
        entries[kart].node = -1;
    }
}

/* 0x8003CDD8: progress of kart a minus kart b, in path nodes. */
int PathManager::CompareKartProgress(int a, int b)
{
    int lapA;
    int lapB;
    int nodeA;
    int nodeB;

    if (a == b) {
        return -1;
    }
    lapA = entries[a].lap + 1;
    nodeA = entries[a].node;
    lapB = entries[b].lap + 1;
    nodeB = entries[b].node;
    if (lapA == 0) {
        lapA = 0;
        nodeA = 0;
    }
    if (lapB == 0) {
        lapB = 0;
        nodeB = 0;
    }
    if (entries[a].maxProgress > cursor.GetTotalCount() - 10 && nodeA < 10) {
        nodeA += cursor.GetTotalCount();
    }
    if (entries[b].maxProgress > cursor.GetTotalCount() - 10 && nodeB < 10) {
        nodeB += cursor.GetTotalCount();
    }
    return abs(nodeA + lapA * cursor.GetTotalCount()) - abs(nodeB + lapB * cursor.GetTotalCount());
}

/* The distance between the karts of two entries; -1 without a path. */
inline float PathManager::Distance(int a, int b)
{
    if (!cursor.HasPathLoaded()) return -1.0f;
    return Point_Distance(*entries[a].px, *entries[a].py, *entries[a].pz, *entries[b].px, *entries[b].py, *entries[b].pz);
}

/* Puts the kart on the first node of its lap segment (1, or the other one). */
inline void PathEntry::SetSegmentNode(int segment, int first, int second, int reverseFirst, int reverseSecond) {
    if (g_reverseRoundFlag == 0) {
        if (segment == 1) node = first; else node = second;
    } else {
        if (segment == 1) node = reverseFirst; else node = reverseSecond;
    }
}

/* Once a frame, for every kart on the path: moves its entry to the node it
 * is nearest (searching a few nodes ahead and behind; near the forks of the
 * PC, RB, KP and YI courses it searches further or jumps to a branch),
 * keeping its progress and furthest node. A kart that crosses the finish
 * line after nearly a whole lap starts a lap (in versus the other cabinets
 * take the host's lap counts): its lap time and best lap, the timer bonus
 * for the first cabinet kart on each new lap, and on the last lap its
 * finish. Then ranks the karts still racing by lap, progress and distance,
 * and plays the player's kart a sound for a gained place (see the sic
 * below). Returns the number of karts on the path, -1 without a path. */
int PathManager::UpdateAll()
{
    int node;
    PathEntry *e;
    int count;
    int i;
    float *finish;
    PathEntry *own;
    float u[3], t;

    finish = GetFinishLineSegment();
    if (!this->cursor.HasPathLoaded()) return -1;
    if (g_gameMode == GAMEMODE_VS) {
        for (count = 0; count < PATH_KARTS; count++) {
            own = &this->entries[count];
            if (own->kart) {
                if (own->kart->GetSlot() == GetDisplayBufferIndex()) break;
            }
        }
    } else own = &this->entries[0];
    count = 0;
    for (i = 0; i < PATH_KARTS; i++) {
        e = &this->entries[i];
        if (e->node < 0) continue;
        if (e->pathVariant != e->kart->lapSegment) {
            int variant = e->kart->lapSegment;
            if (g_cupId == CUP_PC && g_longRoundFlag == 1) {
                e->SetSegmentNode(variant, 0x2E, 0x65, 0xE, 0x47);
            }
            if (g_cupId == CUP_RB_CHALLENGE || (g_cupId == CUP_RB && g_longRoundFlag == 0)) {
                e->SetSegmentNode(variant, 0x38, 0xB7, 0x47, 0x141);
            }
            if (g_cupId == CUP_RB && g_longRoundFlag == 1) {
                e->SetSegmentNode(variant, 0x3B, 0xA3, 0x24, 0x82);
            }
            e->pathVariant = variant;
        }
        if (g_cupId == CUP_RB_CHALLENGE || (g_cupId == CUP_RB && g_longRoundFlag == 0)) {
            if (g_reverseRoundFlag == 0) {
                if (RANGE(0x38,0x3E)) node = FindNode(this->cursor, e, e->node,0,4);
                else if (RANGE(0xB7,0xC1)) node = FindNode(this->cursor, e, e->node,0,4);
                else NORMAL();
            } else {
                if (RANGE(0x47,0x4D)) node = FindNode(this->cursor, e, e->node,0,4);
                else if (RANGE(0x141,0x147)) node = FindNode(this->cursor, e, e->node,0,4);
                else NORMAL();
            }
        } else if (g_cupId == CUP_RB && g_longRoundFlag == 1) {
            if (g_reverseRoundFlag == 0) {
                if (RANGE(0x3A,0x40)) node = FindNode(this->cursor, e, e->node,0,4);
                else if (RANGE(0xA2,0xA8)) node = FindNode(this->cursor, e, e->node,0,4);
                else if (RANGE(0x69,0xA2)) node = FindNode(this->cursor, e, e->node,0,5);
                else NORMAL();
            } else {
                if (RANGE(0x23,0x29)) node = FindNode(this->cursor, e, e->node,0,4);
                else if (RANGE(0x81,0x87)) node = FindNode(this->cursor, e, e->node,0,4);
                else if (RANGE(0x32,0x78)) node = FindNode(this->cursor, e, e->node,0,5);
                else NORMAL();
                if (node >= e->node) { if (node == 0x64) node++; }
                else { if (node == 0x64) node--; }
            }
        } else if (g_cupId == CUP_KP) {
            if (g_longRoundFlag == 0) {
                if (RANGE(0x1E,0x37)) node = FindNode(this->cursor, e, e->node,0,5); else NORMAL();
            } else {
                if (RANGE(0x1E,0x37)) node = FindNode(this->cursor, e, e->node,0,5); else NORMAL();
            }
        } else if (g_cupId == CUP_PC && g_longRoundFlag == 1) {
            if (g_reverseRoundFlag == 0) {
                if (RANGE(0x2E,0x34)) node = FindNode(this->cursor, e, e->node,0,4);
                else if (RANGE(0x65,0x6B)) node = FindNode(this->cursor, e, e->node,0,4);
                else NORMAL();
            } else {
                if (RANGE(0xE,0x14)) node = FindNode(this->cursor, e, e->node,0,4);
                else if (RANGE(0x47,0x4D)) node = FindNode(this->cursor, e, e->node,0,4);
                else NORMAL();
            }
        } else if (g_cupId == CUP_YI) {
            if (g_longRoundFlag == 0) {
                if (g_reverseRoundFlag == 0) {
                    if (RANGE(0x5C,0x60)) node = FindNode(this->cursor, e, 0x60,-1,2); else NORMAL();
                } else {
                    if (RANGE(0x12,0x17)) node = FindNode(this->cursor, e, 0x17,-1,2); else NORMAL();
                }
            } else {
                if (g_reverseRoundFlag == 0) {
                    if (RANGE(0x98,0x9D)) node = FindNode(this->cursor, e, 0x9D,-1,2); else NORMAL();
                } else {
                    if (RANGE(0x14,0x18)) node = FindNode(this->cursor, e, 0x18,-1,2); else NORMAL();
                }
            }
        } else NORMAL();
        if (node >= 0) {
            if (node <= 5 && this->cursor.GetTotalCount()-1 <= e->progress)
                e->progress = node + this->cursor.GetTotalCount();
            else if (node < 50 || e->progress > 10 || e->crossedEnd != 0)
                e->progress = node;
            if (e->maxProgress < e->progress && e->progress < e->maxProgress+10)
                e->maxProgress = e->progress;
            e->node = node;
        }
        e->changed = 0;
        count++;
    }
    for (i = 0; i < PATH_KARTS; i++) {
        unsigned char crossed;
        e = &this->entries[i];
        if (e->node >= 0 && e->node != e->maxNode) {
            if (e->maxNode < e->node && e->node-e->maxNode < 5) e->maxNode = e->node;
            else if (this->cursor.GetTotalCount()-5 < e->maxNode && e->node < 5) e->maxNode = e->node;
            if (e->lap < 10 && this->cursor.GetTotalCount()-10 < e->maxNode && e->maxNode < this->cursor.GetTotalCount()-5)
                e->crossedEnd = 1;
        }
        if (0.0f == g_raceTimeRemaining || e->node < 0 || e->lap >= 10) continue;
        crossed = 0;
        if (g_gameMode == GAMEMODE_VS && !g_isCommHost) {
            if (e->lap != (signed char)CommBroadcast_GetKartLap(e->kart->raceSlot)) crossed = 1;
        } else if (e->maxProgress > this->cursor.GetTotalCount()-10 && e->crossedEnd == 1) {
            if (Math_Segment2DIntersect(e->previous[0], e->previous[2], *e->px, *e->pz, finish[0], finish[2], finish[3], finish[5], &t, u) == 1) crossed = 1;
        }
        if (crossed) {
            e->progress = 0;
            e->maxProgress = 0;
            if (e->lap == -1) e->lap++;
            else if (e->kart->goalReached != 1) {
                e->lapTimes[e->lap] += FRAME_TIME*t;
                e->totalTime += e->lapTimes[e->lap];
                if (e == own) g_currentLapTime = e->lapTimes[e->lap];
                if (e->lap+1 < 10) e->lapTimes[e->lap+1] = FRAME_TIME*(1.0f-t);
                if (0.0f == e->bestLap || e->lapTimes[e->lap] < e->bestLap) {
                    e->bestLap = e->lapTimes[e->lap];
                    if (e->item) e->item->PlayCoinMissSE();
                }
                e->lap++;
                if (g_gameMode == GAMEMODE_VS && g_isCommHost) CommBroadcast_SetKartLap(e->kart->raceSlot,e->lap);
                if (e->lap >= g_totalLaps) {
                    if (!g_playDemoActive) e->rank = e->kart->RecordFinishRank(1);
                    if (e->kart->rank == 0) e->kart->ResetOnGoal();
                    else e->kart->ResetOnTimeout();
                    if (e->item && !e->kart->localPlayer) {
                        e->item->OnFallOff();
                        e->item->SetIsPlayer(0);
                        e->item->PlayCoinResultSE(e->rank);
                    }
                    e->kart->SetGoalReached(1);
                } else if (e->kart->slot >= RACESLOT_KART_FIRST && e->kart->slot <= RACESLOT_KART_LAST && e->lap-1 == this->bonusLap) {
                    if (IsTimerModeEnabled() == 1) g_raceTimeRemaining += g_lapBonusTimeDelta;
                    this->bonusLap++;
                }
            }
            e->crossedEnd = 0;
        }
        if (IsRaceStarted() == 1) {
            if (e->lap < 0) e->lapTimes[0] += FRAME_TIME;
            else e->lapTimes[e->lap] += FRAME_TIME;
        }
        if (!e->kart->goalReached) e->rank = -1;
        e->kart->SetRemainingLaps(g_totalLaps-e->lap);
        e->previous[0] = *e->px;
        e->previous[1] = *e->py;
        e->previous[2] = *e->pz;
    }
    {
        int rank;
        int j;
        int limit;
        PathEntry *e;
        rank = -1;
        limit = PATH_KARTS;
        if (g_gameMode == GAMEMODE_TA) limit = 2;
        for (i = 0; i < limit; i++) {
            e = &this->entries[i];
            if (e->node >= 0 && rank < e->rank) rank = e->rank;
        }
        rank++;
        if (g_gameMode != GAMEMODE_VS || g_isCommHost) {
            for (i = 0; i < limit; i++) {
                PathEntry *candidate;
                candidate = &this->entries[i];
                if (candidate->node < 0 || candidate->rank != -1) continue;
                for (j = 0; j < limit; j++) {
                    if (this->entries[j].node < 0 || this->entries[j].rank != -1) continue;
                    if (candidate->lap < this->entries[j].lap) candidate = &this->entries[j];
                    else if (candidate->lap == this->entries[j].lap) {
                        if (candidate->progress < this->entries[j].progress) candidate = &this->entries[j];
                        else if (candidate->progress == this->entries[j].progress && this->entries[j].distance < candidate->distance) candidate = &this->entries[j];
                    }
                }
                if (!g_playDemoActive) {
                    if (!candidate->kart->goalReached) {
                        candidate->rank = rank;
                        candidate->kart->rank = rank;
                    }
                } else {
                    candidate->rank = rank;
                    candidate->kart->rank = rank;
                }
                if (this->entries[i].rank == -1) i--;
                else if (rank < candidate->rank) candidate->rankImproved = 1;
                else candidate->rankImproved = 0;
                rank++;
                if (rank >= limit) break;
                if (g_gameMode == GAMEMODE_VS) CommBroadcast_SetKartRankNibble(candidate->kart->raceSlot,candidate->rank);
            }
        } else {
            for (i = 0; i < 4; i++) {
                e = &this->entries[i];
                rank = CommBroadcast_GetKartRankNibble(e->kart->raceSlot);
                if (!e->kart->goalReached) {
                    if (rank < e->rank) e->rankImproved = 1; else e->rankImproved = 0;
                    e->rank = rank;
                    e->kart->rank = rank;
                } else if (g_playDemoActive) e->rank = e->kart->RecordFinishRank(1);
            }
        }
    }
    node = own->lap;
    node = node == -1 ? 0 : node;
    if (g_currentLap != node+1) g_lapChangePending = 1;
    g_currentLap = node+1;
    g_currentLapTime = own->lapTimes[node];
    g_finalRacePosition = own->rank;
    g_bestLapTime = own->bestLap;
    g_totalRaceTime = own->totalTime;
    g_courseObjectLap = node+1;
    for (i = 0; i < PATH_KARTS; i++) {
        int j;
        e = &this->entries[i];
        if (e == own && e->item && e->rankImproved == 1) {
            for (j = 0; j < PATH_KARTS; j++) {
                /* sic: tests entry i's own rank, not entry j's */
                if (this->entries[i].rank == e->rank - 1) {
                    if (this->Distance(i, j) > 800.0f) {
                        e->item->PlayCoinSE();
                        e->rankImproved = 0;
                    }
                    break;
                }
            }
        }
    }
    return count;
}

/* ASSUMED: a function of its own that the linker dropped (Distance has it
 * inline). The unit's pool has the square root's 0.5 and 3.0 in front of the
 * constants PathManager::UpdateAll uses first (1/60, 1.0f), although the only
 * square root in UpdateAll is at its very end; a body generated in front of
 * UpdateAll explains that order. It cannot hold Distance's -1.0f, which comes
 * after them in the pool. */
float Point_Distance(float ax, float ay, float az, float bx, float by, float bz)
{
    float dx = ax - bx;
    float dy = ay - by;
    float dz = az - bz;
    return sqrtf((dx*dx + dy*dy) + dz*dz);
}

/*
 * PathManager::RefreshFinishPositions @ 0x8003B668 (size 0x5C).
 *
 * For each of the PATH_KARTS path entries that is on a node (node >= 0), stores
 * KartDriver::RecordRank of its kart as the entry's rank.
 */
void PathManager::RefreshFinishPositions()
{
    int playerIdx;

    playerIdx = 0;
    do {
        if (entries[playerIdx].node >= 0) {
            entries[playerIdx].rank = entries[playerIdx].kart->RecordRank();
        }
        playerIdx++;
    } while (playerIdx < PATH_KARTS);
}

PathEntry *PathManager::GetEntry(int kartIndex)
{
    if (cursor.HasPathLoaded() == 0) {
        return 0;
    }
    if (kartIndex < 0) {
        return 0;
    }
    if (kartIndex >= PATH_KARTS) {
        return 0;
    }
    return &entries[kartIndex];
}

/* The waypoint offsetDelta nodes from the furthest node kart kartIndex has
 * reached (wrapping round the course), or 0 with no path or a bad index. */
Waypoint *PathManager::LookupMaxProgressOffset(int kartIndex, int offsetDelta)
{
    int iv;

    if (cursor.HasPathLoaded() == 0) {
        return 0;
    }
    if (kartIndex < 0) {
        return 0;
    }
    if (kartIndex >= PATH_KARTS) {
        return 0;
    }
    {
        iv = entries[kartIndex].maxNode + offsetDelta;
    }
    if (offsetDelta >= 0) {
        for (;;) {
            if (iv < cursor.GetTotalCount()) break;
            iv -= cursor.GetTotalCount();
        }
    } else {
        for (;;) {
            if (iv >= 0) break;
            iv += cursor.GetTotalCount();
        }
    }
    return cursor.GetWaypointPtr(iv);
}

/* The waypoint offsetDelta steps from the kart's current one, wrapping round
 * the path; 0 without a path or for a bad index. */
Waypoint *PathManager::LookupCheckpointOffset(int kartIndex, int offsetDelta) {
    int iv;

    if (this->cursor.HasPathLoaded() == 0) {
        return 0;
    }
    if (kartIndex < 0) {
        return 0;
    }
    if (kartIndex >= PATH_KARTS) {
        return 0;
    }
    {
        iv = this->entries[kartIndex].node + offsetDelta;
    }
    if (offsetDelta >= 0) {
        for (;;) {
            if (iv < this->cursor.GetTotalCount()) break;
            iv -= this->cursor.GetTotalCount();
        }
    } else {
        for (;;) {
            if (iv >= 0) break;
            iv += this->cursor.GetTotalCount();
        }
    }
    return this->cursor.GetWaypointPtr(iv);
}

/* Whether segments a-b and c-d cross: 1 with t along a-b and the crossing
 * point (x, 0, y) when they do; 0 for parallel or zero-length segments. */
unsigned char Math_Segment2DIntersect(float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy, float *outT, float *outPos) {
    float abx = bx - ax;
    float aby = by - ay;
    float cdx = dx - cx;
    float cdy = dy - cy;
    float denom;
    float s;
    float t;
    float acx;
    float acy;

    if (ax == bx && ay == by) {
        return 0;
    }
    if (cx == dx && cy == dy) {
        return 0;
    }
    denom = abx * cdy - cdx * aby;
    if (0.0f == denom) {
        return 0;
    }
    acx = ax - cx;
    acy = ay - cy;
    s = abx * acy - aby * acx;
    t = cdx * acy - cdy * acx;
    if ((denom > 0.0f && 0.0f <= t && t <= denom) || (denom < 0.0f && denom <= t && t <= 0.0f)) {
        if ((denom > 0.0f && 0.0f <= s && s <= denom) ||
            (denom < 0.0f && denom <= s && s <= 0.0f)) {
            t /= denom;
            if (outT != 0) {
                *outT = t;
            }
            if (outPos != 0) {
                outPos[0] = abx * t + ax;
                outPos[1] = 0.0f;
                outPos[2] = aby * t + ay;
            }
            return 1;
        }
    }
    return 0;
}
