#ifndef GAME_TYPES_CARDTASKMANAGER_H
#define GAME_TYPES_CARDTASKMANAGER_H

struct CardTaskEntry;
#ifdef __cplusplus
namespace nsWakeup { struct clInterface; }
#endif

/* g_cardTaskFactories: the boot checks, run in this order. */
enum BootCheckKind {
    BOOTCHECK_HANDLE = 0, /* the steering wheel (only with steeringPower set) */
    BOOTCHECK_BUTTON = 1,
    BOOTCHECK_CARD = 2,   /* the card printer */
    BOOTCHECK_CAMERA = 3,
    BOOTCHECK_COUNT = 4
};

/* CardTaskManager::Tick's answer. */
enum BootCheckRun {
    BOOTRUN_DONE = 0,     /* every check finished and the result stayed up long enough */
    BOOTRUN_RUNNING = 2,
    BOOTRUN_TEST_MODE = 3 /* a check aborted: go to the test mode */
};

/* The power-on checks screen (BootDispatcher): runs the checks one after
 * another and lists them with their results. */
typedef struct CardTaskManager CardTaskManager;
struct CardTaskManager {
    /* 0x000 */ struct CardTaskEntry *entries;
    /* 0x004 */ int count;
    /* 0x008 */ int current;  /* the running check; count once all are done */
    /* 0x00C */ int frame;    /* drives the spinner */
    /* 0x010 */ int linger;   /* frames the results stay up (60) */
#ifdef __cplusplus
    CardTaskManager(unsigned char handle, unsigned char card, unsigned char camera);
    ~CardTaskManager();
    int Tick();
    void RenderOverlay();
    void Initialize();
    void AddTask(nsWakeup::clInterface *task, int kind);
#endif
};

#endif /* GAME_TYPES_CARDTASKMANAGER_H */
