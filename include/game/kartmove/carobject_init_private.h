#ifndef GAME_KARTMOVE_CAROBJECT_INIT_PRIVATE_H
#define GAME_KARTMOVE_CAROBJECT_INIT_PRIVATE_H

#include "game/kartmove/carobject_private.h"

struct MovementSettings {
    int speedClass;
    float field0c, field10, field14, field18, field1c;
    unsigned char field20, field21;
    bool field22;
    unsigned char pad_23;
    int speedTable, field28;
    MovementSettings(int, int, bool);
};

struct MovementState {
    CarTrivial vector;
    float scale, value;
    MovementState(float, float);
    ~MovementState();
};

/* These members use the shared out-of-line vector cleanup during unwinding. */
struct MovementVector : Vec3 {
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    ~MovementVector();
};

struct CarMovementInit {
    void *owner;
    unsigned char *config;
    MovementSettings settings;
    float wallDamping;
    unsigned char field30, pad31[7];
    float field38, field3c;
    MovementVector pos, prev;
    Matrix44 orientation, previous, matrixD8, matrix118;
    MovementVector v158, v164, v170, v17c, v188, v194, v1a0;
    MovementState state;
    float field1c0, pad1c4, yaw;
    float field1cc, field1d0, pad1d4;
    float field1d8, damping, currentSpeed, field1e4, field1e8;
    MovementVector v1ec, v1f8;
    Matrix44 matrix204;
    unsigned char hit, frontHit, rearHit, pad247;
    int hitTimer;
    float field24c, field250;
    unsigned char flags[4];
    CarElem elems[4];
    float wheelValues[4];
    MovementVector v298, v2a4, v2b0;
    unsigned char field2bc, airborne, landed, pad2bf;
    int field2c0, flagsL, flagsR, pad2cc, pad2d0;
    float field2d4, field2d8;
    unsigned char field2dc, pad2dd[3];
    float coinBonus, field2e4, field2e8, field2ec, mueScale, spdScale, field2f8;
    unsigned char field2fc, field2fd, field2fe, pad2ff;
    float field300;
    MovementVector v304, v310;
    int pad31c;
    void *field320;
    CarMovementInit(void *, unsigned char *, void *, float, float, float);
};

typedef char CarMovementInitSizeCheck[(sizeof(CarMovementInit) == 0x324) ? 1 : -1];


#endif
