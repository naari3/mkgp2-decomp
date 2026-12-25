#ifndef GAME_CLRACECOUNTNUM_H
#define GAME_CLRACECOUNTNUM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clCTaskInterface;

#ifdef __cplusplus
extern "C" {
#endif

struct clCTaskInterface *clRaceCountNum_Create(int kind, int layer, int id);
void clRaceCountNum_Load(void);
void clRaceCountNum_Unload(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLRACECOUNTNUM_H */
