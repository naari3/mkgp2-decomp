#ifndef GAME_TYPES_BOOTCHECKFACTORY_H
#define GAME_TYPES_BOOTCHECKFACTORY_H

namespace nsWakeup { struct clInterface; }

/* g_bootCheckFactories entry: the task constructor and the name
 * BootCheckManager::RenderOverlay prints. */
typedef struct BootCheckFactory BootCheckFactory;
struct BootCheckFactory {
    /* 0x000 */ nsWakeup::clInterface *(*create)(void);
    /* 0x004 */ const char *text;
};

#endif /* GAME_TYPES_BOOTCHECKFACTORY_H */
