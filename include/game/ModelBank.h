#ifndef GAME_MODELBANK_H
#define GAME_MODELBANK_H

struct ItemModelSet;
struct clCharSelTank;

void ItemModelSet_Destroy(void);
struct ItemModelSet *ItemModelSet_GetInstance(void);
void ModelBank_Destroy(void);
struct clCharSelTank *ModelBank_GetInstance(void);
extern "C" {


}

#include "game/clNormal3D.h"

/* The character-select model bank ("clCharSelTank" in its logs): one pair
 * of models (demo and select) per character. ModelBank_GetInstance builds
 * it, ModelBank_Destroy frees it; each unit defines the inline members it
 * uses. */
struct ModelPair {
    int id;
    clNormal3D *models[2]; /* demo, select */
    inline ModelPair(int n);
    inline ~ModelPair();
};

struct clCharSelTank {
    ModelPair *pairs[13];
    inline clCharSelTank();
    inline ~clCharSelTank();
};

#endif /* GAME_MODELBANK_H */
