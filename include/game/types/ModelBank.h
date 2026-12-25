#ifndef GAME_TYPES_MODELBANK_H
#define GAME_TYPES_MODELBANK_H

#include "game/types/clNormal3D.h"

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

#endif /* GAME_TYPES_MODELBANK_H */
