#ifndef GAME_TYPES_PARTSLIST_H
#define GAME_TYPES_PARTSLIST_H

#include "game/types/PartsNode.h"
#include "game/types/clMapEffectParts.h"

/* A course map effect's animated parts (clMapEffect), each with its kind
 * bit and draw flags (PartsNode), updated and drawn in the order added. */
struct PartsList {
    PartsNode *head;

    PartsList() {
        head = 0;
    }

    ~PartsList();
    int Add(int kind, int prio, clMapEffectParts *parts);
    clMapEffectParts *Find(unsigned int kind);
    void Update();
    void Draw(int mask);
    void SetHidden(int mask, unsigned char hide);
};

#endif /* GAME_TYPES_PARTSLIST_H */
