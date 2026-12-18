#ifndef GAME_BACKUP_SHADOW_COPY_H
#define GAME_BACKUP_SHADOW_COPY_H

#include "game/os_time.h"
#include "game/types/BackupData.h"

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
extern BackupData g_backupData;       /* working copy */
extern BackupData g_backupShadowCopy; /* published copy */
extern int BackupWriteSlot1(unsigned int chan, void *data);

/* The publish routines move the record word by word through this view. */
#define BACKUP_WORDS(obj) (*(BackupWords *)&(obj))

/* Field-by-field publish of the working copy (alignment holes skipped). */
static inline void Backup_CopyToPublished(void) {
    BACKUP_WORDS(g_backupShadowCopy).b00 = BACKUP_WORDS(g_backupData).b00;
    BACKUP_WORDS(g_backupShadowCopy).w04 = BACKUP_WORDS(g_backupData).w04;
    BACKUP_WORDS(g_backupShadowCopy).w08 = BACKUP_WORDS(g_backupData).w08;
    BACKUP_WORDS(g_backupShadowCopy).w0c = BACKUP_WORDS(g_backupData).w0c;
    BACKUP_WORDS(g_backupShadowCopy).w10 = BACKUP_WORDS(g_backupData).w10;
    BACKUP_WORDS(g_backupShadowCopy).time = BACKUP_WORDS(g_backupData).time;
    BACKUP_WORDS(g_backupShadowCopy).w20 = BACKUP_WORDS(g_backupData).w20;
    BACKUP_WORDS(g_backupShadowCopy).w24 = BACKUP_WORDS(g_backupData).w24;
    BACKUP_WORDS(g_backupShadowCopy).h28 = BACKUP_WORDS(g_backupData).h28;
    BACKUP_WORDS(g_backupShadowCopy).b2a = BACKUP_WORDS(g_backupData).b2a;
    BACKUP_WORDS(g_backupShadowCopy).w2b = BACKUP_WORDS(g_backupData).w2b;
    BACKUP_WORDS(g_backupShadowCopy).h2f = BACKUP_WORDS(g_backupData).h2f;
    BACKUP_WORDS(g_backupShadowCopy).b31 = BACKUP_WORDS(g_backupData).b31;
    BACKUP_WORDS(g_backupShadowCopy).steerCalib = BACKUP_WORDS(g_backupData).steerCalib;
    BACKUP_WORDS(g_backupShadowCopy).posCalib = BACKUP_WORDS(g_backupData).posCalib;
    BACKUP_WORDS(g_backupShadowCopy).brakeCalib = BACKUP_WORDS(g_backupData).brakeCalib;
    BACKUP_WORDS(g_backupShadowCopy).accelCalib = BACKUP_WORDS(g_backupData).accelCalib;
    BACKUP_WORDS(g_backupShadowCopy).w44 = BACKUP_WORDS(g_backupData).w44;
    BACKUP_WORDS(g_backupShadowCopy).w48 = BACKUP_WORDS(g_backupData).w48;
    BACKUP_WORDS(g_backupShadowCopy).w4c = BACKUP_WORDS(g_backupData).w4c;
    BACKUP_WORDS(g_backupShadowCopy).h50 = BACKUP_WORDS(g_backupData).h50;
    BACKUP_WORDS(g_backupShadowCopy).b52 = BACKUP_WORDS(g_backupData).b52;
    BACKUP_WORDS(g_backupShadowCopy).w53 = BACKUP_WORDS(g_backupData).w53;
    BACKUP_WORDS(g_backupShadowCopy).s57 = BACKUP_WORDS(g_backupData).s57;
    BACKUP_WORDS(g_backupShadowCopy).s5b = BACKUP_WORDS(g_backupData).s5b;
    BACKUP_WORDS(g_backupShadowCopy).h5f = BACKUP_WORDS(g_backupData).h5f;
    BACKUP_WORDS(g_backupShadowCopy).blk064 = BACKUP_WORDS(g_backupData).blk064;
    BACKUP_WORDS(g_backupShadowCopy).stats = BACKUP_WORDS(g_backupData).stats;
    BACKUP_WORDS(g_backupShadowCopy).blk4E0 = BACKUP_WORDS(g_backupData).blk4E0;
    BACKUP_WORDS(g_backupShadowCopy).blk31E0 = BACKUP_WORDS(g_backupData).blk31E0;
}

#endif
