#ifndef TRIFORCE_AMBACKUP_H
#define TRIFORCE_AMBACKUP_H

/* Functions of src/triforce/ambackup.c that other units call, as it defines them. */

/* What names a backup record on the backup board. */
typedef struct BackupConfig {
    /* 0x00 */ unsigned char id[8];
    /* 0x08 */ unsigned long size;
    /* 0x0C */ unsigned long flags;
} BackupConfig;

#ifdef __cplusplus
extern "C" {
#endif

long BackupRead(unsigned long chan, void* data);
long BackupWriteSlot0(unsigned long chan, void* data);
long BackupReadConfigured(unsigned long chan, void* data, struct BackupConfig* cfg);
long AmBackup_Shutdown(void);
long BackupInit(struct BackupConfig* cfg);

#ifdef __cplusplus
}
#endif

#endif
