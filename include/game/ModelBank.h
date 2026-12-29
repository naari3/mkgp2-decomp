#ifndef GAME_MODELBANK_H
#define GAME_MODELBANK_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemModelSet;
struct ModelBank;

extern "C" {

void ItemModelSet_Destroy(void);
struct ItemModelSet *ItemModelSet_GetInstance(void);
void ModelBank_Destroy(void);
struct ModelBank *ModelBank_GetInstance(void);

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

struct ModelBank {
    ModelPair *pairs[13];
    inline ModelBank();
    inline ~ModelBank();
};

#endif /* GAME_MODELBANK_H */
