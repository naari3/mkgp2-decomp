#ifndef GAME_KEEPWITHIN_H
#define GAME_KEEPWITHIN_H

/* Limits a value in place. C++ only.
 * (Clamp.h has the templates that return the limited value.) */

template <class T, class L>
inline void KeepAtLeast(T &value, L lowest) {
    if (value < lowest) {
        value = lowest;
    }
}

template <class T, class L>
inline void KeepAtMost(T &value, L highest) {
    if (highest < value) {
        value = highest;
    }
}

template <class T, class L>
inline void KeepWithin(T &value, L lowest, L highest) {
    KeepAtLeast(value, lowest);
    KeepAtMost(value, highest);
}

#endif /* GAME_KEEPWITHIN_H */
