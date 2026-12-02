#ifndef GAME_TYPES_CARDTASKENTRY_H
#define GAME_TYPES_CARDTASKENTRY_H

namespace nsWakeup { struct clInterface; }

/* One queued card task of CardTaskManager. */
typedef struct CardTaskEntry CardTaskEntry;
struct CardTaskEntry {
    /* 0x000 */ nsWakeup::clInterface *task;
    /* 0x004 */ int kind; /* index into g_cardTaskFactories */
};

#endif /* GAME_TYPES_CARDTASKENTRY_H */
