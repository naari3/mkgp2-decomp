#ifndef GAME_TYPES_MATRIX44_H
#define GAME_TYPES_MATRIX44_H

/* A 4x4 float matrix (row major). KartMovement reads it as m[row][col],
 * CoinSystem walks it as v[16]. */
typedef struct Matrix44 Matrix44;
struct Matrix44 {
    union {
        float m[4][4];
        float v[16];
    };
};

#endif /* GAME_TYPES_MATRIX44_H */
