#ifndef TRIFORCE_AMJVS_H
#define TRIFORCE_AMJVS_H

/* Functions of src/triforce/amjvs.c that other units call, as it defines them. */

struct JvsOutCfg;
struct JvsStats;

#ifdef __cplusplus
extern "C" {
#endif

long AmJvs_SetGpOut(long node, unsigned char n, unsigned char* data);
long AmJvs_GetAnalog(long node, unsigned long ch);
long AmJvs_GetAnalogInfo(long node, unsigned char* chans, unsigned char* bits);
long AmJvs_GetCoin(long node, unsigned long ch);
long AmJvs_GetCoinSlotCount(long node, unsigned char* chans);
long AmJvs_GetSwitchByte(long node, unsigned char player, unsigned char byte);
long AmJvs_GetSwitchInfo(long node, unsigned char* players, unsigned char* bits);
long AmJvs_SetBaseOutput(struct JvsOutCfg* out);
unsigned char AmJvs_GetBaseStatus(void);
unsigned char AmJvs_GetNodeCount(void);
long AmJvs_GetErrorStats(long node, struct JvsStats* out);
long AmJvs_Init(void);
long AmJvs_InitStep(void);
long AmJvs_Update(void);
long AmJvs_Shutdown(void);

#ifdef __cplusplus
}
#endif

#endif
