#ifndef TRIFORCE_AMBACKUP_H
#define TRIFORCE_AMBACKUP_H

/* Functions of src/triforce/ambackup.c that other units call, as it defines them. */

/* What names a backup record on the backup board. */
typedef struct BackupConfig {
    /* 0x00 */ unsigned char id[8];
    /* 0x08 */ unsigned long size;
    /* 0x0C */ unsigned long flags;
} BackupConfig;

/* BackupConfig.flags */
#define BACKUP_CHECKSUM      0x01 /* keep a byte sum of the data in the header */
#define BACKUP_TWO_COPIES    0x02 /* write the record twice, one after the other */
#define BACKUP_PREFER_SECOND 0x04 /* read the second copy when both check out */
#define BACKUP_BLOCK_MODE    0x10 /* DMA instead of one register access a byte */

/* What the Backup* calls return while another one holds the backup. */
#define AMBACKUP_BUSY 5

#ifdef __cplusplus
extern "C" {
#endif

long BackupRead(unsigned long chan, void* data);
long BackupWriteSlot0(unsigned long chan, void* data);
long BackupWriteSlot1(unsigned long chan, void* data);
long BackupReadConfigured(unsigned long chan, void* data, struct BackupConfig* cfg);
long AmBackup_Shutdown(void);
long BackupInit(struct BackupConfig* cfg);

#ifdef __cplusplus
}
#endif

#endif
