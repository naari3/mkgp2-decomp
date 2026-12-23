#ifndef GAME_TYPES_ENEMYRUNMATRIX_H
#define GAME_TYPES_ENEMYRUNMATRIX_H

/* clEnemyRunInterface's world matrix (4x4, row major) and the product the
 * enemy-run code builds it with. C++ only. */
struct EnemyRunMatrix {
    float m[16];
    void clear() {
        for(int i=0;i<16;i++) m[i]=0.0f;
    }
    void identity() {
        clear();
        m[0]=m[5]=m[10]=m[15]=1.0f;
    }
    static float dotProduct(const float *row, const float *column) {
        float value=row[0]*column[0];
        value+=row[1]*column[4];
        value+=row[2]*column[8];
        value+=row[3]*column[12];
        return value;
    }
    EnemyRunMatrix &operator*=(const EnemyRunMatrix &b) {
        EnemyRunMatrix result;
        const float *row;
        const float *column;
        float *output=result.m;
        const float *right=b.m;
        int n=0;
        for(int i=0;i<4;i++) {
            row=&m[n];
            column=right;
            for(int j=0;j<4;j++,column++) {
                float value=dotProduct(row,column);
                output[n+j]=value;
            }
            n+=4;
        }
        for(int i=0;i<16;i++) m[i]=result.m[i];
        return *this;
    }
};
#endif /* GAME_TYPES_ENEMYRUNMATRIX_H */
