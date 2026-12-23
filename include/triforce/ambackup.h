#ifndef TRIFORCE_AMBACKUP_H
#define TRIFORCE_AMBACKUP_H

/* Functions of src/triforce/ambackup.c that other units call, as it defines them. */

struct BackupConfig;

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
