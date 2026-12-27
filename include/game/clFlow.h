#ifndef GAME_CLFLOW_H
#define GAME_CLFLOW_H

/* game/clFlow.cpp: the shared helpers of the flow screens (guide text,
 * caption, timer, screen fade, background sprites, menu sounds) and the
 * course tables. clFlow_Create returns the clFlow job, whose class stays
 * local to clFlow.cpp, so callers see it as void. FlowGuide_IsActive is
 * declared the way its caller reads it, testing only the low byte; the
 * definition returns int, so clFlow.cpp does not include this header. */

struct CupCourseEntry;
struct CourseSelectEntry;

struct clJobRunner;

#ifdef __cplusplus
extern "C" {
#endif

struct clJobRunner *clFlow_Create(void);
struct CupCourseEntry *CupCourse_GetRoundEntry(int round);
struct CourseSelectEntry *GetCourseSelectEntry(int idx);

int SetupBgSprites(unsigned char enable);
int FlowModeBanner_SetAnim(unsigned char flag);

int FlowGuide_Open(int value);
int FlowGuide_SetText(int value);
int FlowGuide_Close(void);
unsigned char FlowGuide_IsActive(void);

int FlowCaption_Open(int kind, unsigned char alt, short param);
int FlowCaption_Decide(short value);
int FlowCaption_SetValue(short value);
int FlowCaption_Exit(void);
int FlowCaption_Close(short value);

int InitBGM(void);
int FlowTimer_Set(float value);
int FlowTimer_UpdateDigits(void);
void FlowCoinDisplay_Show(int player);

void PlaySelectChangeSE(void);
void PlayCursorMoveSE(void);
void PlayDecideSE(void);
void PlayKeyPressSE(void);
void PlayNameDecideSE(void);
void PlayCourseNameVoice(unsigned int course);

void StartScreenFade(float duration);
void EndScreenFade(unsigned char reset);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char g_continueAfterGpClear;
extern unsigned char g_continueAsBattleGuest;
extern unsigned char g_continueChosen;
extern signed char g_flowHintFade;
extern signed char g_flowHintVariant;
#ifdef __cplusplus
}
#endif

#endif /* GAME_CLFLOW_H */
