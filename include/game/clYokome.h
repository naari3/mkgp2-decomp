#ifndef GAME_CLYOKOME_H
#define GAME_CLYOKOME_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

void JobRunner_Destroy(void);
struct JobRunner *JobRunner_GetInstance(void);
struct clJobRunner *clYokome_Create(void);

}

#endif /* GAME_CLYOKOME_H */
