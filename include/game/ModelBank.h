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

#endif /* GAME_MODELBANK_H */
