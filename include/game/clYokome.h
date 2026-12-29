#ifndef GAME_CLYOKOME_H
#define GAME_CLYOKOME_H

extern "C" {

void JobRunner_Destroy(void);
struct JobRunner *JobRunner_GetInstance(void);
struct clJobRunner *clYokome_Create(void);

}

#endif /* GAME_CLYOKOME_H */
