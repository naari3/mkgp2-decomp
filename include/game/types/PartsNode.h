#ifndef GAME_TYPES_PARTSNODE_H
#define GAME_TYPES_PARTSNODE_H

#include "game/types/clMapEffectParts.h"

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
