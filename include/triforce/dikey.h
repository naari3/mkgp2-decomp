#ifndef TRIFORCE_DIKEY_H
#define TRIFORCE_DIKEY_H

/* Functions of src/triforce/dikey.c that other units call, as it defines them. */

#ifdef __cplusplus
extern "C" {
#endif

void DIKey_Begin(unsigned long cmd, unsigned long offset, unsigned long length);
int DIKey_SendStep(void);
void DIKey_Save(void);
void DIKey_Restore(void);

#ifdef __cplusplus
}
#endif

#endif
