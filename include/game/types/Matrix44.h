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
#ifdef __cplusplus
    void Identity()
    {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                m[i][j] = 0.0f;
            }
        }
        m[3][3] = 1.0f;
        m[2][2] = 1.0f;
        m[1][1] = 1.0f;
        m[0][0] = 1.0f;
    }
#endif
};

#endif /* GAME_TYPES_MATRIX44_H */
