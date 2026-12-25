#ifndef GAME_CUPROUNDTABLE_H
#define GAME_CUPROUNDTABLE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct CupRoundTable;

#ifdef __cplusplus
extern "C" {
#endif

struct CupRoundTable *CupRoundTable_GetInstance(void);
void CupRoundTable_Destroy(void);
int CupRoundTable_GetCourse(void *p, int cup, int roundIndex);
int CupRoundTable_GetVariant(void *p, int cup, int roundIndex);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int CupRoundTable_GetRound(void *, int, int);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CUPROUNDTABLE_H */
