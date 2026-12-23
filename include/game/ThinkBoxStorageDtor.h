#ifndef GAME_THINKBOXSTORAGEDTOR_H
#define GAME_THINKBOXSTORAGEDTOR_H
#include "game/types/AISystem.h"
extern "C"AISystemBox *AISystemBox_Dtor(AISystemBox *self, short deleting) {
if (self) {
MemoryManager_TimedFree(self->p);
if (deleting > 0) MemoryManager_TimedFree(self);
}
return self;
}
#endif
