#ifndef GAME_TYPES_CARDTASKFACTORY_H
#define GAME_TYPES_CARDTASKFACTORY_H

namespace nsWakeup { struct clInterface; }

/* g_cardTaskFactories entry: the task constructor and the name
 * CardTaskManager_RenderOverlay prints. */
typedef struct CardTaskFactory CardTaskFactory;
struct CardTaskFactory {
    /* 0x000 */ nsWakeup::clInterface *(*create)(void);
    /* 0x004 */ const char *text;
};

#endif /* GAME_TYPES_CARDTASKFACTORY_H */
