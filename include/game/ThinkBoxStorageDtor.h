#ifndef GAME_THINKBOXSTORAGEDTOR_H
#define GAME_THINKBOXSTORAGEDTOR_H
extern "C"ThinkBoxStorage *AISystemBox_Dtor(ThinkBoxStorage *self, short deleting) {
if (self) {
MemoryManager_TimedFree(self->storage);
if (deleting > 0) MemoryManager_TimedFree(self);
}
return self;
}
#endif
