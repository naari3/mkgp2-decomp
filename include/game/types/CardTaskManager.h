#ifndef GAME_TYPES_CARDTASKMANAGER_H
#define GAME_TYPES_CARDTASKMANAGER_H

struct CardTaskEntry;

/* Merged from 3 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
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

typedef struct CardTaskManager CardTaskManager;
struct CardTaskManager {
    /* 0x000 */ struct CardTaskEntry *entries;
    /* 0x004 */ int count;
    /* 0x008 */ int current;
    /* 0x00C */ int frame;
    /* 0x010 */ int linger;
#ifdef __cplusplus
    CardTaskManager(unsigned char handle, unsigned char card, unsigned char camera);
    ~CardTaskManager();
    int Tick();
    void RenderOverlay();
#endif
};

#endif /* GAME_TYPES_CARDTASKMANAGER_H */
