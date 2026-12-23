#ifndef GAME_FLOWCARD_OWN_HPP
#define GAME_FLOWCARD_OWN_HPP

/* Destructors of the card flow's owning pointers (Own is declared in
 * game/types/clFlowCard.h). A header of their own: under -sym on the target
 * has the four kept instances together in the last .text of the unit, behind
 * the keyboard destructors, whatever function used them first. */

template <class T> inline Own<T>::~Own() throw() { delete p; }

/* Same as Own, but its destructor is never inlined. */
template <class T> struct OwnX {
    T *p;
    OwnX(T *q) throw() : p(q) {}
    ~OwnX() throw();
    T *operator->() const throw() { return p; }
};

template <class T> inline OwnX<T>::~OwnX() throw() {
    delete p;
}

#endif /* GAME_FLOWCARD_OWN_HPP */
