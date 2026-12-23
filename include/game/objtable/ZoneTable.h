#ifndef GAME_OBJTABLE_ZONETABLE_H
#define GAME_OBJTABLE_ZONETABLE_H

/* game/objtable/ZoneTable.cpp: the course's zone volumes, built when a race
 * starts. The callers see the table as void *, so ZoneTable.cpp keeps its
 * typed definitions. */

#ifdef __cplusplus
extern "C" {
#endif

int ZoneTable_FindContaining(void *zones, void *pos);
void *ZoneTable_Get(void);
void ZoneTable_Destroy(void);
void ZoneTable_Create(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_OBJTABLE_ZONETABLE_H */
