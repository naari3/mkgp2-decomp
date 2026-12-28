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

#ifdef __cplusplus
extern "C" {
#endif

extern class clCarObject *g_carObjects[];
extern struct ItemSelect *g_itemSelects[];
extern int g_raceResultCode;
extern int g_sceneTransitionTimer;
extern struct clObjCollChecker *g_objCollChecker;
extern int g_carPathIds[];

void *CourseData_GetDefaultPathKey_Safe(void);
struct BuiltinLightDesc *GetCourseLightDesc(void);
void RaceScene_ClearPlayerSlotPointers(void);
struct KartDriver *CarObjects_FindBySlot(int type, int *outIndex);
struct clJobRunner *GameMode_DispatchSceneInit(void);
class clCarObject *GetPlayerCarBySlot(int slot);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLGAMEMAIN_H */
