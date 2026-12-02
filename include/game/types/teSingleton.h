#ifndef GAME_TYPES_TESINGLETON_H
#define GAME_TYPES_TESINGLETON_H

/* The game's singleton base (RTTI name "teSingleton<T>"): the constructor
 * publishes the instance, the destructor is an inline virtual. Units built
 * with -sym on get its destructor in this header's .text. */
template <class T> class teSingleton {
public:
    teSingleton() { ms_instance = (T *)this; }
    virtual ~teSingleton() {}
    static T *ms_instance;
};

#endif
