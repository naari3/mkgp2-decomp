#ifndef GAME_TYPES_DEMORACE_H
#define GAME_TYPES_DEMORACE_H

/*
 * DemoRace (0x5C bytes): the one-kart race the attract play demo runs, owned
 * by clCSScenePlayDemo (game/types/clCSScenePlayDemo.h). The constructor
 * and destructor are linked under their old names DemoRace_Init and
 * DemoRace_Destroy (tools/extab_user_renames.json); DemoRace_Tick / Draw are
 * its frame (game/clCSScenePlayDemo.cpp). It replays recorded inputs from
 * playlog*.bin, or records them when started in record mode.
 */
struct HSD_LObj;
struct clShadow;
struct clCamera;
struct CourseEnvironment;
struct PathManager;
struct LakituStart;
struct JyugemuFlag;
struct JyugemuReverseFlag;
struct FinalLapBanner;
struct clObjCollChecker;
struct AISystem;

/* One frame of recorded input; the destructor prints them as a table. */
struct DemoInput {
    float steer, pedal, brake;
    int buttons;
};

struct DemoRace {
    int pad0;
    unsigned int seed;        /* 0x04 HSD_RandSeedPtr to put back */
    unsigned char random;     /* 0x08 RandSeedDebug enable to put back */
    unsigned char recording;  /* 0x09 1: record the inputs, else replay */
    char padA[2];
    DemoInput *inputs;        /* 0x0C 2700 frames */
    int inputIndex;           /* 0x10 */
    CourseEnvironment *environment; /* 0x14 */
    HSD_LObj *lights;         /* 0x18 */
    clShadow *shadow;         /* 0x1C */
    int slot;                 /* 0x20 the kart's start slot */
    PathManager *paths;              /* 0x24 */
    LakituStart *lakitu;             /* 0x28 */
    JyugemuFlag *flag;               /* 0x2C */
    JyugemuReverseFlag *reverseFlag; /* 0x30 */
    FinalLapBanner *banner;          /* 0x34 */
    clObjCollChecker *collision;       /* 0x38 */
    AISystem *ai;                    /* 0x3C */
    unsigned char done;       /* 0x40 */
    unsigned char ready;      /* 0x41 */
    char pad42[2];
    float time;               /* 0x44 frames left after the goal */
    float fade;               /* 0x48 */
    clCamera *scene;     /* 0x4C the course clCamera */
    int pad50;
    int heldItemFrames;       /* 0x54 */
    int pad58;
#ifdef __cplusplus
    DemoRace(void *desc, int record); /* desc is the demo entry index */
    ~DemoRace();
#endif
};

#ifdef __cplusplus
extern "C" {
#endif
unsigned char DemoRace_Tick(DemoRace *self);
void DemoRace_Draw(DemoRace *self);
#ifdef __cplusplus
}
#endif

#endif /* GAME_TYPES_DEMORACE_H */
