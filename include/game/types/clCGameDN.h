#ifndef GAME_TYPES_CLCGAMEDN_H
#define GAME_TYPES_CLCGAMEDN_H

#include "game/types/clCGame.h"
#include "game/types/Vec3.h"

/* The jump-distance mini-game (MiniGame "DN"): drive off the ramp, the
 * distance flown past the goal line is scored and paid out in coins.
 * Constructor, Update and Draw are in clCGameDN.cpp; the per-frame physics
 * and the gameplay state machine are JumpDistanceMode_HandlePhysics.c and
 * JumpDistanceMode_UpdateGameplay.c. */

struct CarObject;
struct LakituStart;
struct CourseEnvironment;
struct clCamera;
struct ChallengeGoalCamera;
struct ItemSlot;
struct clShadow;
struct HSD_LObj;
struct HUD;
struct KartMovement;
struct SpriteHandle;
struct LandingMarker;

/* The distance readout; it slides off screen once the run is over. */
struct TimerDisplay {
    int value;
    int pad4;
    unsigned char exiting;
    float slide;
    SpriteHandle *digits[7];
    TimerDisplay(int);
    ~TimerDisplay();
};

/* The intro camera: swings round the start (1), then drifts (4). */
struct JDCamera {
    int state;
    void *cobj;
    Vec3 pos;
    Vec3 vel;
    float t;
    JDCamera(void *s);
};

struct GoalLinePair {
    Vec3 fwd[2];
    Vec3 rev[2];
};

/* A line across the course; normal points the way the kart must cross. */
struct GoalLine {
    const Vec3 *pts;
    Vec3 normal;
    Vec3 dir;
    GoalLine(const GoalLinePair *pair);
};

/* Slow motion while the kart is in the air: running is set for the jump,
 * step is the time scale. */
struct JumpGauge {
    unsigned char start, running, landed;
    int count;
    int div;
    float step;
    float spin;
    float lift;
    float delta[16];
    float mtx[16];
    ~JumpGauge();
    void Set(int n);
    JumpGauge();
};

struct GridSlot { int age; float x,y; int pad; };

struct GridCell {
    float x,y,rot,alpha;
    int frame,visible;
    GridSlot slots[5];
};

/* The coin grid of the result: pending coins pop in one by one at next. */
struct LandingGrid {
    LandingMarker *markers[2];
    int next,pending,delay;
    float spin;
    int sparkle;
    ~LandingGrid();
    GridCell cells[15];
    GridCell cells2[15];
    LandingGrid(const char *m0, const char *m1, const Vec3 *pos, const float *xs, const float *ys);
};

struct clCGameDN : clCGame {
    CarObject *car;
    LakituStart *lakitu;
    CourseEnvironment *env;
    clCamera *scene;
    ChallengeGoalCamera *goalCam;
    ItemSlot *itemSlot;
    clShadow *shadow;
    HSD_LObj *lights;
    HUD *hud;
    TimerDisplay *timer;
    GoalLine *lines[3];
    JumpGauge *gauge;
    JDCamera *introCam;
    unsigned char ready;
    unsigned char reached;
    int endDelay;
    int resultFrames;
    int state;
    float target;
    float distance;
    Vec3 last;
    float speed;
    unsigned char x6C, x6D;
    KartMovement *sim;
    float launchTimer;
    unsigned char x78;
    LandingGrid *grid;
    int coinIdx;
    int coinCount;
    unsigned char pastGoal;
    virtual int Update();
    clCGameDN();
    virtual void Draw();
    virtual ~clCGameDN();
};

#endif /* GAME_TYPES_CLCGAMEDN_H */
