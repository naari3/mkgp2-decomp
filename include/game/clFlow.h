#ifndef GAME_CLFLOW_H
#define GAME_CLFLOW_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void EndScreenFade(int);
int FlowCaption_Decide(short);
int FlowCaption_Open(int, unsigned char, short);
void FlowCoinDisplay_Show(int);
void FlowGuide_Close(void);
int FlowGuide_Open(int);
void FlowTimer_Set(float);
void InitBGM(void);
void PlayCursorMoveSE(void);
void PlayDecideSE(void);
void PlaySelectChangeSE(void);
void SetupBgSprites(int);
void StartScreenFade(float);
void clFlow_Create(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLFLOW_H */
