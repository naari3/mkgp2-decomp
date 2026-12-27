#ifndef BOOT_DISPATCHER_PRIVATE_H
#define BOOT_DISPATCHER_PRIVATE_H

#include "game/types/Word2.h"

/* The first 0x60 bytes of the media board information (AmInfo in
 * src/triforce/amsys.c), copied each frame from AmSys_GetInfo(). */
struct Word5 {
    Word2 a;
    Word2 b;
    unsigned int c;

    /* Its own assignment makes BootState's implicit one memberwise. */
    Word5 &operator=(const Word5 &o)
    {
        Word5 *d = this;
        d->a = o.a;
        d->b = o.b;
        d->c = o.c;
        return *this;
    }
};

struct BootState {
    unsigned short region;     /* 0x00 */
    unsigned short jvsVer;
    unsigned short jvsCmdVer;
    unsigned short mbVer;
    Word2 gameId;              /* 0x08 */
    unsigned char commVer;     /* 0x10 */
    unsigned char pad11;       /* AmInfo (amsys.c) padding; copied, never read */
    unsigned short boardId;    /* 0x12 */
    union { unsigned short word; unsigned char part[2]; } netVer; /* 0x14, major and minor (amsys.c) */
    unsigned short pad16;      /* AmInfo pad16 */
    Word5 serial;              /* 0x18, "MAIN  BD ID" */
    Word5 mbSerial;            /* 0x2C, "MEDIA BD ID" */
    Word2 date;                /* 0x40 */
    Word5 netSerial;           /* 0x48 */
    unsigned int pad5C;        /* first word of AmInfo pad5C */

    /* Written out: with the implicit one the compiler emits
     * ServiceButton_Handler and Frame_UpdatePerFrameState after the
     * functions that follow them. */
    BootState &operator=(const BootState &o)
    {
        region = o.region;
        jvsVer = o.jvsVer;
        jvsCmdVer = o.jvsCmdVer;
        mbVer = o.mbVer;
        gameId = o.gameId;
        commVer = o.commVer;
        pad11 = o.pad11;
        boardId = o.boardId;
        netVer.word = o.netVer.word;
        pad16 = o.pad16;
        serial = o.serial;
        mbSerial = o.mbSerial;
        date = o.date;
        netSerial = o.netSerial;
        pad5C = o.pad5C;
        return *this;
    }
};

#include "game/types/BootTimer.h"

#include "game/types/BackupData.h"
struct BootError {
    unsigned char code[3]; unsigned char pad03;
    unsigned int pad04, enabled;
    unsigned char pad0C[12];
};
#include "game/types/clCallback.h"
#include "game/types/BootHooks.h"
#include "game/types/BootColor.h"
struct BootVI { unsigned char pad00[0x48]; BootColor color; };
#endif
