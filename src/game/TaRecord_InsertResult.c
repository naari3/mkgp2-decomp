/* TaRecord_InsertResult @ 0x80074C30: insert a finished time into the
 * current course's best-time list and, for a top-10 time, its name record. */
typedef unsigned short wchar;

#include "game/types/HiScoreName.h"


extern int g_ccClass;
extern int g_cupId;
extern int g_longRoundFlag;
extern int g_reverseRoundFlag;
extern int g_taLastInsertedRank; /* last inserted rank */
#include "game/types/BackupData.h"
extern BackupData g_backupData;

#pragma exceptions on
int TaRecord_InsertResult(wchar *name, unsigned char e0, unsigned char e1, unsigned char e2, unsigned char kart, float time)
{
    int cc = g_ccClass;
    int cls = cc - 1;
    int cup = g_cupId;
    int longRound = g_longRoundFlag;
    int reverse = g_reverseRoundFlag;
    int i;
    HiScoreName *names;
    float *times;
    int j;
    int k;
    int n;

    g_taLastInsertedRank = -1;
    if (cc == 0) return -1;
    if (cls < 0 || cls >= 2) return -1;
    if (cup < 0 || cup >= 9) return -1;
    if (longRound < 0 || longRound >= 2) return -1;
    if (reverse < 0 || reverse >= 2) return -1;

    names = g_backupData.names[cls][cup][longRound][reverse];
    times = g_backupData.times[cls][cup][longRound][reverse];
    for (i = 0; i < 50; i++) {
        if (time < times[i]) {
            g_taLastInsertedRank = i;
            break;
        }
    }
    if (g_taLastInsertedRank >= 0) {
        for (j = 49; j > g_taLastInsertedRank; j--) {
            times[j] = times[j - 1];
        }
        times[g_taLastInsertedRank] = time;
        if (g_taLastInsertedRank < 10) {
            for (k = 9; k > g_taLastInsertedRank; k--) {
                for (n = 0; n < 6; n++) {
                    names[k].name[n] = names[k - 1].name[n];
                }
                names[k].kart = names[k - 1].kart;
                names[k].extra[0] = names[k - 1].extra[0];
                names[k].extra[1] = names[k - 1].extra[1];
                names[k].extra[2] = names[k - 1].extra[2];
            }
            for (n = 0; n < 6; n++) {
                names[g_taLastInsertedRank].name[n] = name[n];
            }
            names[g_taLastInsertedRank].kart = kart;
            names[g_taLastInsertedRank].extra[0] = e0;
            names[g_taLastInsertedRank].extra[1] = e1;
            names[g_taLastInsertedRank].extra[2] = e2;
        }
    }
    return g_taLastInsertedRank;
}
