#ifndef GAME_TYPES_PARTSNODE_H
#define GAME_TYPES_PARTSNODE_H

#include "game/types/clMapEffectParts.h"

/* One entry of a PartsList. prio is not an order but flag bits: Draw(mask)
 * draws the part when prio & mask, 0x20 draws it without fog, and 0x40 marks
 * a part SetHidden hid, which Update then skips. */
struct PartsNode {
    int kind;
    int prio;
    clMapEffectParts *parts;
    unsigned char done;
    PartsNode *next;

    PartsNode(int kind, int prio, clMapEffectParts *parts);
    int Append(int kind, int prio, clMapEffectParts *parts);
    ~PartsNode();
    clMapEffectParts *Find(unsigned int kind);
    void Update();
    void Draw(int mask);
    void SetHidden(int mask, unsigned char hide);
};

#endif /* GAME_TYPES_PARTSNODE_H */
