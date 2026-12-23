#ifndef GAME_TYPES_CMUQUAT_H
#define GAME_TYPES_CMUQUAT_H

/* The quaternion of car.cpp's MainUpdate: a constructor that zeroes it and an
 * empty destructor. Its out-of-line destructor is Quat_Dtor
 * (tools/extab_user_renames.json), which other units' tables name as well;
 * under -sym on it gets the .text of this header. */
struct CmuQuat {
    float x, y, z, w;
    CmuQuat() { x = y = z = w = 0.0f; }
    ~CmuQuat() {}
};

#endif
