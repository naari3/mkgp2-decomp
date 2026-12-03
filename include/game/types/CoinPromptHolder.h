#ifndef GAME_TYPES_COINPROMPTHOLDER_H
#define GAME_TYPES_COINPROMPTHOLDER_H

#include "game/types/SpritePairOwner.h"

struct CoinPromptHolder {
    SpritePairOwner *p;
    CoinPromptHolder(SpritePairOwner *q) : p(q) {}
    ~CoinPromptHolder() throw() { SpritePairOwner_dtor(p, 1); }
};

#endif /* GAME_TYPES_COINPROMPTHOLDER_H */
