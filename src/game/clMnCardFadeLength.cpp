/*
 * The message fade length of the card tasks (0x801FD320, between
 * clMnCardT02.cpp and clMnCardT0Interface.cpp).
 *
 * All that the target has here is a static initializer that copies another
 * unit's constant into .sbss, with its .ctors entry. Readers (clMnCardT02)
 * load the value across stores, which only a const object allows, so this is
 * a constant initialised from a constant the compiler could not see.
 *
 * Its own unit is an inference from the position: a unit's static
 * initializer is always its last function, and this one comes after
 * clMnCardT02's inline Finish and before clMnCardT0Interface's destructor.
 */
#include "game/types/clMnCardClasses.h"

extern const int g_mnFadeFrames;

extern const int g_cardFadeLength = g_mnFadeFrames;
