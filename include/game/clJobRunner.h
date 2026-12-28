#ifndef GAME_CLJOBRUNNER_H
#define GAME_CLJOBRUNNER_H

/* Functions of clJobRunner.cpp that other units call. */

#include "game/types/clJobRunner.h"

extern "C" {

int Scene_Update(struct clJobRunner *scene);
void Scene_Draw(struct clJobRunner *scene);

}

#endif /* GAME_CLJOBRUNNER_H */
