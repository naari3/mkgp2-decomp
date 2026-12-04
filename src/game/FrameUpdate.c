#include "game/FrameUpdate_private.h"

static inline void FrameBackup_Copy(void)
{
    {
        unsigned char byte00 = g_backupData.byte00;
        unsigned int word04 = g_backupData.word04;
        unsigned int word08 = g_backupData.word08;
        unsigned int word0C = g_backupData.word0C;
        unsigned int word10 = g_backupData.word10;
        unsigned long long qw18 = g_backupData.qw18;
        unsigned int word20 = g_backupData.word20;
        unsigned int word24 = g_backupData.word24;
        unsigned short half28 = g_backupData.half28;
        unsigned char byte2A = g_backupData.packed2A.byte2A;
        unsigned int word2B = g_backupData.packed2A.word2B;
        unsigned short half2F = g_backupData.packed2A.half2F;
        unsigned char byte31 = g_backupData.packed2A.byte31;
        unsigned int word34 = g_backupData.word34;
        unsigned int word38 = g_backupData.word38;
        unsigned int word3C = g_backupData.word3C;
        unsigned int word40 = g_backupData.word40;
        unsigned int word44 = g_backupData.word44;
        unsigned int word48 = g_backupData.word48;
        unsigned int word4C = g_backupData.word4C;
        unsigned short half50 = g_backupData.half50;
        unsigned char byte52 = g_backupData.packed52.byte52;
        unsigned int word53 = g_backupData.packed52.word53;
        unsigned int word57 = g_backupData.packed52.word57;
        unsigned int word5B = g_backupData.packed52.word5B;
        unsigned short half5F = g_backupData.packed52.half5F;
        g_backupShadowCopy.byte00 = byte00;
        g_backupShadowCopy.word04 = word04;
        g_backupShadowCopy.word08 = word08;
        g_backupShadowCopy.word0C = word0C;
        g_backupShadowCopy.word10 = word10;
        g_backupShadowCopy.qw18 = qw18;
        g_backupShadowCopy.word20 = word20;
        g_backupShadowCopy.word24 = word24;
        g_backupShadowCopy.half28 = half28;
        g_backupShadowCopy.packed2A.byte2A = byte2A;
        g_backupShadowCopy.packed2A.word2B = word2B;
        g_backupShadowCopy.packed2A.half2F = half2F;
        g_backupShadowCopy.packed2A.byte31 = byte31;
        g_backupShadowCopy.word34 = word34;
        g_backupShadowCopy.word38 = word38;
        g_backupShadowCopy.word3C = word3C;
        g_backupShadowCopy.word40 = word40;
        g_backupShadowCopy.word44 = word44;
        g_backupShadowCopy.word48 = word48;
        g_backupShadowCopy.word4C = word4C;
        g_backupShadowCopy.half50 = half50;
        g_backupShadowCopy.packed52.byte52 = byte52;
        g_backupShadowCopy.packed52.word53 = word53;
        g_backupShadowCopy.packed52.word57 = word57;
        g_backupShadowCopy.packed52.word5B = word5B;
        g_backupShadowCopy.packed52.half5F = half5F;
    }
    g_backupShadowCopy.block64 = g_backupData.block64;
    g_backupShadowCopy.block274 = g_backupData.block274;
    g_backupShadowCopy.block4E0 = g_backupData.block4E0;
    g_backupShadowCopy.block31E0 = g_backupData.block31E0;
}

static inline void FrameBackup_CaptureCalibration(struct FrameBackup *backup,
                                                 const unsigned short *bits)
{
    backup->word40 = bits[5];
    backup->word3C = bits[6];
}

#pragma exceptions on
#pragma push
#pragma opt_common_subs off
void FrameUpdate(void)
{
    if (g_backupWriteDelay != 0 && --g_backupWriteDelay <= 0) {
        FrameBackup_CaptureCalibration(&g_backupData, (const unsigned short *)g_jvsOperatorBits);
        if (g_backupAvailable != 0 && g_backupBusy == 0) {
            BackupWriteSlot1(0, &g_backupData);
            FrameBackup_Copy();
        }
    }
    if (g_bootCountdownFrames > 0) --g_bootCountdownFrames;
    ++g_frameCounter;
}
#pragma pop

