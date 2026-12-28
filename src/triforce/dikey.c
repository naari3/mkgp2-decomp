/* Triforce DI command key exchange. */
#include <dolphin.h>
#include "triforce/dikey.h"
#include "triforce/random.h"
#include <dolphin/hw_regs.h>

#include "triforce/dvdlow_private.h"


static u32 KeyReady = TRUE;
static BOOL KeyDone0;
static BOOL KeyDone1;
static BOOL KeyDone2;
static u32 NewKey0;
static u32 NewKey1;
static u32 NewKey2;
static u32 KeyPhase;

static DIKey SavedKey;

/* Names follow the behaviour: DVD command 0x68 stores a new three-word key
 * (DIKey_Begin) and DIKey_SendStep feeds it to the media board over several
 * DI transfers mixed with random decoy words; DI_WriteEncodedCommand xors
 * every command with the current key (0xA8 read, 0xAA write, 0x12 inquiry). */
void DIKey_Begin(u32 cmd, u32 offset, u32 length) {
    NewKey0 = cmd;
    KeyDone0 = FALSE;
    KeyDone1 = FALSE;
    KeyDone2 = FALSE;
    NewKey1 = offset;
    NewKey2 = length;
    KeyPhase = 1;
    KeyReady = FALSE;
}

/* A check word of two random bytes whose low bits are equal: tells the board
 * the value next to it is a key word. DiffParity's differ: a decoy. */
static inline u16 SameParity(int shift) {
    u8 a;
    u8 b;
    a = AmRand_Range(0, 0x7F);
    a <<= shift;
    b = AmRand_Range(0, 0x7F);
    b <<= shift;
    if (AmRand_Chance(1, 2)) {
        a++;
        b++;
    }
    return (a << 8) + b;
}

static inline u16 DiffParity(int shift) {
    u8 a;
    u8 b;
    a = AmRand_Range(0, 0x7F);
    a <<= shift;
    b = AmRand_Range(0, 0x7F);
    b <<= shift;
    if (AmRand_Chance(1, 2)) {
        a++;
    } else {
        b++;
    }
    return (a << 8) + b;
}

/* The next word to send for one key word: the key itself (one time in five,
 * until it has gone) or a random decoy. TRUE when it is the key. */
static BOOL DIKey_NextWord(BOOL done, u32 key, u16* check, u32* value) {
    BOOL ret;

    if (done) {
        *value = AmRand_Range(0, 0x7FFFFFFF);
        ret = FALSE;
        if (AmRand_Chance(50, 100)) {
            *check = SameParity(1);
        } else {
            *check = DiffParity(1);
        }
    } else if (AmRand_Chance(20, 100)) {
        *check = SameParity(1);
        ret = TRUE;
        *value = key;
    } else {
        *check = DiffParity(1);
        *value = AmRand_Range(0, 0x7FFFFFFF);
        ret = FALSE;
    }
    return ret;
}

/* One DI transfer of the key exchange, two or one key words at a time in
 * turn. When all three have gone, the new key is used for the following
 * commands. FALSE when there is nothing to send. */
BOOL DIKey_SendStep(void) {
    u16 check0;
    u16 check1;
    u16 check2;
    u32 value0;
    u32 value1;
    u32 value2;
    BOOL ret;

    if (KeyReady) {
        return FALSE;
    }
    if (KeyPhase) {
        KeyPhase ^= 1;
        ret = DIKey_NextWord(KeyDone0, NewKey0, &check0, &value0);
        KeyDone0 = KeyDone0 || ret;
        __DIRegs[2] = (check0 << 16) | (value0 >> 16);
        ret = DIKey_NextWord(KeyDone1, NewKey1, &check1, &value1);
        KeyDone1 = KeyDone1 || ret;
        __DIRegs[3] = (value0 << 16) | check1;
        __DIRegs[4] = value1;
    } else {
        KeyPhase ^= 1;
        ret = DIKey_NextWord(KeyDone2, NewKey2, &check2, &value2);
        KeyDone2 = KeyDone2 || ret;
        __DIRegs[2] = (check2 << 16) | (value2 >> 16);
        __DIRegs[3] = value2 << 16;
        if (KeyDone0 && KeyDone1 && KeyDone2) {
            __DIRegs[4] = 0xFFFF;
            __DIKey->cmd = NewKey0;
            __DIKey->offset = NewKey1;
            __DIKey->length = NewKey2;
            KeyReady = TRUE;
            return TRUE;
        }
        __DIRegs[4] = 0;
    }
    return TRUE;
}

/* Outside the IPL: copies the key at 0x80000000 and uses the copy from
 * now on. DIKey_Restore writes it back there before a reset. */
void DIKey_Save(void) {
    if (__OSInIPL) {
        __DIKey = (DIKey*)0x80000000;
        return;
    }
    SavedKey.cmd = ((DIKey*)0x80000000)->cmd;
    SavedKey.offset = ((DIKey*)0x80000000)->offset;
    SavedKey.length = ((DIKey*)0x80000000)->length;
    __DIKey = &SavedKey;
}

void DIKey_Restore(void) {
    if (!__OSInIPL) {
        ((DIKey*)0x80000000)->cmd = SavedKey.cmd;
        ((DIKey*)0x80000000)->offset = SavedKey.offset;
        ((DIKey*)0x80000000)->length = SavedKey.length;
    }
    __DIKey = (DIKey*)0x80000000;
}
