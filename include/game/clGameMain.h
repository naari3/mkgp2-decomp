#ifndef GAME_CLGAMEMAIN_H
#define GAME_CLGAMEMAIN_H

#include "game/types/KartDriver.h"
#include "game/SceneCreators.h"
#include "game/types/clCarObject.h"

struct HSD_LightDesc;
struct clObjCollChecker;

/* Karts driven by players: one slot per cabinet of a versus link
 * (g_carObjects, g_itemSelects, g_carPathIds). */
enum { CAR_SLOTS = 4 };

struct Waypoint *CourseData_GetDefaultPathKey_Safe();
HSD_LightDesc *GetCourseLightDesc();
void RaceScene_ClearPlayerSlotPointers();
KartDriver *CarObjects_FindBySlot(int kartSlot, int *outPathId);
class clCarObject *GetPlayerCarBySlot(int slot);
extern "C" {

extern class clCarObject *g_carObjects[];
extern ItemSelect *g_itemSelects[];
/* g_raceResultCode: the player's place in the result table
 * (RaceResult_InsertSortedRank, 0..4) once the goal is crossed, or: */
enum {
    RACERESULT_RUNNING = -2, /* not at the goal yet */
    RACERESULT_UNRANKED = -1 /* at the goal, outside the table (and always in time attack) */
};
extern int g_raceResultCode;
extern int g_sceneTransitionTimer;
extern struct clObjCollChecker *g_objCollChecker;
extern int g_carPathIds[];


}

#endif /* GAME_CLGAMEMAIN_H */
