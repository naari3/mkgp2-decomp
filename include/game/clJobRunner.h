#ifndef GAME_CLJOBRUNNER_H
#define GAME_CLJOBRUNNER_H

/* Functions of clJobRunner.cpp that other units call. */

#include "game/types/clJobRunner.h"

#ifdef __cplusplus
extern "C" {
#endif

void *__dt__11clJobRunnerFv(void *self, short flag);
int Scene_Update(struct clJobRunner *scene);
void Scene_Draw(struct clJobRunner *scene);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLJOBRUNNER_H */
