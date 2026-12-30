/* Triforce boot helpers: disk ID, render modes, reset with a save region. */
#include <dolphin.h>
#include <dolphin/dvd.h>
#include <string.h>

#include "triforce/amnet_priv.h"
#include "triforce/dikey.h"

/* The two 640x480 modes AmBoot_GetRenderMode offers: double-field and
 * single-field. BootDispatcher picks one by baseboard status bit 5. Their
 * TV modes 24 and 26 are VI_TVMODE(6, VI_INTERLACE) and
 * VI_TVMODE(6, VI_PROGRESSIVE), a video format this SDK's vitypes.h does
 * not name. */
static const GXRenderModeObj Mode0 = {
    24, 640, 480, 480, 40, 0, 640, 480, VI_XFBMODE_DF, GX_FALSE, GX_FALSE,
    {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
    {0, 0, 21, 22, 21, 0, 0},
};

static const GXRenderModeObj Mode1 = {
    26, 640, 480, 480, 40, 0, 640, 480, VI_XFBMODE_SF, GX_FALSE, GX_FALSE,
    {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}},
    {0, 0, 21, 22, 21, 0, 0},
};

static const GXRenderModeObj* Modes[2] = {&Mode0, &Mode1};

/* Reads the disc id into the DVD library's current id and waits. TRUE if
 * the read could not be queued. */
BOOL AmBoot_ReadDiskID(void) {
    DVDCommandBlock block;
    DVDDiskID* id = DVDGetCurrentDiskID();

    memset(&block, 0, sizeof(block));
    memset(id, 0, sizeof(DVDDiskID));
    if (!DVDReadAbsAsyncPrio(&block, id, sizeof(DVDDiskID), 0, NULL, 2)) {
        return TRUE;
    }
    while (DVDGetCommandBlockStatus(&block)) {
    }
    return FALSE;
}

/* Render mode 0 or 1, NULL for any other. */
const GXRenderModeObj* AmBoot_GetRenderMode(u32 i) {
    if (i >= 2) {
        return NULL;
    }
    return Modes[i];
}

/* Keeps size bytes at save across the reset. A block outside
 * 0x80700000-0x81200000 is first copied to the end of that range. */
static inline s32 SetSaveRegion(void* save, u32 size) {
    void* end;
    void* src;

    if (save == NULL) {
        return 2;
    }
    end = (u8*)save + size;
    if ((u32)save < 0x80700000 || (u32)save > 0x81200000 - size) {
        end = (void*)0x81200000;
        src = save;
        save = (u8*)end - size;
        memcpy(save, src, size);
    }
    OSSetSaveRegion(save, end);
    return 0;
}

/* Restarts the game: sends command 0x67, puts the DI key
 * back, blanks the screen and resets, keeping 256 bytes from save (the boot
 * code reads them back with AmBoot_GetSavedRegion). 2 without a save block. */
s32 AmBoot_Reboot(u32 mode, void* save) {
    DVDCommandBlock block;
    s32 ret;

    memset(&block, 0, sizeof(block));
    if (mode == 1) {
        DVDCmd67Sync(&block, 1);
    } else {
        DVDCmd67Sync(&block, 0);
    }
    DIKey_Restore();
    GXAbortFrame();
    VISetBlack(TRUE);
    VIFlush();
    VIWaitForRetrace();
    ret = SetSaveRegion(save, 0x100);
    if (ret != 0) {
        return ret;
    }
    OSResetSystem(0, 0, 0);
    return 1;
}

/* Copies the 256 bytes kept by AmBoot_Reboot into buf (zeros after a cold
 * start). */
s32 AmBoot_GetSavedRegion(void* buf) {
    void* start;
    void* end;

    if (buf == NULL) {
        return 2;
    }
    memset(buf, 0, 0x100);
    OSGetSavedRegion(&start, &end);
    if ((s32)end - (s32)start > 0) {
        memcpy(buf, start, 0x100);
    }
    return 0;
}
