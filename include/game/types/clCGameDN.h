#ifndef GAME_TYPES_CLCGAMEDN_H
#define GAME_TYPES_CLCGAMEDN_H

#include "game/types/Matrix44.h"
#include "game/types/clCGame.h"
#include "game/types/Vec.h"
#include "game/types/TimerDisplay.h"
#include "game/types/GoalLinePair.h"

/* The jump-distance mini-game (MiniGame "DN"): drive off the ramp, the
 * distance flown past the goal line is scored and paid out in coins.
 * Everything is in clCGameDN.cpp, the per-frame physics, the gameplay state
 * machine and the landing prediction included. */

struct clCarObject;
struct LakituStart;
struct clMap;
struct clCamera;
struct ChallengeGoalCamera;
struct ItemSelectChildSprite;
struct clShadow;
struct HSD_LObj;
struct HudManager;
struct KartMovement;
struct clCSModel;

/* The camera of the jump-distance game (clCGameDN::Update sets the state): it
 * leaves the race camera alone (JDCAM_FOLLOW), watches a hop from the side
 * (JDCAM_HOP), waits at the predicted landing point (pos, PredictLanding)
 * during the flight (JDCAM_FLIGHT_START, then JDCAM_FLIGHT), and after the
 * landing rises away along vel for 30 frames (JDCAM_LANDED). */
enum {
    JDCAM_FOLLOW = 0,
    JDCAM_HOP = 1,
    JDCAM_FLIGHT_START = 2,
    JDCAM_FLIGHT = 3,
    JDCAM_LANDED = 4
};
struct JDCamera {
    int state;
    clCamera *cobj;
    Vec pos;
    Vec vel;
    float t;
    JDCamera(clCamera *camera);
    float Wave() const;
    void Place(const Vec &at, float vx, float vy, float vz);
    void UpdateJumpCamera();
};

/* A line across the course; normal points the way the kart must cross. */
struct GoalLine {
    const Vec *pts;
    Vec normal;
    Vec dir;
    GoalLine(const GoalLinePair *pair);
    unsigned char IsInFront(float (*mtx)[4]);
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
    Matrix44 delta;
    Matrix44 mtx;
    ~JumpGauge();
    void Set(int n);
    void Start();
    JumpGauge();
    void Update(clCarObject *car);
    void Begin(clCarObject *car);
};

/* One spark behind a rising coin. */
struct CoinSpark {
    int age; /* 0 to 9 frames, -1 not shown */
    float x, y;
    int pad;
    void Tick(float rise);
};

struct GridCoin {
    float x,y,rot,alpha;
    int frame,visible;
    CoinSpark sparks[5];
};

/* The coin grid of the result: pending coins pop in one by one at next. */
struct LandingGrid {
    clCSModel *models[2]; /* the coin and the spark */
    int next,pending,delay;
    float spin;
    int sparkRnd; /* index into g_randTable64 */
    ~LandingGrid();
    GridCoin rising[15];  /* turns fast and fades out, leaving sparks */
    GridCoin settled[15]; /* fades in at the place after it and stays */
    LandingGrid(const char *m0, const char *m1, const Vec *pos, const float *xs, const float *ys);
    void Update();
    void DrawCoin(GridCoin *coin);
    void Draw();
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
    clMap *env;
    clCamera *scene;
    ChallengeGoalCamera *goalCam;
    struct ItemSelectChildSprite *itemSlot;
    clShadow *shadow;
    HSD_LObj *lights;
    HudManager *hud;
    TimerDisplay *timer;
    GoalLine *lines[3];
    JumpGauge *gauge;
    JDCamera *jumpCam;
    unsigned char ready;
    bool reached;
    int endDelay;
    int resultFrames;
    int state;
    float target;
    float distance;
    Vec last;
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
    void ShowResult();
    void CountTimeDown();
    clCGameDN();
    virtual void Draw();
    virtual ~clCGameDN();
    void HandlePhysics();
    void UpdateGameplay();
    void CheckLeap();
    void PredictLanding();
    void TickLaunch();
    unsigned char IsLeaving();
    void StartFlight();
    void StartFlightInZone();

    unsigned char AddDistance();
};

#endif /* GAME_TYPES_CLCGAMEDN_H */
