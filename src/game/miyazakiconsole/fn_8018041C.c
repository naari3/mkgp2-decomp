extern void MemoryManager_TimedFree(void *p);

void *__dt__8MenuItemFv(void *self, short flag) {
    if (self) {
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
