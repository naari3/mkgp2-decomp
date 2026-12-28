#ifndef GAME_CLGAMEMAIN_H
#define GAME_CLGAMEMAIN_H

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
struct BuiltinLightDesc;

#ifdef __cplusplus
extern "C" {
#endif
extern class clCarObject *g_carObjects[];
extern struct ItemSelect *g_itemSelects[];
extern int g_raceResultCode;
extern int g_sceneTransitionTimer;

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void *CourseData_GetDefaultPathKey_Safe(void);
struct BuiltinLightDesc *GetCourseLightDesc(void);
void RaceScene_ClearPlayerSlotPointers(void);

#ifdef __cplusplus
}
#endif
#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
struct clObjCollChecker;
extern struct clObjCollChecker *g_objCollChecker;
#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
struct clCarObject;
extern struct clCarObject *g_carObjects[];
extern int g_carPathIds[];
#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/KartDriver.h"
#include "game/types/clCarObject.h"

#ifdef __cplusplus
extern "C" {
#endif

struct KartDriver *CarObjects_FindBySlot(int type, int *outIndex);
struct clJobRunner;
struct clJobRunner *GameMode_DispatchSceneInit(void);
struct clCarObject *GetPlayerCarBySlot(int slot);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLGAMEMAIN_H */
