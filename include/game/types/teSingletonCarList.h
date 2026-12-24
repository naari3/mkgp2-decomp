#ifndef GAME_TYPES_TESINGLETONCARLIST_H
#define GAME_TYPES_TESINGLETONCARLIST_H

/* car.cpp's singleton base for clCollPlayer: the constructor publishes the
 * instance in g_carObjectList (teSingleton<clCollPlayer>::ms_instance in the
 * original, see game/types/teSingleton.h). It lives in a header because the
 * unit is built with -sym on and the target has the weak destructor in a .text
 * of its own, behind <list>'s. Include it only from car.cpp, after
 * g_carObjectList. */
template <class T> class teSingleton {
public:
    teSingleton() { *(teSingleton **)&g_carObjectList = this; }
    virtual ~teSingleton() {}
};

#endif
