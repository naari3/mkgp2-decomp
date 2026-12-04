/*
 * Deleting destructors of clPlayCamera's PCShake (0x8006178C) and PCSpin
 * (0x800617C8) members (ShadowBillboard.c declares both): free the object when
 * the delete flag is positive, return it. Byte-identical bodies, adjacent.
 *
 * `#pragma exceptions on` makes CW 1.3.2 emit the matching extab body (large
 * frame, saved r31), so no manual extab/extabindex is needed.
 */

extern void MemoryManager_TimedFree(void *);

#pragma exceptions on
void *__dt__7PCShakeFv(void *this, short flag) {
    if (this != 0) {
        if (flag > 0) {
            MemoryManager_TimedFree(this);
        }
    }
    return this;
}

void *__dt__6PCSpinFv(void *this, short flag) {
    if (this != 0) {
        if (flag > 0) {
            MemoryManager_TimedFree(this);
        }
    }
    return this;
}
