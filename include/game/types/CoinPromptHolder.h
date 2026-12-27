#ifndef GAME_TYPES_COINPROMPTHOLDER_H
#define GAME_TYPES_COINPROMPTHOLDER_H

#include "game/types/SpritePairOwner.h"

struct CoinPromptHolder {
    SpritePairOwner *p;
    CoinPromptHolder(SpritePairOwner *q) : p(q) {}
    ~CoinPromptHolder() throw() { delete p; }
};

#endif /* GAME_TYPES_COINPROMPTHOLDER_H */
