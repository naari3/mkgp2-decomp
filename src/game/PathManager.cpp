/* PathManager: the path manager of a race (cursor at 0, eight participants),
 * 0x8003B314..0x8003D2FC. Most of it is still written as C functions on the
 * class layout; the constructor at the end is the class member. */
extern "C" {
#include "game/types/PathSlot.h"
#include "game/GameIds.h"
#include "game/PathManager_UpdateAllPrivate.h"
#include "game/types/PathParticipant.h"
#include "game/types/PathCursor.h"
#include "game/types/PathEntry.h"
#include "game/types/PathManager.h"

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

/* Set by SceneFlow while the attract demo runs (.sbss 0x806D1048). */
unsigned char g_playDemoActive;

/*
 * PathManager_Lookups @ 0x8003B454 - 0x8003B668 (3 fns, 1 TU bundle).
 *
 *   0x8003B454 Path_LookupCheckpointOffset  (size 0xD0)
 *   0x8003B524 Path_LookupMaxProgressOffset (size 0xD0)
 *   0x8003B5F4 PathManager_GetEntrySubStruct (size 0x74)
 *
 * Each takes a PathManager-like base pointer and a 0..7 slot index.
 * Per-slot stride is 0x98 bytes. The two Lookup* fns wrap a delta walk
 * around Path_GetTotalCount/Path_GetWaypointPtr starting from a per-slot
 * "current" field (offset 0x14 / 0x80). The Get* fn returns a pointer
 * into the per-slot substructure at offset 0x10.
 *
 * All three carry a Large-Frame extab/extabindex entry; we let CW auto-emit
 * them by wrapping each body with #pragma exceptions on/reset, same pattern
 * as PathManager_RefreshFinishPositions / AI_GetYaw / GetCourseSectionType.
 *
 * Matching tricks (CW 1.3.2):
 *  - To get `mulli r0; cmpwi; add r3, base, r0; lwz r0, off(r3); add iv, r0, delta`
 *    (instead of `mulli r3; addi r0, r3, off; lwzx r0, base, r0`), use
 *    explicit pointer arithmetic via a long-lived `PathSlot *slot` that is
 *    INCREMENTED in two steps:
 *       PathSlot *slot = (PathSlot *)self;
 *       slot += kartIndex;
 *       iv = slot->field + offsetDelta;
 *    Splitting the index addition from the cast and into a separate stmt
 *    forces CW to materialize slot in a register before the load. Inline
 *    forms (`((PathSlot*)self)[ki].field`, `((PathSlot*)self + ki)->field`,
 *    or `*(int*)(self + ki*0x98 + off)`) all collapse into addi+lwzx.
 *  - The wrap loops test at the top and leave with `break`
 *    (`for (;;) { if (iv >= 0) break; ... }`), NOT `while (iv < 0) { ... }`. The latter produces a do/while
 *    backward-test layout (`b test; loop:body; test:cmpwi/blt loop`), but
 *    target wants a top-tested forward-exit layout (`loop:cmpwi/bge exit;
 *    body; b loop`).
 */

extern void *Path_GetWaypointPtr(void *self, int waypointIndex);

void *Path_LookupCheckpointOffset(void *self, int kartIndex, int offsetDelta) {
    int iv;
    int total;

    if (PathManager_HasPathLoaded(self) == 0) {
        return 0;
    }
    if (kartIndex < 0) {
        return 0;
    }
    if (kartIndex >= 8) {
        return 0;
    }
    {
        PathSlot *slot = (PathSlot *)self;
        slot += kartIndex;
        iv = slot->ids[0] + offsetDelta;
    }
    if (offsetDelta >= 0) {
        for (;;) {
            total = Path_GetTotalCount(self);
            if (iv < total) break;
            total = Path_GetTotalCount(self);
            iv -= total;
        }
    } else {
        for (;;) {
            if (iv >= 0) break;
            total = Path_GetTotalCount(self);
            iv += total;
        }
    }
    return Path_GetWaypointPtr(self, iv);
}

void *Path_LookupMaxProgressOffset(void *self, int kartIndex, int offsetDelta) {
    int iv;
    int total;

    if (PathManager_HasPathLoaded(self) == 0) {
        return 0;
    }
    if (kartIndex < 0) {
        return 0;
    }
    if (kartIndex >= 8) {
        return 0;
    }
    {
        PathSlot *slot = (PathSlot *)self;
        slot += kartIndex;
        iv = slot->maxProgress + offsetDelta;
    }
    if (offsetDelta >= 0) {
        for (;;) {
            total = Path_GetTotalCount(self);
            if (iv < total) break;
            total = Path_GetTotalCount(self);
            iv -= total;
        }
    } else {
        for (;;) {
            if (iv >= 0) break;
            total = Path_GetTotalCount(self);
            iv += total;
        }
    }
    return Path_GetWaypointPtr(self, iv);
}

void *PathManager_GetEntrySubStruct(void *self, int kartIndex) {
    if (PathManager_HasPathLoaded(self) == 0) {
        return 0;
    }
    if (kartIndex < 0) {
        return 0;
    }
    if (kartIndex >= 8) {
        return 0;
    }
    return (char *)self + kartIndex * 0x98 + 0x10;
}

/*
 * PathManager_RefreshFinishPositions @ 0x8003B668 (size 0x5C).
 *
 * 1-fn loop over the 8 player slots of a PathManager (per-slot stride 0x98).
 * For each slot whose field 0x14 (active flag, signed) is >= 0, fetches an
 * id from the KartItem at field 0xA0 via KartItem_GetOrAssignId (still named
 * KartItem_GetOrAssignId in symbols.txt) and stores it into field 0x68.
 *
 * Singleton dtk reversed-extab group `auto_PathManager_RefreshF_text` — the
 * function has an extab/extabindex entry (Large Frame: Yes / Saved GPR
 * r30-r31, body 0x10080000 / 0x00000000). #pragma exceptions on/reset wraps
 * the function so CW auto-emits the matching extab/extabindex layout
 * (same pattern as AI_GetYaw.c, GetCourseSectionType.c).
 */

extern int KartItem_GetOrAssignId(void *kartItem);

void PathManager_RefreshFinishPositions(int self) {
    int cursor;
    int playerIdx;

    cursor = self;
    playerIdx = 0;
    do {
        if (*(int *)(cursor + 0x14) >= 0) {
            *(int *)(cursor + 0x68) =
                KartItem_GetOrAssignId(*(void **)(cursor + 0xA0));
        }
        playerIdx++;
        cursor += 0x98;
    } while (playerIdx < 8);
}

#define FIND(start, from, to) Waypoint_FindBestAhead(self, start, from, to, *e->px, *e->py, *e->pz, &e->distance)
#define NORMAL() do { if (e->lap >= 0) node = FIND(e->node, -2, 4); else node = FIND(e->node, 0, 4); } while (0)
#define RANGE(lo, hi) (e->node >= (lo) && e->node <= (hi))

/* One sixtieth of a second: the time a frame adds to a lap. */
#define FRAME_TIME (1.0f / 60.0f)

/* ASSUMED: a function of its own that the linker dropped (every caller has
 * it inline). The unit's pool has the square root's 0.5 and 3.0 in front of
 * the constants PathManager_UpdateAll uses first (1/60, 1.0f), although the
 * only square root in UpdateAll is at its very end; a body generated in
 * front of UpdateAll explains that order. */
float ParticipantDistance(UpdateManager *a, UpdateManager *b)
{
    float dx, dy, dz;
    dy = *a->entries[0].py-*b->entries[0].py;
    dx = *a->entries[0].px-*b->entries[0].px;
    dz = *a->entries[0].pz-*b->entries[0].pz;
    /* Square Y before the fused X term, as in the original. */
    dy = (dx*dx + dy*dy) + dz*dz;
    if (dy > 0.0f) {
        double guess = __frsqrte(dy);
        guess = 0.5*guess*(3.0-dy*(guess*guess));
        guess = 0.5*guess*(3.0-dy*(guess*guess));
        guess = 0.5*guess*(3.0-dy*(guess*guess));
        {
            volatile float rounded = (float)(dy*guess);
            dy = rounded;
        }
    }
    return dy;
}

static inline void UpdateRankFeedback(UpdateManager *self, PathEntry *own)
{
    PathEntry *feedbackEntry;
    int feedbackIndex;
    UpdateManager *slot = self;
    int otherIndex;
    for (feedbackIndex = 0; feedbackIndex < 8; feedbackIndex++, slot = (UpdateManager *)((char *)slot + 0x98)) {
        feedbackEntry = &slot->entries[0];
        if (feedbackEntry == own && feedbackEntry->item && feedbackEntry->rankImproved == 1) {
            for (otherIndex = 0; otherIndex < 8; otherIndex++) {
                /* Original compares with this slot's rank before measuring otherIndex. */
                if (slot->entries[0].rank == feedbackEntry->rank-1) {
                    float distance;
                    if (!PathManager_HasPathLoaded(self)) distance = (-1.0f);
                    else {
                        distance = ParticipantDistance(slot, (UpdateManager *)((char *)self + otherIndex*0x98));
                    }
                    if (distance > 800.0f) {
                        CoinEvent_PlayAlternatingSE(feedbackEntry->item);
                        feedbackEntry->rankImproved = 0;
                    }
                    break;
                }
            }
        }
    }
}

int PathManager_UpdateAll(UpdateManager *self)
{
    int node;
    PathEntry *e;
    UpdateManager *displaySlot;
    int count;
    int i;
    float *finish;
    PathEntry *own;
    float u[3], t;

    finish = GetFinishLineSegment();
    if (!PathManager_HasPathLoaded(self)) return -1;
    if (g_gameMode == GAMEMODE_VS) {
        for (count = 0, displaySlot = self; count < 8; count++, displaySlot = (UpdateManager *)((char *)displaySlot + 0x98)) {
            own = &displaySlot->entries[0];
            if (own->kart) {
                node = own->kart->slot;
                if (node == GetDisplayBufferIndex()) break;
            }
        }
    } else own = &self->entries[0];
    count = 0;
    for (i = 0; i < 8; i++) {
        e = &self->entries[i];
        if (e->node < 0) continue;
        if (e->pathVariant != e->kart->lapSegment) {
            int variant = e->kart->lapSegment;
            if (g_cupId == CUP_PC && g_longRoundFlag == 1) {
                if (g_reverseRoundFlag == 0) {
                    if (variant == 1) e->node = 0x2E; else e->node = 0x65;
                } else {
                    if (variant == 1) e->node = 0xE; else e->node = 0x47;
                }
            }
            if (g_cupId == CUP_RB_CHALLENGE || (g_cupId == CUP_RB && g_longRoundFlag == 0)) {
                if (g_reverseRoundFlag == 0) {
                    if (variant == 1) e->node = 0x38; else e->node = 0xB7;
                } else {
                    if (variant == 1) e->node = 0x47; else e->node = 0x141;
                }
            }
            if (g_cupId == CUP_RB && g_longRoundFlag == 1) {
                if (g_reverseRoundFlag == 0) {
                    if (variant == 1) e->node = 0x3B; else e->node = 0xA3;
                } else {
                    if (variant == 1) e->node = 0x24; else e->node = 0x82;
                }
            }
            e->pathVariant = variant;
        }
        if (g_cupId == CUP_RB_CHALLENGE || (g_cupId == CUP_RB && g_longRoundFlag == 0)) {
            if (g_reverseRoundFlag == 0) {
                if (RANGE(0x38,0x3E)) node = FIND(e->node,0,4);
                else if (RANGE(0xB7,0xC1)) node = FIND(e->node,0,4);
                else NORMAL();
            } else {
                if (RANGE(0x47,0x4D)) node = FIND(e->node,0,4);
                else if (RANGE(0x141,0x147)) node = FIND(e->node,0,4);
                else NORMAL();
            }
        } else if (g_cupId == CUP_RB && g_longRoundFlag == 1) {
            if (g_reverseRoundFlag == 0) {
                if (RANGE(0x3A,0x40)) node = FIND(e->node,0,4);
                else if (RANGE(0xA2,0xA8)) node = FIND(e->node,0,4);
                else if (RANGE(0x69,0xA2)) node = FIND(e->node,0,5);
                else NORMAL();
            } else {
                if (RANGE(0x23,0x29)) node = FIND(e->node,0,4);
                else if (RANGE(0x81,0x87)) node = FIND(e->node,0,4);
                else if (RANGE(0x32,0x78)) node = FIND(e->node,0,5);
                else NORMAL();
                if (node >= e->node) { if (node == 0x64) node++; }
                else { if (node == 0x64) node--; }
            }
        } else if (g_cupId == CUP_KP) {
            if (g_longRoundFlag == 0) {
                if (RANGE(0x1E,0x37)) node = FIND(e->node,0,5); else NORMAL();
            } else {
                if (RANGE(0x1E,0x37)) node = FIND(e->node,0,5); else NORMAL();
            }
        } else if (g_cupId == CUP_PC && g_longRoundFlag == 1) {
            if (g_reverseRoundFlag == 0) {
                if (RANGE(0x2E,0x34)) node = FIND(e->node,0,4);
                else if (RANGE(0x65,0x6B)) node = FIND(e->node,0,4);
                else NORMAL();
            } else {
                if (RANGE(0xE,0x14)) node = FIND(e->node,0,4);
                else if (RANGE(0x47,0x4D)) node = FIND(e->node,0,4);
                else NORMAL();
            }
        } else if (g_cupId == CUP_YI) {
            if (g_longRoundFlag == 0) {
                if (g_reverseRoundFlag == 0) {
                    if (RANGE(0x5C,0x60)) node = FIND(0x60,-1,2); else NORMAL();
                } else {
                    if (RANGE(0x12,0x17)) node = FIND(0x17,-1,2); else NORMAL();
                }
            } else {
                if (g_reverseRoundFlag == 0) {
                    if (RANGE(0x98,0x9D)) node = FIND(0x9D,-1,2); else NORMAL();
                } else {
                    if (RANGE(0x14,0x18)) node = FIND(0x18,-1,2); else NORMAL();
                }
            }
        } else NORMAL();
        if (node >= 0) {
            if (node <= 5 && Path_GetTotalCount(self)-1 <= e->progress)
                e->progress = node + Path_GetTotalCount(self);
            else if (node < 50 || e->progress > 10 || e->crossedEnd != 0)
                e->progress = node;
            if (e->maxProgress < e->progress && e->progress < e->maxProgress+10)
                e->maxProgress = e->progress;
            e->node = node;
        }
        e->changed = 0;
        count++;
    }
    for (i = 0; i < 8; i++) {
        unsigned char crossed;
        e = &self->entries[i];
        if (e->node >= 0 && e->node != e->maxNode) {
            if (e->maxNode < e->node && e->node-e->maxNode < 5) e->maxNode = e->node;
            else if (Path_GetTotalCount(self)-5 < e->maxNode && e->node < 5) e->maxNode = e->node;
            if (e->lap < 10 && Path_GetTotalCount(self)-10 < e->maxNode && e->maxNode < Path_GetTotalCount(self)-5)
                e->crossedEnd = 1;
        }
        if (0.0f == g_raceTimeRemaining || e->node < 0 || e->lap >= 10) continue;
        crossed = 0;
        if (g_gameMode == GAMEMODE_VS && !g_isCommHost) {
            if (e->lap != CommBroadcast_GetKartLap(e->kart->raceSlot)) crossed = 1;
        } else if (e->maxProgress > Path_GetTotalCount(self)-10 && e->crossedEnd == 1) {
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
                    if (e->item) CoinEvent_PlaySE_0x13(e->item);
                }
                e->lap++;
                if (g_gameMode == GAMEMODE_VS && g_isCommHost) CommBroadcast_SetKartLap(e->kart->raceSlot,(signed char)e->lap);
                if (e->lap >= g_totalLaps) {
                    if (!g_playDemoActive) e->rank = KartMovement_CalcFinishPosition(e->kart,1);
                    if (e->kart->rank == 0) KartMovement_ResetOnGoal(e->kart);
                    else KartMovement_ResetOnTimeout(e->kart);
                    if (e->item && !e->kart->localPlayer) {
                        KartItem_OnFallOffOrDeath(e->item);
                        CoinJumpFlasher_SetArmed(e->item,0);
                        CoinEvent_PlayResultSE(e->item,e->rank);
                    }
                    KartItem_SetGoalReached(e->kart,1);
                } else if (e->kart->slot >= 0 && e->kart->slot <= 3 && e->lap-1 == self->bonusLap) {
                    if (IsTimerModeEnabled() == 1) g_raceTimeRemaining += g_lapBonusTimeDelta;
                    self->bonusLap++;
                }
            }
            e->crossedEnd = 0;
        }
        if (IsRaceStarted() == 1) {
            if (e->lap < 0) e->lapTimes[0] += FRAME_TIME;
            else e->lapTimes[e->lap] += FRAME_TIME;
        }
        if (!e->kart->goalReached) e->rank = -1;
        KartMovement_SetRemainingLaps(e->kart,g_totalLaps-e->lap);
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
        limit = 8;
        if (g_gameMode == GAMEMODE_TA) limit = 2;
        for (i = 0; i < limit; i++) {
            e = &self->entries[i];
            if (e->node >= 0 && rank < e->rank) rank = e->rank;
        }
        rank++;
        if (g_gameMode != GAMEMODE_VS || g_isCommHost) {
            for (i = 0; i < limit; i++) {
                UpdateManager *scan;
                UpdateManager *slot = self;
                PathEntry *candidate;
                slot = (UpdateManager *)((char *)slot + i*0x98);
                candidate = &slot->entries[0];
                if (candidate->node < 0 || candidate->rank != -1) continue;
                for (j = 0; j < limit; j++) {
                    scan = (UpdateManager *)((char *)self + j*0x98);
                    if (scan->entries[0].node < 0 || scan->entries[0].rank != -1) continue;
                    if (candidate->lap < scan->entries[0].lap) candidate = &scan->entries[0];
                    else if (candidate->lap == scan->entries[0].lap) {
                        if (candidate->progress < scan->entries[0].progress) candidate = &scan->entries[0];
                        else if (candidate->progress == scan->entries[0].progress && scan->entries[0].distance < candidate->distance) candidate = &scan->entries[0];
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
                if (slot->entries[0].rank == -1) i--;
                else if (rank < candidate->rank) candidate->rankImproved = 1;
                else candidate->rankImproved = 0;
                rank++;
                if (rank >= limit) break;
                if (g_gameMode == GAMEMODE_VS) CommBroadcast_SetKartRankNibble(candidate->kart->raceSlot,candidate->rank);
            }
        } else {
            for (i = 0; i < 4; i++) {
                e = &self->entries[i];
                rank = CommBroadcast_GetKartRankNibble(e->kart->raceSlot);
                if (!e->kart->goalReached) {
                    if (rank < e->rank) e->rankImproved = 1; else e->rankImproved = 0;
                    e->rank = rank;
                    e->kart->rank = rank;
                } else if (g_playDemoActive) e->rank = KartMovement_CalcFinishPosition(e->kart,1);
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
    UpdateRankFeedback(self, own);
    return count;
}

extern int abs(int x);

/* 0x8003CDD8: progress of kart a minus kart b, in path nodes. */
int Race_CompareKartProgress(PathParticipant *karts, int a, int b)
{
    int lapA;
    int lapB;
    int nodeA;
    int nodeB;

    if (a == b) {
        return -1;
    }
    lapA = karts[a].lap + 1;
    nodeA = karts[a].node;
    lapB = karts[b].lap + 1;
    nodeB = karts[b].node;
    if (lapA == 0) {
        lapA = 0;
        nodeA = 0;
    }
    if (lapB == 0) {
        lapB = 0;
        nodeB = 0;
    }
    if (karts[a].segment > Path_GetTotalCount(karts) - 10 && nodeA < 10) {
        nodeA += Path_GetTotalCount(karts);
    }
    if (karts[b].segment > Path_GetTotalCount(karts) - 10 && nodeB < 10) {
        nodeB += Path_GetTotalCount(karts);
    }
    return abs(nodeA + lapA * Path_GetTotalCount(karts)) - abs(nodeB + lapB * Path_GetTotalCount(karts));
}

/* 0x8003CEE4: forget the path node of kart `kart` (0..7). */
void Path_ResetCursorForKart(PathManager *self, int kart)
{
    if (PathManager_HasPathLoaded(self) && kart >= 0 && kart < 8) {
        self->entries[kart].node = -1;
    }
}

/* PathManager_RegisterCarObject @ 0x8003CF44: claim a path participant slot
 * (first free one when slot == -1) for a car and reset its progress.
 * The free-slot search is a plain loop; mwcc fully unrolls it. */

void KartItem_SetParticipantIndex(void *kart, int slot);

int PathManager_RegisterCarObject(PathManager *self, float *px, float *py, float *pz, void *obj,
                                  void *kart, int slot)
{
    PathEntry *e;

    if (PathManager_HasPathLoaded(self) == 0) {
        return -1;
    }
    if (slot == -1) {
        int i;
        for (i = 0; i < 8; i++) {
            if (self->entries[i].node < 0) {
                slot = i;
                break;
            }
        }
    }
    if (slot == -1) {
        return -1;
    }
    e = &self->entries[slot];
    self->bonusLap = 0;
    e->node = Waypoint_FindBestAhead(self, 0, 0, 3, *px, *py, *pz, &e->distance);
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
    e->maxProgress = Path_GetTotalCount(self);
    e->lap = -1;
    e->rank = -1;
    e->unused5C = -1;
    e->unused60 = 1;
    e->bestLap = 0.0f;
    e->rankImproved = 0;
    e->totalTime = 0.0f;
    e->unused78 = 0;
    e->pathVariant = 0;
    e->item = obj;
    e->kart = (struct KartDriver *)kart;
    e->lapTimes[0] = 0.0f;
    e->lapTimes[1] = 0.0f;
    e->lapTimes[2] = 0.0f;
    e->lapTimes[3] = 0.0f;
    e->lapTimes[4] = 0.0f;
    e->lapTimes[5] = 0.0f;
    e->lapTimes[6] = 0.0f;
    e->lapTimes[7] = 0.0f;
    e->lapTimes[8] = 0.0f;
    e->lapTimes[9] = 0.0f;
    if (kart != 0) {
        KartItem_SetParticipantIndex(kart, slot);
    }
    return slot;
}

#pragma push
#include "game/MemoryManager_Alloc.h"
extern void PathCursor_Free(void *self, short flag);

#include "game/types/PathParticipant.h"

/* 0x8003D158: deleting destructor; detaches all eight karts first. */
PathManager *PathParticipantArray_Dtor(PathManager *self, short flag)
{
    int i;

    if (self != 0) {
        for (i = 0; i < 8; i++) {
            self->entries[i].node = -1;
            self->active[i] = 0;
        }
        PathCursor_Free(self, -1);
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
#pragma pop
}

/* PathManager_Init @ 0x8003D1F4: the path manager constructor. The path
 * manager embeds the path cursor at offset 0 (PathCursor_InitFromPath /
 * PathCursor_Free); types/PathManager.h has the layout. */

#include "game/types/PathManager.h"

PathManager::PathManager(void *pathKey, CarObject *car, void *driver, float *x, float *y, float *z) : cursor(0)
{
    DetachAll();
    DetachAll();
    cursor.ResetToPath((Waypoint *)pathKey);
    if (x != 0) {
        RegisterCarObject(x, y, z, car, driver, 0);
    }
}

