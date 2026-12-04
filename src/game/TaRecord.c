/* ---- TaRecord.c ---- */
/* === extracted from auto_03_80074910_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: sda21-referenced data --- */
extern int g_ccClass;
extern int g_cupId;
extern int g_longRoundFlag;
extern int g_reverseRoundFlag;
extern int g_taLastInsertedRank;
extern const float lbl_806D2EB0;

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */
#include "game/types/BackupData.h"
extern BackupData g_backupData;

/* --- function index (5 fns, .text 0x80074910..0x80074C30) ---
 * [  0] 0x80074910 size:0xC0    global TaRecord_GetEntry_Indexed
 * [  1] 0x800749D0 size:0xD0    global TaRecord_GetEntry_Current
 * [  2] 0x80074AA0 size:0xBC    global TaRecord_GetTime_Indexed
 * [  3] 0x80074B5C size:0xCC    global TaRecord_GetTime_Current
 * [  4] 0x80074C28 size:0x8     global TaRecord_GetLastInsertedRank
 */

/* --- forward decls --- */
void *TaRecord_GetEntry_Indexed(int index, int cc, int cup, int longRound, int reverse);
void *TaRecord_GetEntry_Current(int index);
float TaRecord_GetTime_Indexed(int index, int cc, int cup, int longRound, int reverse);
float TaRecord_GetTime_Current(int index);
int TaRecord_GetLastInsertedRank(void);

/* --- asm function bodies (.text order = fn address order) --- */
void *TaRecord_GetEntry_Indexed(int index, int cc, int cup, int longRound, int reverse) { /* 0x80074910 size:0xC0 */
    if (cc == 0) return 0;
    if (cc < 0 || cc >= 3) return 0;
    if (cup < 0 || cup >= 9) return 0;
    if (longRound < 0 || longRound >= 2) return 0;
    if (reverse < 0 || reverse >= 2) return 0;
    if (index < 0 || index >= 10) return 0;
    return &g_backupData.names[cc - 1][cup][longRound][reverse][index];
}

void *TaRecord_GetEntry_Current(int index) { /* 0x800749D0 size:0xD0 */
    int cc = g_ccClass;
    int cup = g_cupId;
    int longRound = g_longRoundFlag;
    int reverse = g_reverseRoundFlag;
    if (cc == 0) return 0;
    if (cc < 0 || cc >= 3) return 0;
    if (cup < 0 || cup >= 9) return 0;
    if (longRound < 0 || longRound >= 2) return 0;
    if (reverse < 0 || reverse >= 2) return 0;
    if (index < 0 || index >= 10) return 0;
    return &g_backupData.names[cc - 1][cup][longRound][reverse][index];
}

float TaRecord_GetTime_Indexed(int index, int cc, int cup, int longRound, int reverse) { /* 0x80074AA0 size:0xBC */
    if (cc == 0) return lbl_806D2EB0;
    if (cc < 0 || cc >= 3) return lbl_806D2EB0;
    if (cup < 0 || cup >= 9) return lbl_806D2EB0;
    if (longRound < 0 || longRound >= 2) return lbl_806D2EB0;
    if (reverse < 0 || reverse >= 2) return lbl_806D2EB0;
    if (index < 0 || index >= 10) return lbl_806D2EB0;
    return g_backupData.times[cc - 1][cup][longRound][reverse][index];
}

float TaRecord_GetTime_Current(int index) { /* 0x80074B5C size:0xCC */
    int cc = g_ccClass;
    int cup = g_cupId;
    int longRound = g_longRoundFlag;
    int reverse = g_reverseRoundFlag;
    if (cc == 0) return lbl_806D2EB0;
    if (cc < 0 || cc >= 3) return lbl_806D2EB0;
    if (cup < 0 || cup >= 9) return lbl_806D2EB0;
    if (longRound < 0 || longRound >= 2) return lbl_806D2EB0;
    if (reverse < 0 || reverse >= 2) return lbl_806D2EB0;
    if (index < 0 || index >= 10) return lbl_806D2EB0;
    return g_backupData.times[cc - 1][cup][longRound][reverse][index];
}

int TaRecord_GetLastInsertedRank(void) { /* 0x80074C28 size:0x8 */
    return g_taLastInsertedRank;
}

/* ---- TaRecord_InsertResult.c ---- */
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
