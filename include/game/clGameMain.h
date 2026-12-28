#ifndef GAME_CLGAMEMAIN_H
#define GAME_CLGAMEMAIN_H

#include "game/types/KartDriver.h"
#include "game/types/clCarObject.h"

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations), and declarations of its functions that other
 * units call (tools/owner_header.py, from the callers' own declarations). */
struct BuiltinLightDesc;
struct clObjCollChecker;
struct clJobRunner;

/* Karts driven by players: one slot per cabinet of a versus link
 * (g_carObjects, g_itemSelects, g_carPathIds). */
enum { CAR_SLOTS = 4 };

extern "C" {

extern class clCarObject *g_carObjects[];
extern ItemSelect *g_itemSelects[];
extern int g_raceResultCode;
extern int g_sceneTransitionTimer;
extern struct clObjCollChecker *g_objCollChecker;
extern int g_carPathIds[];

struct Waypoint *CourseData_GetDefaultPathKey_Safe();
BuiltinLightDesc *GetCourseLightDesc();
void RaceScene_ClearPlayerSlotPointers();
KartDriver *CarObjects_FindBySlot(int kartSlot, int *outPathId);
struct clJobRunner *GameMode_DispatchSceneInit();
class clCarObject *GetPlayerCarBySlot(int slot);

}

#endif /* GAME_CLGAMEMAIN_H */
