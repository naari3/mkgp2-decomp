#ifndef GAME_TYPES_ESOWN_H
#define GAME_TYPES_ESOWN_H

/* Owning pointer of the nsEffectSteering owner (EffectSteering.c). Its
 * out-of-line destructors come from this header: under -sym on they are
 * generated right after the constructor that needs them for its cleanup and
 * placed in this header's .text, after the .c file's functions. */
struct ESCtor;

template <class T> struct ESOwn {
    T *p;
    ESOwn(ESCtor *s) : p(new T(s)) {}
    ~ESOwn() throw() { delete p; }
};

#endif /* GAME_TYPES_ESOWN_H */
