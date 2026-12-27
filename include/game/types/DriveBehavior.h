#ifndef GAME_TYPES_DRIVEBEHAVIOR_H
#define GAME_TYPES_DRIVEBEHAVIOR_H

/* How an item hit makes an enemy kart drive (clEnemyHitPosture.cpp): the
 * queue of reaction steps, each an item id whose EnemyItemTable drive type
 * says what to do, the speed and turn values they set, and the posture
 * matrix clEnemyThink multiplies in. Holds a std::deque, so its
 * users build with the MSL C++ headers. */
#include <deque>

struct KartDriver;
struct TornadoEffect;

struct DriveStep {
    int item;      /* index of g_enemyItemTable; 0 for the posture's lead-in step */
    int duration;
};

struct DriveMtx {
    float m[4][4];

    void Identity() {
        m[0][0] = 0.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 0.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 0.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 0.0f;
        m[3][3] = 1.0f;
        m[2][2] = 1.0f;
        m[1][1] = 1.0f;
        m[0][0] = 1.0f;
    }
};

class DriveBehavior {
public:
    DriveBehavior(KartDriver *owner, TornadoEffect *tornado);
    ~DriveBehavior();

    void Update();
    DriveMtx *GetMatrix();
    unsigned char IsItemLocked();
    unsigned char IsNoSpin();
    float GetSpeedScale();
    float GetAcceleration();
    float GetSpeedFactor();
    unsigned char ShouldSpin();
    void QueueItemReaction(int id);
    void ApplyDriveType(int item);

    KartDriver *owner;
    TornadoEffect *tornado;
    int item;      /* the item of the step being played; 0: none */
    int remaining;
    int direction;
    unsigned char itemLocked;
    unsigned char noSpin;    /* drive type 9: the run code may not start a spin */
    float speedScale;
    float acceleration;
    float speedFactor;
    float phase;
    unsigned char spin;      /* ShouldSpin; set by drive type 12 */
    unsigned char pad29[7];
    DriveMtx mtx;
    std::deque<DriveStep> queue;
};

#endif /* GAME_TYPES_DRIVEBEHAVIOR_H */
