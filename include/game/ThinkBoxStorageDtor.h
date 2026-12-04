#ifndef GAME_THINKBOXSTORAGEDTOR_H
#define GAME_THINKBOXSTORAGEDTOR_H
extern "C"ThinkBoxStorage_p17 *AISystemBox_Dtor(ThinkBoxStorage_p17 *self_p17, short deleting_p17) {
if (self_p17) {
MemoryManager_TimedFree_p17(self_p17->storage_p17);
if (deleting_p17 > 0) MemoryManager_TimedFree_p17(self_p17);
}
return self_p17;
}
#endif
