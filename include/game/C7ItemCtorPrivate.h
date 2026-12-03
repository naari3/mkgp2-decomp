#ifndef C7_ITEM_CTOR_PRIVATE_H
#define C7_ITEM_CTOR_PRIVATE_H
#include "game/C7ItemOwnersPrivate.h"
/* The vector class of the CarBodyDamage effects. Its data is a plain base
 * (the cross-product helpers take the base type), and its copy constructor
 * copies member by member: the implicit copy of a class with a base copies
 * words (lwz/stw), the target copies floats. */
struct C7VecData { float x, y, z; };
struct C7Vec : C7VecData {
    C7Vec() {}
    C7Vec(const C7Vec &o) { x = o.x; y = o.y; z = o.z; }
    ~C7Vec() {}
};
#endif
