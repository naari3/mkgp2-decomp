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
 * Each word carries the BackupData fields named beside it.
 */

typedef struct BackupBytes4 {
    unsigned char b[4];
} BackupBytes4;

#pragma options align=packed
typedef struct BackupWords {
    unsigned char version;
    unsigned char pad01[3];
    unsigned int listenSocket;
    unsigned int w08;           /* BackupData::w08 */
    unsigned int coinsSeen;
    unsigned int creditsSeen;
    unsigned char pad14[4];
    OSTime time; /* 0x18: OSGetTime() at last publish */
    unsigned int w20;           /* 0x20: region, cabinet, steeringPower, cardRwAvailable */
    unsigned int w24;           /* 0x24: cardRw, camera, speedKmh, coin */
    unsigned short h28;         /* 0x28: b28, vsBonus */
    unsigned char b2a;          /* 0x2A: debugDisplay */
    unsigned int w2b;           /* 0x2B: b2B, volume, effectsVolume, soundMode */
    unsigned short h2f;         /* 0x2F: seGain, soundOption */
    unsigned char b31;          /* 0x31: streamVolume */
    unsigned char pad32[2];
    unsigned int steerCalib; /* 0x34 */
    unsigned int posCalib;   /* 0x38 */
    unsigned int brakeCalib; /* 0x3C */
    unsigned int accelCalib; /* 0x40 */
    unsigned int w44;           /* 0x44: itemButtonBlue, itemButtonRed and pad046 */
    unsigned int namCamOffsetY;
    unsigned int namCamOffsetX;
    unsigned short h50;         /* 0x50: freeCardBuy, freeCardRenew */
    unsigned char b52;          /* 0x52: freeCardRewrite */
    unsigned int w53;           /* 0x53: schedule[0..1] */
    BackupBytes4 s57;           /* schedule[2..3] */
    BackupBytes4 s5b;           /* schedule[4..5] */
    unsigned short h5f;         /* schedule[6] */
    unsigned char pad61[3];
    struct { unsigned int w[0x210 / 4]; } blk064;  /* card */
    struct { unsigned int w[0x26C / 4]; } stats;  /* 0x274 */
    struct { unsigned int w[0x2D00 / 4]; } blk4E0;  /* names */
    struct { unsigned int w[0x3840 / 4]; } blk31E0;  /* times */
} BackupWords; /* size 0x6A20 */
#pragma options align=reset

extern unsigned char g_backupAvailable; /* backup available */
extern int g_backupBusy;           /* backup busy */
/* FrameUpdate's view: the head through locals, the packed groups and the
 * four blocks as aggregates. */
#pragma options align=packed
struct BackupPacked8 { unsigned char byte2A; unsigned int word2B; unsigned short half2F; unsigned char byte31; };
struct BackupPacked15 { unsigned char byte52; unsigned int word53, word57, word5B; unsigned short half5F; };
#pragma options align=reset
struct BackupWords210 { unsigned int words[0x84]; };
struct BackupWords26C { unsigned int words[0x9B]; };
struct BackupWords2D00 { unsigned int words[0xB40]; };
struct BackupWords3840 { unsigned int words[0xE10]; };
struct FrameBackup {
    unsigned char version;
    unsigned int listenSocket, word08, coinsSeen, creditsSeen, word14;
    unsigned long long time;
    unsigned int word20, word24;
    unsigned short half28;
    struct BackupPacked8 packed2A;
    unsigned int steerCalib, posCalib, brakeCalib, accelCalib, word44, namCamOffsetY, namCamOffsetX;
    unsigned short half50;
    struct BackupPacked15 packed52;
    struct BackupWords210 block64;
    struct BackupWords26C block274;
    struct BackupWords2D00 block4E0;
    struct BackupWords3840 block31E0;
    void CaptureCalibration(const unsigned short *bits);
};
typedef char CheckFrameBackupSize[sizeof(struct FrameBackup) == 0x6A20 ? 1 : -1];
/* The record and the views its copy routines use. */
typedef union BackupRecord {
    BackupData d;
    BackupWords w;
    struct FrameBackup f;
} BackupRecord;

extern BackupRecord g_backupData;       /* working copy */
extern BackupRecord g_backupShadowCopy; /* published copy */
extern int BackupWriteSlot1(unsigned int chan, void *data);


/* Field-by-field publish of the working copy (alignment holes skipped). */
static inline void Backup_CopyToPublished(void) {
    g_backupShadowCopy.w.version = g_backupData.w.version;
    g_backupShadowCopy.w.listenSocket = g_backupData.w.listenSocket;
    g_backupShadowCopy.w.w08 = g_backupData.w.w08;
    g_backupShadowCopy.w.coinsSeen = g_backupData.w.coinsSeen;
    g_backupShadowCopy.w.creditsSeen = g_backupData.w.creditsSeen;
    g_backupShadowCopy.w.time = g_backupData.w.time;
    g_backupShadowCopy.w.w20 = g_backupData.w.w20;
    g_backupShadowCopy.w.w24 = g_backupData.w.w24;
    g_backupShadowCopy.w.h28 = g_backupData.w.h28;
    g_backupShadowCopy.w.b2a = g_backupData.w.b2a;
    g_backupShadowCopy.w.w2b = g_backupData.w.w2b;
    g_backupShadowCopy.w.h2f = g_backupData.w.h2f;
    g_backupShadowCopy.w.b31 = g_backupData.w.b31;
    g_backupShadowCopy.w.steerCalib = g_backupData.w.steerCalib;
    g_backupShadowCopy.w.posCalib = g_backupData.w.posCalib;
    g_backupShadowCopy.w.brakeCalib = g_backupData.w.brakeCalib;
    g_backupShadowCopy.w.accelCalib = g_backupData.w.accelCalib;
    g_backupShadowCopy.w.w44 = g_backupData.w.w44;
    g_backupShadowCopy.w.namCamOffsetY = g_backupData.w.namCamOffsetY;
    g_backupShadowCopy.w.namCamOffsetX = g_backupData.w.namCamOffsetX;
    g_backupShadowCopy.w.h50 = g_backupData.w.h50;
    g_backupShadowCopy.w.b52 = g_backupData.w.b52;
    g_backupShadowCopy.w.w53 = g_backupData.w.w53;
    g_backupShadowCopy.w.s57 = g_backupData.w.s57;
    g_backupShadowCopy.w.s5b = g_backupData.w.s5b;
    g_backupShadowCopy.w.h5f = g_backupData.w.h5f;
    g_backupShadowCopy.w.blk064 = g_backupData.w.blk064;
    g_backupShadowCopy.w.stats = g_backupData.w.stats;
    g_backupShadowCopy.w.blk4E0 = g_backupData.w.blk4E0;
    g_backupShadowCopy.w.blk31E0 = g_backupData.w.blk31E0;
}

#endif
