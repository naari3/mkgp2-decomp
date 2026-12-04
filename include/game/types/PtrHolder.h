#ifndef GAME_TYPES_PTRHOLDER_H
#define GAME_TYPES_PTRHOLDER_H

#include "game/types/clCSModel.h"

/* Owns one result-screen model (clCSResultChallenge's coin and spark). */
struct PtrHolder {
    clCSModel *p;
    PtrHolder(clCSModel *q) : p(q) {}
    ~PtrHolder() throw();
};

#endif /* GAME_TYPES_PTRHOLDER_H */
