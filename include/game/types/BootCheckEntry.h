#ifndef GAME_TYPES_BOOTCHECKENTRY_H
#define GAME_TYPES_BOOTCHECKENTRY_H

namespace nsWakeup { struct clInterface; }

/* One queued device check of BootCheckManager. */
typedef struct BootCheckEntry BootCheckEntry;
struct BootCheckEntry {
    /* 0x000 */ nsWakeup::clInterface *task;
    /* 0x004 */ int kind; /* index into g_bootCheckFactories */
};

#endif /* GAME_TYPES_BOOTCHECKENTRY_H */
