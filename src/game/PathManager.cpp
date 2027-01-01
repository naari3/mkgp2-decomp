/* PathManager: the path manager of a race (cursor at 0, eight participants). */
#include "game/types/RaceContextSlot.h"
#include "game/PathManager.h"
#include "game/types/clCarObject.h"
#include "game/GameIds.h"
#include "game/PathCursor.h"
#include "game/types/PathEntry.h"
#include "game/KartItem.h"
#include "game/PCBCheck.h"
#include "game/RaceClock.h"
#include "game/clGame.h"
#include "game/types/ISESlot.h"
#include "game/MathInline.h"
#include "MSL_C/arith.h"

/* Set by SceneFlow while the attract demo runs. */
unsigned char g_playDemoActive;

static int FindNode(PathCursor &cursor, PathEntry *e, int start, int from, int to) {
    return cursor.FindBestAhead(start, from, to, *e->px, *e->py, *e->pz, &e->distance);
}
#define NORMAL() do { if (e->lap >= 0) node = FindNode(cursor, e, e->node, -2, 4); else node = FindNode(cursor, e, e->node, 0, 4); } while (0)
#define RANGE(lo, hi) (e->node >= (lo) && e->node <= (hi))

/* One sixtieth of a second: the time a frame adds to a lap. */
#define FRAME_TIME (1.0f / 60.0f)

/* Defined below. */
unsigned char Math_Segment2DIntersect(float ax, float ay, float bx, float by, float cx, float cy,
                                      float dx, float dy, float *outT, float *outPos);
float Point_Distance(float ax, float ay, float az, float bx, float by, float bz);

/* The path manager embeds the path cursor at offset 0 (PathManager.h has the
 * layout). */
PathManager::PathManager(Waypoint *path, clCarObject *car, KartDriver *driver, float *x, float *y, float *z) : cursor(0)
{
    DetachAll();
    DetachAll();
    cursor.ResetToPath(path);
    if (x != 0) {
        RegisterCarObject(x, y, z, car, driver, 0);
    }
}

/* Detaches all eight karts first. */
PathManager::~PathManager()
{
    DetachAll();
}

/* Claim a path participant slot (first free one when slot == -1) for a car
 * and reset its progress. The free-slot search is a plain loop; mwcc fully
 * unrolls it. */
int PathManager::RegisterCarObject(float *px, float *py, float *pz, clCarObject *car, KartDriver *kart, int slot)
{
    if (cursor.HasPathLoaded() == 0) {
        return -1;
    }
    if (slot == -1) {
        for (int i = 0; i < PATH_KARTS; i++) {
            if (entries[i].node < 0) {
                slot = i;
                break;
            }
        }
    }
    if (slot == -1) {
        return -1;
    }
    PathEntry *e = &entries[slot];
    bonusLap = 0;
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

/* Forget the path node of kart `kart` (0..7). */
void PathManager::ResetCursorForKart(int kart)
{
    if (cursor.HasPathLoaded() && kart >= 0 && kart < PATH_KARTS) {
        entries[kart].node = -1;
    }
}

/* Progress of kart a minus kart b, in path nodes. */
int PathManager::CompareKartProgress(int a, int b)
{
    int lapA;
    int lapB;

    if (a == b) {
        return -1;
    }
    lapA = entries[a].lap + 1;
    int nodeA = entries[a].node;
    lapB = entries[b].lap + 1;
    int nodeB = entries[b].node;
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
    return Point_Distance(*entries[a].px, *entries[a].py, *entries[a].pz, *entries[b].px,
                          *entries[b].py, *entries[b].pz);
}

/* Puts the kart on the first node of its lap segment (1, or the other one). */
inline void PathEntry::SetSegmentNode(int segment, int first, int second, int reverseFirst, int reverseSecond) {
    if (g_reverseRoundFlag == 0) {
        if (segment == 1) node = first; else node = second;
    } else {
        if (segment == 1) node = reverseFirst; else node = reverseSecond;
    }
}

/* The kart's last lap is done: its finishing rank (not in the demo), the goal
 * or time-out ending, and a CPU kart's goal voice. */
inline void PathManager::FinishKart(PathEntry *e) {
    if (!g_playDemoActive) e->rank = e->kart->RecordFinishRank(1);
    if (e->kart->rank == 0) e->kart->ShowWinPose();
    else e->kart->ShowLosePose();
    if (e->item && !e->kart->localPlayer) {
        e->item->OnGoal();
        e->item->SetIsPlayer(0);
        e->item->PlayGoalVoice(e->rank);
    }
    e->kart->SetGoalReached(1);
}

/* The kart's nearest node becomes its progress (past the line it counts on
 * from the lap's end) and its best progress when it is just ahead. */
inline void PathManager::MoveToNode(PathEntry *e, int node) {
    if (node <= 5 && cursor.GetTotalCount()-1 <= e->progress)
        e->progress = node + cursor.GetTotalCount();
    else if (node < 50 || e->progress > 10 || e->crossedEnd != 0)
        e->progress = node;
    if (e->maxProgress < e->progress && e->progress < e->maxProgress+10)
        e->maxProgress = e->progress;
    e->node = node;
}

/* The kart took another route: on the courses with a split the nodes of that
 * route are switched in. */
inline void PathManager::FollowLapSegment(PathEntry *e) {
    int variant = e->kart->lapSegment;
    if (g_cupId == CUP_PC && g_longRoundFlag == 1) {
        e->SetSegmentNode(variant, 46, 101, 14, 71);
    }
    if (g_cupId == CUP_RB_CHALLENGE || (g_cupId == CUP_RB && g_longRoundFlag == 0)) {
        e->SetSegmentNode(variant, 56, 183, 71, 321);
    }
    if (g_cupId == CUP_RB && g_longRoundFlag == 1) {
        e->SetSegmentNode(variant, 59, 163, 36, 130);
    }
    e->pathVariant = variant;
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
    PathEntry *own;
    float u[3], t;

    Vec *finish = GetFinishLineSegment();
    if (!cursor.HasPathLoaded()) return -1;
    if (g_gameMode == GAMEMODE_VS) {
        for (count = 0; count < PATH_KARTS; count++) {
            own = &entries[count];
            if (own->kart) {
                if (own->kart->GetSlot() == GetMyCabinetIndex()) break;
            }
        }
    } else own = &entries[0];
    count = 0;
    for (i = 0; i < PATH_KARTS; i++) {
        e = &entries[i];
        if (e->node < 0) continue;
        if (e->pathVariant != e->kart->lapSegment) {
            FollowLapSegment(e);
        }
        if (g_cupId == CUP_RB_CHALLENGE || (g_cupId == CUP_RB && g_longRoundFlag == 0)) {
            if (g_reverseRoundFlag == 0) {
                if (RANGE(56,62)) node = FindNode(cursor, e, e->node,0,4);
                else if (RANGE(183,193)) node = FindNode(cursor, e, e->node,0,4);
                else NORMAL();
            } else {
                if (RANGE(71,77)) node = FindNode(cursor, e, e->node,0,4);
                else if (RANGE(321,327)) node = FindNode(cursor, e, e->node,0,4);
                else NORMAL();
            }
        } else if (g_cupId == CUP_RB && g_longRoundFlag == 1) {
            if (g_reverseRoundFlag == 0) {
                if (RANGE(58,64)) node = FindNode(cursor, e, e->node,0,4);
                else if (RANGE(162,168)) node = FindNode(cursor, e, e->node,0,4);
                else if (RANGE(105,162)) node = FindNode(cursor, e, e->node,0,5);
                else NORMAL();
            } else {
                if (RANGE(35,41)) node = FindNode(cursor, e, e->node,0,4);
                else if (RANGE(129,135)) node = FindNode(cursor, e, e->node,0,4);
                else if (RANGE(50,120)) node = FindNode(cursor, e, e->node,0,5);
                else NORMAL();
                /* node 100 is stepped over, in the direction of travel */
                if (node >= e->node) { if (node == 100) node++; }
                else { if (node == 100) node--; }
            }
        } else if (g_cupId == CUP_KP) {
            if (g_longRoundFlag == 0) {
                if (RANGE(30,55)) node = FindNode(cursor, e, e->node,0,5); else NORMAL();
            } else {
                if (RANGE(30,55)) node = FindNode(cursor, e, e->node,0,5); else NORMAL();
            }
        } else if (g_cupId == CUP_PC && g_longRoundFlag == 1) {
            if (g_reverseRoundFlag == 0) {
                if (RANGE(46,52)) node = FindNode(cursor, e, e->node,0,4);
                else if (RANGE(101,107)) node = FindNode(cursor, e, e->node,0,4);
                else NORMAL();
            } else {
                if (RANGE(14,20)) node = FindNode(cursor, e, e->node,0,4);
                else if (RANGE(71,77)) node = FindNode(cursor, e, e->node,0,4);
                else NORMAL();
            }
        } else if (g_cupId == CUP_YI) {
            if (g_longRoundFlag == 0) {
                if (g_reverseRoundFlag == 0) {
                    if (RANGE(92,96)) node = FindNode(cursor, e, 96,-1,2); else NORMAL();
                } else {
                    if (RANGE(18,23)) node = FindNode(cursor, e, 23,-1,2); else NORMAL();
                }
            } else if (g_reverseRoundFlag == 0) {
                if (RANGE(152,157)) node = FindNode(cursor, e, 157,-1,2); else NORMAL();
            } else {
                if (RANGE(20,24)) node = FindNode(cursor, e, 24,-1,2); else NORMAL();
            }
        } else NORMAL();
        if (node >= 0) {
            MoveToNode(e, node);
        }
        e->changed = 0;
        count++;
    }
    for (i = 0; i < PATH_KARTS; i++) {
        e = &entries[i];
        if (e->node >= 0 && e->node != e->maxNode) {
            if (e->maxNode < e->node && e->node-e->maxNode < 5) e->maxNode = e->node;
            else if (cursor.GetTotalCount()-5 < e->maxNode && e->node < 5) e->maxNode = e->node;
            if (e->lap < 10 && cursor.GetTotalCount()-10 < e->maxNode && e->maxNode < cursor.GetTotalCount()-5)
                e->crossedEnd = 1;
        }
        if (g_raceTimeRemaining == 0.0f || e->node < 0 || e->lap >= 10) continue;
        unsigned char crossed = 0;
        if (g_gameMode == GAMEMODE_VS && !g_isCommHost) {
            if (e->lap != CommBroadcast_GetKartLap(e->kart->raceSlot)) crossed = 1;
        } else if (e->maxProgress > cursor.GetTotalCount()-10 && e->crossedEnd == 1) {
            if (Math_Segment2DIntersect(e->previous[0], e->previous[2], *e->px, *e->pz, finish[0].x,
                                        finish[0].z, finish[1].x, finish[1].z, &t, u) == 1)
                crossed = 1;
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
                if (e->bestLap == 0.0f || e->lapTimes[e->lap] < e->bestLap) {
                    e->bestLap = e->lapTimes[e->lap];
                    if (e->item) e->item->PlayBestLapVoice();
                }
                e->lap++;
                if (g_gameMode == GAMEMODE_VS && g_isCommHost) CommBroadcast_SetKartLap(e->kart->raceSlot,e->lap);
                if (e->lap >= g_totalLaps) {
                    FinishKart(e);
                } else if (e->kart->slot >= RACESLOT_KART_FIRST &&
                           e->kart->slot <= RACESLOT_KART_LAST && e->lap-1 == bonusLap) {
                    if (IsTimerModeEnabled() == 1) g_raceTimeRemaining += g_lapBonusTimeDelta;
                    bonusLap++;
                }
            }
            e->crossedEnd = 0;
        }
        /* This also runs in the frame a lap ended, whose part 1 - t the new lap
         * already holds: every lap after the first is a frame too long
         * (docs/notes/original_bugs.md). */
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
        PathEntry *e;
        int rank = -1;
        int limit = PATH_KARTS;
        if (g_gameMode == GAMEMODE_TA) limit = 2;
        for (i = 0; i < limit; i++) {
            e = &entries[i];
            if (e->node >= 0 && rank < e->rank) rank = e->rank;
        }
        rank++;
        if (g_gameMode != GAMEMODE_VS || g_isCommHost) {
            for (i = 0; i < limit; i++) {
                PathEntry *candidate = &entries[i];
                if (candidate->node < 0 || candidate->rank != -1) continue;
                for (int j = 0; j < limit; j++) {
                    if (entries[j].node < 0 || entries[j].rank != -1) continue;
                    if (candidate->lap < entries[j].lap) candidate = &entries[j];
                    else if (candidate->lap == entries[j].lap) {
                        if (candidate->progress < entries[j].progress) candidate = &entries[j];
                        else if (candidate->progress == entries[j].progress &&
                                 entries[j].distance < candidate->distance) candidate = &entries[j];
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
                if (entries[i].rank == -1) i--;
                else if (rank < candidate->rank) candidate->rankImproved = 1;
                else candidate->rankImproved = 0;
                rank++;
                if (rank >= limit) break;
                if (g_gameMode == GAMEMODE_VS)
                    CommBroadcast_SetKartRankNibble(candidate->kart->raceSlot,candidate->rank);
            }
        } else {
            for (i = 0; i < 4; i++) {
                e = &entries[i];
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
        e = &entries[i];
        if (e == own && e->item && e->rankImproved == 1) {
            for (int j = 0; j < PATH_KARTS; j++) {
                /* sic: tests entry i's own rank, not entry j's */
                if (entries[i].rank == e->rank - 1) {
                    if (Distance(i, j) > 800.0f) {
                        e->item->PlayOvertakeVoice();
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

/* For each of the PATH_KARTS path entries that is on a node (node >= 0),
 * stores KartDriver::RecordRank of its kart as the entry's rank. */
void PathManager::RefreshFinishPositions()
{
    int playerIdx = 0;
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
    if (cursor.HasPathLoaded() == 0) {
        return 0;
    }
    if (kartIndex < 0) {
        return 0;
    }
    if (kartIndex >= PATH_KARTS) {
        return 0;
    }
    int iv = entries[kartIndex].maxNode + offsetDelta;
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
    if (cursor.HasPathLoaded() == 0) {
        return 0;
    }
    if (kartIndex < 0) {
        return 0;
    }
    if (kartIndex >= PATH_KARTS) {
        return 0;
    }
    int iv = entries[kartIndex].node + offsetDelta;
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

/* Whether segments a-b and c-d cross: 1 with t along a-b and the crossing
 * point (x, 0, y) when they do; 0 for parallel or zero-length segments. */
unsigned char Math_Segment2DIntersect(float ax, float ay, float bx, float by, float cx, float cy,
                                      float dx, float dy, float *outT, float *outPos) {
    float abx = bx - ax;
    float aby = by - ay;
    float cdx = dx - cx;
    float cdy = dy - cy;

    if (ax == bx && ay == by) {
        return 0;
    }
    if (cx == dx && cy == dy) {
        return 0;
    }
    float denom = abx * cdy - cdx * aby;
    if (denom == 0.0f) {
        return 0;
    }
    float acx = ax - cx;
    float acy = ay - cy;
    float s = abx * acy - aby * acx;
    float t = cdx * acy - cdy * acx;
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
