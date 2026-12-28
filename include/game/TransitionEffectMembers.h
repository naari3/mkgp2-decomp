#ifndef GAME_TRANSITIONEFFECTMEMBERS_H
#define GAME_TRANSITIONEFFECTMEMBERS_H

/* A member of clScreenEffect without data (clScreenEffect.cpp). Under -sym on
 * its destructor goes to this header's .text. */

extern "C++" { /* includers wrap this header in extern "C" */

template <class T> struct TransitionEmptyMember {
    ~TransitionEmptyMember() {}
};

} /* extern "C++" */

#endif
