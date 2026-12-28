#ifndef GAME_TYPES_HITPOSTUREMGR_H
#define GAME_TYPES_HITPOSTUREMGR_H

/* A computer kart's hit-posture manager (clEnemyHitPosture.cpp): it owns one
 * of each posture and plays the one an item hit asks for. C++ only. */

#include <memory>

extern "C" {
double sin(double);
double cos(double);
}

struct KartDriver;
struct TornadoEffect;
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

class HitPostureMgr {
public:
    HitPostureMgr(KartDriver *kart, TornadoEffect *effect);
    ~HitPostureMgr();

    void Update();
    Mtx44f *GetRotMatrix();
    Mtx44f *GetTransMatrix();
    int GetState();
    unsigned char IsBlocking() const;
    unsigned char IsDone() const;
    float GetScale();
    float *GetPush();
    void ForcePosture(int state);
    void ApplyItemHit(int item, struct ItemObject *other);
    void SetHold(int hold);
    void ClearItem();

    KartDriver *kart;
    TornadoEffect *effect;
    int unused08;   /* unused*: cleared by the constructor, never read */
    int state;
    unsigned char hold;
    int pad14;
    int unused18;
    float push[3];
    int savedItem;
    int unused2C;
    int item;
    int timer;
    float scale;
    Mtx44f rot;
    Mtx44f trans;
    clEnemyHitPostureInterface *cur;
    clEnemyHitPostureInterface *actions[11];
    std::auto_ptr<clEnemyHitNormal> normal;
    std::auto_ptr<clEnemyHitSmall> small;
    std::auto_ptr<clEnemyHitMedium> medium;
    std::auto_ptr<clEnemyHitLarge> large;
    std::auto_ptr<clEnemyHitFuttobi> futtobi;
    std::auto_ptr<clEnemyHitGaraga> garaga;
    std::auto_ptr<clEnemyHitPress> press;
    std::auto_ptr<clEnemyHitAir> air;
    std::auto_ptr<clEnemyHitSlip> slip;
    std::auto_ptr<clEnemyHitTornado> tornado;
    std::auto_ptr<clEnemyHitJump> jump;
};

#endif /* GAME_TYPES_HITPOSTUREMGR_H */
