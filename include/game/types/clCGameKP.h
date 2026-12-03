#ifndef GAME_TYPES_CLCGAMEKP_H
#define GAME_TYPES_CLCGAMEKP_H

#include "game/types/clCGame.h"

struct BossKoopa; struct ChallengeGoalCamera; struct CoinHsdObj; struct CoinJObj; struct CoinShellSet; struct CoinVObj; struct CourseEnvironment; struct CastleDebris; struct DefeatDemo; struct DemoVfx; struct HUD; struct InputCmd; struct KPCourseData; struct KPRival; struct KartAudioChannel; struct KartDriver; struct LakituStart; struct TornadoEffect; struct clCGameCoinBase; struct clCGameKPCoin; struct clCamera; struct clJobRunner;

/* The Koopa coin challenge (src/game/clCGameKP.cpp). The destructor is declared first, so it is the key function. */
struct clCGameKP : clCGame {
    virtual ~clCGameKP();
    virtual int Update();
    virtual void Draw();
    InputCmd *cmd;              /* 0x08 */
    KartDriver *driver;         /* 0x0C */
    TornadoEffect *tornado;     /* 0x10 */
    KartAudioChannel *audio;    /* 0x14 */
    float kartMtx[3][4];        /* 0x18 */
    KPRival *rival;             /* 0x48: the kart preview model */
    CoinShellSet *shellSet;     /* 0x4C */
    LakituStart *lakitu;        /* 0x50 */
    CourseEnvironment *env;          /* 0x54 */
    clCamera *scene;            /* 0x58 */
    ChallengeGoalCamera *goalCam; /* 0x5C */
    CoinVObj *m60;              /* 0x60 */
    CoinHsdObj *lights;         /* 0x64 */
    HUD *hud;                   /* 0x68 */
    BossKoopa *koopa;           /* 0x6C */
    CastleDebris *debris;        /* 0x70 */
    DemoVfx *demoVfx;           /* 0x74 */
    DefeatDemo *defeatDemo;     /* 0x78 */
    unsigned char active;       /* 0x7C */
    unsigned char m7D;          /* 0x7D */
    unsigned char demoMode;     /* 0x7E */
    unsigned char defeated;     /* 0x7F */
    int demoFrame;              /* 0x80 */
    KPCourseData *course;       /* 0x84 */
    int lane;                   /* 0x88 */
    int laneTarget;             /* 0x8C */
    float laneT;                /* 0x90 */
    float jumpT;                /* 0x94 */
    float hitT;                 /* 0x98 */
    int shellWait;              /* 0x9C */
    float yaw;                  /* 0xA0 */
    void *lavaJointA;           /* 0xA4 */
    void *lavaJointB;           /* 0xA8 */
    void *lavaJointC;           /* 0xAC */
    CoinJObj *skydome;          /* 0xB0 */
    CoinJObj *skycloud;         /* 0xB4 */
    float skydomeAngle;         /* 0xB8 */
    float skycloudAngle;        /* 0xBC */
    clCGameKPCoin *particles;   /* 0xC0 */
    clCGameKP();
    static clCGameKP *CheckType(clJobRunner *);
    static clCGameCoinBase *CheckCoinType(clJobRunner *);
};
#endif /* GAME_TYPES_CLCGAMEKP_H */
