#ifndef GAME_TYPES_DRIVEBEHAVIOR_H
#define GAME_TYPES_DRIVEBEHAVIOR_H

#include "game/types/Matrix44.h"
/* How an item hit makes an enemy kart drive (clEnemyHitPosture.cpp): the
 * queue of reaction steps, each an item id whose EnemyItemTable drive type
 * says what to do, the speed and turn values they set, and the posture
 * matrix clEnemyThink multiplies in. Holds a std::deque, so its
 * users build with the MSL C++ headers. */
#include <deque>

struct KartDriver;
struct KartVisual;

struct DriveStep {
    int item;      /* index of g_enemyItemTable; 0 for the posture's lead-in step */
    int duration;
};

class DriveBehavior {
public:
    DriveBehavior(KartDriver *owner, KartVisual *visual);
    ~DriveBehavior();

    void Update();
    Matrix44 *GetMatrix();
    unsigned char IsItemLocked();
    unsigned char IsNoJump();
    float GetYawBias();
    inline float Weave(float limit, float step); /* the next yaw of a run from side to side */
    float GetTurnStep();
    float GetSpeedFactor();
    unsigned char ShouldJump();
    void QueueItemReaction(int id);
    void ApplyDriveType(int item);

    KartDriver *owner;
    KartVisual *visual;
    int item;      /* the item of the step being played; 0: none */
    int remaining;
    int direction;
    unsigned char itemLocked;
    unsigned char noJump;    /* drive type 9: the run code may not start a jump */
    float yawBias;
    float turnStep;
    float speedFactor;
    float phase;
    unsigned char jump;      /* ShouldJump; set by drive type 12 */
    unsigned char pad29[7];
    Matrix44 mtx;
    std::deque<DriveStep> queue;
};

#endif /* GAME_TYPES_DRIVEBEHAVIOR_H */
