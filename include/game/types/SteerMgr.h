#ifndef GAME_TYPES_STEERMGR_H
#define GAME_TYPES_STEERMGR_H

/* A computer kart's hit-posture manager (clEnemyHitPosture.cpp): it owns one
 * of each posture and plays the one an item hit asks for. C++ only. */

#include "game/SteerPtr.h"

extern "C" {
double sin(double);
double cos(double);
}

struct KartDriver;
class clEnemyHitPostureInterface;
class clEnemyHitNormal;
class clEnemyHitSmall;
class clEnemyHitMedium;
class clEnemyHitLarge;
class clEnemyHitFuttobi;
class clEnemyHitGaraga;
class clEnemyHitPress;
class clEnemyHitAir;
class clEnemyHitSlip;
class clEnemyHitTornado;
class clEnemyHitJump;

struct Mtx44f {
    float m[4][4];

    void Identity() {
        int i, j;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                m[i][j] = 0.0f;
            }
        }
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    }

    void Init() {
        int i;
        for (i = 0; i < 16; i++) {
            (&m[0][0])[i] = 0.0f;
        }
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    }

    void SetTrans(float x, float y, float z) {
        m[3][0] = x;
        m[3][1] = y;
        m[3][2] = z;
    }

    void Copy(const Mtx44f &o) {
        int i, j;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                m[i][j] = o.m[i][j];
            }
        }
    }

    void RotX(float a) {
        float c;
        float s;
        Identity();
        c = cos(a);
        s = sin(a);
        m[2][2] = c;
        m[2][1] = -s;
        m[1][2] = s;
        m[1][1] = c;
    }

    void RotY(float a) {
        float c;
        float s;
        Identity();
        c = cos(a);
        s = sin(a);
        m[0][0] = c;
        m[0][2] = -s;
        m[2][0] = s;
        m[2][2] = c;
    }

    void Mul(const Mtx44f &b) {
        float r[16];
        float *t = r;
        int j;
        int n;
        int i;
        n = 0;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                float s = (&m[0][0])[n + 0] * (&b.m[0][0])[j];
                s += (&m[0][0])[n + 1] * (&b.m[0][0])[4 + j];
                s += (&m[0][0])[n + 2] * (&b.m[0][0])[8 + j];
                s += (&m[0][0])[n + 3] * (&b.m[0][0])[12 + j];
                t[n + j] = s;
            }
            n += 4;
        }
        for (i = 0; i < 16; i++) {
            (&m[0][0])[i] = t[i];
        }
    }
};

class SteerMgr {
public:
    SteerMgr(KartDriver *kart, void *effect);
    ~SteerMgr();

    void Update();
    Mtx44f *GetRotMatrix();
    Mtx44f *GetTransMatrix();
    int GetState();
    unsigned char IsBlocking() const;
    unsigned char IsDone() const;
    float GetScale();
    float *GetPush();
    void ForcePosture(int state);
    void ApplyItemHit(int item, char *other);
    void SetHold(int hold);
    void ClearItem();

    KartDriver *kart;
    void *effect;
    int pad08;
    int state;
    unsigned char hold;
    int pad14;
    int pad18;
    float push[3];
    int savedItem;
    int pad2C;
    int item;
    int timer;
    float scale;
    Mtx44f rot;
    Mtx44f trans;
    clEnemyHitPostureInterface *cur;
    clEnemyHitPostureInterface *actions[11];
    SteerPtr<clEnemyHitNormal> a0;
    SteerPtr<clEnemyHitSmall> a1;
    SteerPtr<clEnemyHitMedium> a2;
    SteerPtr<clEnemyHitLarge> a3;
    SteerPtr<clEnemyHitFuttobi> a4;
    SteerPtr<clEnemyHitGaraga> a5;
    SteerPtr<clEnemyHitPress> a6;
    SteerPtr<clEnemyHitAir> a7;
    SteerPtr<clEnemyHitSlip> a8;
    SteerPtr<clEnemyHitTornado> a9;
    SteerPtr<clEnemyHitJump> a10;
};

#endif /* GAME_TYPES_STEERMGR_H */
