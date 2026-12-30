#ifndef GAME_TYPES_CLCGAMEKP_H
#define GAME_TYPES_CLCGAMEKP_H

#include "game/types/clCGame.h"

struct BossKoopa; struct ChallengeGoalCamera; struct HSD_LObj; struct HSD_JObj; struct BlackShell; struct CoinVObj; struct clMap; struct CastleDebris; struct DefeatDemo; struct DemoVfx; struct HudManager; struct InputCmd; struct KPCourseData; struct KPPlayerKart; struct KartAudioChannel; struct KartDriver; struct LakituStart; struct KartVisual; struct clCGameKPCoin; struct clCamera;

/* The Koopa coin challenge (src/game/clCGameKP.cpp). The destructor is declared first, so it is the key function. */
struct clCGameKP : clCGame {
    virtual ~clCGameKP();
    virtual int Update();
    void TickFogSound();
    void TickHop(Vec &pos);
    void TickLaneChange(Vec &pos);
    void HitByFlame();
    void TickBurn();
    void CountTimeDown();
    void CheckFlame(const Vec &pos);
    void Hop();
    void ShowResult();
    void LandKart(float tireStrength);
    void StartLaneChange(int target);
    virtual void Draw();
    void DrawRace();
    void InitFields();
    InputCmd *cmd;              /* 0x08 */
    KartDriver *driver;         /* 0x0C */
    KartVisual *visual;     /* 0x10 */
    KartAudioChannel *audio;    /* 0x14 */
    float kartMtx[3][4];        /* 0x18 */
    KPPlayerKart *playerKart;   /* 0x48: the player's kart and driver models, which throw the shells */
    BlackShell *blackShell;     /* 0x4C */
    LakituStart *lakitu;        /* 0x50 */
    clMap *env;          /* 0x54 */
    clCamera *scene;            /* 0x58 */
    ChallengeGoalCamera *goalCam; /* 0x5C */
    CoinVObj *coinVObj;         /* 0x60 */
    HSD_LObj *lights;         /* 0x64 */
    HudManager *hud;                   /* 0x68 */
    BossKoopa *koopa;           /* 0x6C */
    CastleDebris *debris;        /* 0x70 */
    DemoVfx *demoVfx;           /* 0x74 */
    DefeatDemo *defeatDemo;     /* 0x78 */
    unsigned char active;       /* 0x7C */
    unsigned char startSePlaying; /* 0x7D: SE 0x33 runs until the race starts */
    unsigned char demoMode;     /* 0x7E */
    bool defeated;              /* 0x7F */
    int demoFrame;              /* 0x80 */
    KPCourseData *course;       /* 0x84 */
    int lane;                   /* 0x88 */
    int laneTarget;             /* 0x8C */
    float laneT;                /* 0x90 */
    float jumpT;                /* 0x94 */
    float hitT;                 /* 0x98 */
    int shellWait;              /* 0x9C */
    float yaw;                  /* 0xA0 */
    HSD_JObj *lavaJointA;           /* 0xA4 */
    HSD_JObj *lavaJointB;           /* 0xA8 */
    HSD_JObj *lavaJointC;           /* 0xAC */
    HSD_JObj *skydome;          /* 0xB0 */
    HSD_JObj *skycloud;         /* 0xB4 */
    float skydomeAngle;         /* 0xB8 */
    float skycloudAngle;        /* 0xBC */
    clCGameKPCoin *particles;   /* 0xC0 */
    clCGameKP();

    void DrawDefeat();
    void MoveKart(float (*step)[4], const struct Vec &at);
};
#endif /* GAME_TYPES_CLCGAMEKP_H */
