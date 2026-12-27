#ifndef GAME_TYPES_CLCGAMEDN_H
#define GAME_TYPES_CLCGAMEDN_H

#include "game/types/clCGame.h"
#include "game/types/Vec3.h"

/* The jump-distance mini-game (MiniGame "DN"): drive off the ramp, the
 * distance flown past the goal line is scored and paid out in coins.
 * Everything is in clCGameDN.cpp, the per-frame physics, the gameplay state
 * machine and the landing prediction included. */

struct clCarObject;
struct LakituStart;
struct CourseEnvironment;
struct clCamera;
struct ChallengeGoalCamera;
struct ItemSelectChildSprite;
struct clShadow;
struct HSD_LObj;
struct HudManager;
struct KartMovement;
struct SpriteHandle;
struct clCSModel;

#include "game/types/TimerDisplay.h"

/* The intro camera: swings round the start (1), then drifts (4). */
struct JDCamera {
    int state;
    clCamera *cobj;
    Vec3 pos;
    Vec3 vel;
    float t;
    JDCamera(clCamera *s);
};

#include "game/types/GoalLinePair.h"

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
    void Update(clCarObject *car);
};

struct GridSlot { int age; float x,y; int pad; };

struct GridCell {
    float x,y,rot,alpha;
    int frame,visible;
    GridSlot slots[5];
};

/* The coin grid of the result: pending coins pop in one by one at next. */
struct LandingGrid {
    clCSModel *markers[2];
    int next,pending,delay;
    float spin;
    int sparkle;
    ~LandingGrid();
    GridCell cells[15];
    GridCell cells2[15];
    LandingGrid(const char *m0, const char *m1, const Vec3 *pos, const float *xs, const float *ys);
    void Update();
};

struct clCGameDN : clCGame {
    /* state: UpdateGameplay's steps of the jump */
    enum State {
        STATE_DRIVE = 0,      /* on the ground before the start zone */
        STATE_HOP = 1,        /* off the ground elsewhere: the gauge runs */
        STATE_FLIGHT = 2,     /* left the start zone; the landing is predicted */
        STATE_LANDED = 3,     /* steered on to the second line */
        STATE_STOPPING = 4,   /* braking to a stop */
        STATE_FINISHED = 5
    };
    struct clCarObject *car;
    LakituStart *lakitu;
    CourseEnvironment *env;
    clCamera *scene;
    ChallengeGoalCamera *goalCam;
    struct ItemSelectChildSprite *itemSlot;
    clShadow *shadow;
    HSD_LObj *lights;
    HudManager *hud;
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
    unsigned char unused6C, unused6D;   /* only cleared, by the constructor */
    KartMovement *sim;
    float launchTimer;
    unsigned char unused78;             /* the same */
    LandingGrid *grid;
    int coinIdx;
    int coinCount;
    unsigned char pastGoal;
    virtual int Update();
    clCGameDN();
    virtual void Draw();
    virtual ~clCGameDN();
    void HandlePhysics();
    void UpdateGameplay();
    void PredictLanding();
};

#endif /* GAME_TYPES_CLCGAMEDN_H */
