#ifndef GAME_SHARED_PARAM_TABLE_H
#define GAME_SHARED_PARAM_TABLE_H

/* A 42-int table some shared header defined as a static const, like
 * speed_curves.h (which follows it where a unit carries both): every unit
 * that included it has its own copy in .rodata, and nothing reads it.
 * clMnYesNoWindow.cpp and clMiyazaki.cpp hold the same values (named, since
 * code there reads through it as a base). */
static const int sSharedParamTable[42] = {
    96, 255, 0, 200, 64, 0, 0, 96,
    255, 0, 96, 255, 0, 96, 255, 0,
    96, 255, 0, 96, 255, 0, 96, 255,
    0, 96, 255, 0, 96, 255, 0, 96,
    255, 0, 96, 255, 0, 96, 255, 0,
    96, 255
};

#endif
