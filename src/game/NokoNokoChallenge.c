/*
 * NokoNokoChallenge: SaveResult and CalcResultText (0x80122C0C..0x80122E58).
 * Both are C with -Cpp_exceptions on, so CW emits their extab entries.
 */

#include "game/types/PlayerData.h"

extern int g_characterId;
extern int g_cupId;
extern int g_roundIndex;
extern int g_ccClass;
extern PlayerData g_playerData;
extern void *lbl_806D10A0[2];

extern unsigned char IsCardValid(void);
extern void SoundMgr_PlaySE(int);
extern void fn_8016C554(int);
extern void fn_80192208(int);
extern unsigned char RoundCupIsCompleted(void *, int, int, int);
extern void PlayerData_RecordCupClear(void *, int, int, int);
extern void PlayStats_OnMissionResult_Stub(void);
extern void Empty_NokoNokoHook(int, int, int);
extern unsigned char *RoundResult_GetInstance(void);

#include "game/singleton.h"
#include "game/types/PlayerData.h"
/* --- owned .rodata 0x80355840..0x803558A8 (tools/own_data.py) --- */
#pragma force_active on
const int NokoNokoChallenge_SaveResult_rodata_80355840[13][2] = { 234, 219, 255, 249, 268, 270, 297, 293, 318, 303, 340, 338, 361, 345, 382, 367, 403, 397, 424, 420, 445, 441, 467, 452, 488, 473 };
#pragma force_active reset

#pragma exceptions on
void NokoNokoChallenge_SaveResult(void *param_1, int param_2, unsigned int param_3) {
    int characterId = g_characterId;
    if (IsCardValid() == 1) {
        param_3 = ((unsigned int)(-param_2 & ~param_2)) >> 31;
    }
    if ((param_3 & 0xff) == 1) {
        fn_8016C554(1);
        if (g_cupId == 0xe) {
            fn_80192208(g_characterId + 9);
        }
        SoundMgr_PlaySE(NokoNokoChallenge_SaveResult_rodata_80355840[characterId][0]);
    } else {
        fn_8016C554(0);
        if (g_cupId == 0xe) {
            fn_80192208(g_characterId + 9);
        }
        SoundMgr_PlaySE(NokoNokoChallenge_SaveResult_rodata_80355840[characterId][1]);
    }
}

/* Cup number -> index within its group (cups 9+ are the second group). */
static inline int CupIndex(int cup) {
    if (cup >= 9) {
        cup -= 9;
    } else {
        cup -= 1;
    }
    return cup;
}
/* The same index, taken from where the cup is stored. The pointer comes in
 * untyped: the conversion keeps this read apart from the caller's own reads
 * of the cup (the target loads g_cupId again right after the test) and the
 * index is computed in a second register, both arms kept. */
static inline int CupIndexAt(const void *cup) {
    int idx = *(const int *)cup;
    if (idx >= 9) {
        idx -= 9;
    } else {
        idx -= 1;
    }
    return idx;
}
static inline void CheckCard(int round, int cc, int cup) {
    if (cup >= 0 && round >= 0 && cc >= 0) {
        IsCardValid();
    }
}
int NokoNokoChallenge_CalcResultText(void *self, unsigned char goal, int text) {
    void *hook = SINGLETON_INSTANCE(lbl_806D10A0[0]);
    int result = 0;
    int afterFinal = g_roundIndex > 3;
    if (goal) {
        if (CupIndexAt(&g_cupId) >= 0) {
            if (RoundCupIsCompleted(&g_playerData, g_ccClass, g_cupId, afterFinal) == 1) {
                result = 1;
            }
            PlayerData_RecordCupClear(&g_playerData, g_cupId, afterFinal, 1);
        }
        PlayStats_OnMissionResult_Stub();
        CheckCard(g_roundIndex > 3, g_ccClass, CupIndex(g_cupId));
        if (hook != 0) {
            Empty_NokoNokoHook((int)hook, 0, text);
        }
    } else {
        PlayerData_RecordCupClear(&g_playerData, g_cupId, afterFinal, 0);
        if (hook != 0) {
            Empty_NokoNokoHook((int)hook, -1, text);
        }
    }
    RoundResult_GetInstance()[0x20] = goal;
    return result;
}
#pragma exceptions reset
