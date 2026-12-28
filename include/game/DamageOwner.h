#ifndef GAME_DAMAGEOWNER_H
#define GAME_DAMAGEOWNER_H
#include "game/types/size_t.h"
extern "C++" {
#include "game/types/operator_new.h"
}
/* The owning pointer CarDamageActions keeps each damage action in: one
 * weak destructor (with its throw() EH region) per action class. */
template<class T> struct DamageOwner {
    T* p;
    DamageOwner(T* value):p(value) {}
    ~DamageOwner() throw() { delete p; }
};
#endif
