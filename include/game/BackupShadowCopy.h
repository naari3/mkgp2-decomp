#ifndef GAME_BACKUP_SHADOW_COPY_H
#define GAME_BACKUP_SHADOW_COPY_H

#include "game/os_time.h"

/*
 * Word view of the backup record (BackupData in game/types/BackupData.h):
 * working copy g_backupData and the published copy
 * g_backupShadowCopy (size 0x6A20). The header block is byte-packed (fields at
 * +0x2B/+0x53/+0x57/+0x5B are unaligned); the alignment holes at +0x01,
 * +0x14, +0x32 and +0x61 are never transferred by the publish routines.
 */

typedef struct BackupBytes4 {
    unsigned char b[4];
} BackupBytes4;

#pragma options align=packed
typedef struct BackupWords {
    unsigned char b00;
    unsigned char pad01[3];
    unsigned int w04;
    unsigned int w08;
    unsigned int w0c;
    unsigned int w10;
    unsigned char pad14[4];
    OSTime time; /* 0x18: OSGetTime() at last publish */
    unsigned int w20;
    unsigned int w24;
    unsigned short h28;
    unsigned char b2a;
    unsigned int w2b;
    unsigned short h2f;
    unsigned char b31;
    unsigned char pad32[2];
    unsigned int steerCalib; /* 0x34 */
    unsigned int posCalib;   /* 0x38 */
    unsigned int brakeCalib; /* 0x3C */
    unsigned int accelCalib; /* 0x40 */
    unsigned int w44;
    unsigned int w48;
    unsigned int w4c;
    unsigned short h50;
    unsigned char b52;
    unsigned int w53;
    BackupBytes4 s57;
    BackupBytes4 s5b;
    unsigned short h5f;
    unsigned char pad61[3];
    struct { unsigned int w[0x210 / 4]; } blk064;
    struct { unsigned int w[0x26C / 4]; } stats;  /* 0x274 */
    struct { unsigned int w[0x2D00 / 4]; } blk4E0;
    struct { unsigned int w[0x3840 / 4]; } blk31E0;
} BackupWords; /* size 0x6A20 */
#pragma options align=reset

extern unsigned char g_backupAvailable; /* backup available */
extern int g_backupBusy;           /* backup busy */
extern BackupWords g_backupData;    /* working copy */
extern BackupWords g_backupShadowCopy;    /* published copy */
extern void BackupWriteSlot1(int, BackupWords *);

/* Field-by-field publish of the working copy (alignment holes skipped). */
static inline void Backup_CopyToPublished(void) {
    g_backupShadowCopy.b00 = g_backupData.b00;
    g_backupShadowCopy.w04 = g_backupData.w04;
    g_backupShadowCopy.w08 = g_backupData.w08;
    g_backupShadowCopy.w0c = g_backupData.w0c;
    g_backupShadowCopy.w10 = g_backupData.w10;
    g_backupShadowCopy.time = g_backupData.time;
    g_backupShadowCopy.w20 = g_backupData.w20;
    g_backupShadowCopy.w24 = g_backupData.w24;
    g_backupShadowCopy.h28 = g_backupData.h28;
    g_backupShadowCopy.b2a = g_backupData.b2a;
    g_backupShadowCopy.w2b = g_backupData.w2b;
    g_backupShadowCopy.h2f = g_backupData.h2f;
    g_backupShadowCopy.b31 = g_backupData.b31;
    g_backupShadowCopy.steerCalib = g_backupData.steerCalib;
    g_backupShadowCopy.posCalib = g_backupData.posCalib;
    g_backupShadowCopy.brakeCalib = g_backupData.brakeCalib;
    g_backupShadowCopy.accelCalib = g_backupData.accelCalib;
    g_backupShadowCopy.w44 = g_backupData.w44;
    g_backupShadowCopy.w48 = g_backupData.w48;
    g_backupShadowCopy.w4c = g_backupData.w4c;
    g_backupShadowCopy.h50 = g_backupData.h50;
    g_backupShadowCopy.b52 = g_backupData.b52;
    g_backupShadowCopy.w53 = g_backupData.w53;
    g_backupShadowCopy.s57 = g_backupData.s57;
    g_backupShadowCopy.s5b = g_backupData.s5b;
    g_backupShadowCopy.h5f = g_backupData.h5f;
    g_backupShadowCopy.blk064 = g_backupData.blk064;
    g_backupShadowCopy.stats = g_backupData.stats;
    g_backupShadowCopy.blk4E0 = g_backupData.blk4E0;
    g_backupShadowCopy.blk31E0 = g_backupData.blk31E0;
}

#endif
