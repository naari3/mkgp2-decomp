#ifndef GAME_JUMPDISTANCEMODE_H
#define GAME_JUMPDISTANCEMODE_H
#include "game/types/size_t.h"

/*
 * Jump-distance minigame mode (ctor JumpDistanceMode_Init, __vt__9clCGameKP
 * __vt__9clCGameDN). Field names follow src/game/JumpDistanceMode_Init.c.
 *
 *   GameModeBase (ctor GameMode_BaseInit, dtor __dt__11clJobRunnerFv)
 *     ModeBase (__vt__9clCGameKP __vt__7clCGame, dtor __dt__7clCGameFv)
 *       JumpDistanceMode
 */

void *operator new(size_t size);
void operator delete(void *p) throw();

struct CarObject;
struct KartMovement;
struct LakituStart;
struct CourseEnvironment;
struct ChallengeGoalCamera;
struct ItemSlot;
struct HsdObj;
struct HUD;
struct TimerDisplay;
struct GoalLine;
struct ScenePos;

extern "C" {
unsigned char SoundMgr_IsActive(int se);
void SoundMgr_Stop(int se);
}

/* 2D sprite model (clCSModel_SetAlpha alpha, clCSModel_SetRotationY rotation, clCSModel_SetScreenPos position). */
struct LandingMarker {
    virtual ~LandingMarker();
    virtual void Draw();
};

extern "C" {
void clCSModel_SetScreenPos(LandingMarker *m, float x, float y);
void clCSModel_SetRotationY(LandingMarker *m, float deg);
void clCSModel_SetAlpha(LandingMarker *m, float alpha);
}

/* Sparkle that rises from a cell for 10 frames (age < 0 = unused). */
struct GridSlot {
    int age;
    float x;
    float y;
    int pad;
};

struct GridCell {
    float x;
    float y;
    float rot;
    float alpha;
    int frame;
    int visible;
    GridSlot slots[5];
};

/* Result grid: 15 cells pop in one by one, then swap to the settled cells2. */
struct LandingGrid {
    LandingMarker *markers[2];
    int next;
    int pending;
    int delay;
    float spin;
    int sparkle;
    GridCell cells[15];
    GridCell cells2[15];
    ~LandingGrid() {
        delete markers[0];
        delete markers[1];
    }
};

/* Kart launch helper: plays the kart forward in steps of `div` frames. */
struct JumpGauge {
    unsigned char start;
    unsigned char running;
    unsigned char landed;
    int count;
    int div;
    float step;
    float spin;
    float lift;
    float delta[16];
    float mtx[16];
    ~JumpGauge() {
        if (SoundMgr_IsActive(0x42)) {
            SoundMgr_Stop(0x42);
        }
    }
};

struct Scene3D {
    virtual ~Scene3D();
    virtual unsigned char Ready();
    virtual void Render();
};

#include "game/types/VObj.h"

struct GameModeBase {
    virtual int Update();
    virtual void Draw();
    virtual ~GameModeBase();
};

struct ModeBase : GameModeBase {
    float x4;
    virtual ~ModeBase();
};

struct JumpDistanceMode : ModeBase {
    CarObject *car;
    LakituStart *lakitu;
    CourseEnvironment *env;
    Scene3D *scene;
    ChallengeGoalCamera *goalCam;
    ItemSlot *itemSlot;
    VObj *camera;
    HsdObj *lights;
    HUD *hud;
    TimerDisplay *timer;
    GoalLine *lines[3];
    JumpGauge *gauge;
    ScenePos *scenePos;
    unsigned char ready;
    unsigned char x45;
    int x48, x4C, x50;
    float x54, x58, x5C, x60, x64, x68;
    unsigned char x6C, x6D;
    KartMovement *movement;
    float x74;
    unsigned char x78;
    LandingGrid *grid;
    int x80, x84;
    unsigned char x88;
#ifdef JUMPDISTANCEMODE_EXTERNAL_VTABLE
    /* Keep the canonical __vt__9clCGameKP external in independently rescued TUs. */
    virtual int Update();
#endif
    virtual void Draw();
    virtual ~JumpDistanceMode();
};

#endif
