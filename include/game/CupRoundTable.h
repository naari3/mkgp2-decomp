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
int CupRoundTable_GetCourse(struct CupRoundTable *self, int cup, int roundIndex);
int CupRoundTable_GetVariant(struct CupRoundTable *self, int cup, int roundIndex);
int CupRoundTable_GetReverse(struct CupRoundTable *self, int cup, int roundIndex);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CUPROUNDTABLE_H */
