#ifndef GAME_WARPDTORS_H
#define GAME_WARPDTORS_H

/* Two destructors of the warp unit, defined before its first function:
 * generated first, their .text follows the file's under -sym on. */

void *dtor_800A9CC8(void *self, short flag) {
    if (self != 0) {
        __destroy_arr((char *)self + 4, &dtor_80036E40, 0xc, 0x4);
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

void *dtor_800A9D2C(void *self, short flag) {
    if (self) {
        if (self) {
            dtor_800AA69C(self, 0);
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

#endif /* GAME_WARPDTORS_H */
