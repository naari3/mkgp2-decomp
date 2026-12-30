/* Triforce extra DVD commands (0x65-0x67), issued through dvd.c's queue. */
#include <dolphin.h>
#include <dolphin/dvd.h>
#include "triforce/dvdlow_private.h"

typedef BOOL (*IssueCommand)(s32 prio, DVDCommandBlock* block);

/* the DVD library's private function (src/dolphin/dvd/__dvd.h, outside this unit's include path) */
extern void* __DVDGetIssueCommandAddr(void);
extern OSThreadQueue __DVDThreadQueue;

/* Queues DVD command 0x66: write length bytes from addr to the media board
 * at offset (amnet's DevWrite). */
BOOL DVDCmd66AsyncPrio(DVDCommandBlock* block, void* addr, s32 length, s32 offset, DVDCBCallback callback,
                 s32 prio) {
    block->command = DVDCMD_MB_WRITE;
    block->addr = addr;
    block->length = length;
    block->offset = offset;
    block->transferredSize = 0;
    block->callback = callback;
    return ((IssueCommand)__DVDGetIssueCommandAddr())(prio, block);
}

/* Queues command 0x65, which asks the media board for its id. */
static inline BOOL Cmd65Async(DVDCommandBlock* block, DVDCBCallback callback) {
    block->command = DVDCMD_MB_ID;
    block->callback = callback;
    return ((IssueCommand)__DVDGetIssueCommandAddr())(2, block);
}

static void cbForCmd65Sync(s32 result, DVDCommandBlock* block);

/* Command 0x65 and wait: the media board's id word (Net_DetectMediaBoard),
 * or -1 if it could not be queued. */
s32 DVDCmd65Sync(DVDCommandBlock* block) {
    BOOL result;
    s32 state;
    BOOL enabled;
    s32 retVal;

    result = Cmd65Async(block, cbForCmd65Sync);

    if (result == FALSE) {
        return -1;
    }

    enabled = OSDisableInterrupts();

    while (TRUE) {
        state = ((volatile DVDCommandBlock*)block)->state;

        if (state == DVD_STATE_END || state == DVD_STATE_FATAL_ERROR || state == DVD_STATE_CANCELED) {
            retVal = (s32)block->transferredSize;
            break;
        }

        OSSleepThread(&__DVDThreadQueue);
    }

    OSRestoreInterrupts(enabled);
    return retVal;
}

/* Keeps the result and wakes the waiting thread. */
static void cbForCmd65Sync(s32 result, DVDCommandBlock* block) {
    block->transferredSize = (u32)result;
    OSWakeupThread(&__DVDThreadQueue);
}

/* Queues command 0x67 with arg in the length field. */
static inline BOOL Cmd67Async(DVDCommandBlock* block, u32 arg, DVDCBCallback callback) {
    u32 len = arg;
    block->command = 0x67;
    block->length = len;
    block->callback = callback;
    return ((IssueCommand)__DVDGetIssueCommandAddr())(2, block);
}

static void cbForCmd67Sync(s32 result, DVDCommandBlock* block);

/* Command 0x67 with one argument and wait. Sent with g_amNet.prio before a
 * media board write below 0x80000000 (DevWrite), and with 1 or 0 before a
 * reboot and on a reset request; what the argument selects is not known. */
s32 DVDCmd67Sync(DVDCommandBlock* block, u32 arg) {
    BOOL result;
    s32 state;
    BOOL enabled;
    s32 retVal;

    result = Cmd67Async(block, arg, cbForCmd67Sync);

    if (result == FALSE) {
        return -1;
    }

    enabled = OSDisableInterrupts();

    while (TRUE) {
        state = ((volatile DVDCommandBlock*)block)->state;

        if (state == DVD_STATE_END || state == DVD_STATE_FATAL_ERROR || state == DVD_STATE_CANCELED) {
            retVal = (s32)block->transferredSize;
            break;
        }

        OSSleepThread(&__DVDThreadQueue);
    }

    OSRestoreInterrupts(enabled);
    return retVal;
}

/* As cbForCmd65Sync. */
static void cbForCmd67Sync(s32 result, DVDCommandBlock* block) {
    block->transferredSize = (u32)result;
    OSWakeupThread(&__DVDThreadQueue);
}
