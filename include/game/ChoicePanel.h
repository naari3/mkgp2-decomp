#ifndef GAME_CHOICEPANEL_H
#define GAME_CHOICEPANEL_H

/* The yes/no panel of the card, continue and result screens. Its functions
 * are inline in the original, in a header every user of the panel included:
 * game/ChoicePanelInline.h (the class is game/types/ChoicePanel.h). Each
 * unit generates its own copies behind their first user and the linker keeps
 * those of game/resultscene/resultscene_nm1.cpp.
 *
 * The units that own a panel include the bodies: resultscene_nm1,
 * clCSSceneAccoladeTA, clFlowCard, clCSSceneNextRaceBT, BattleContinueScene,
 * ContinueScene, clFlowEntry, clFlowEntryBT, clMnCardT01, CardCreditFlow.
 * Left: ContinueSceneTick and ContinueSceneDraw, parts of ContinueScene.cpp
 * still built apart with other flags, which use the declarations below.
 * (ContinueScene.cpp's .rodata ends in the target with the vector texts at
 * 0x803F08B4, now game/autodata/rodata_803F08B4.c: the file needs -rostr and
 * its string order before it can own them.) What a unit needs:
 *   - game/ChoicePanelClass.h as its first include (the class with its
 *     std::vector lists and TextManager's inline destructor), then
 *     game/ChoicePanelInline.h behind its own headers;
 *   - the TexMgr_* setters declared with TextManager * (game/TexMgr.h,
 *     game/TextRenderer.h);
 *   - the MSL headers (MslObject in configure.py);
 *   - the confirm flag of ChoicePanel_Update passed as a bool
 *     (InputState::Decided());
 *   - the container names of tools/extab_user_renames.json (copy them from
 *     clFlowEntry.cpp's entry).
 */

struct ChoicePanel;

#ifndef CHOICEPANEL_INLINE
#ifdef __cplusplus
extern "C" {
#endif
void ChoicePanel_dtor(struct ChoicePanel *p, int flag);
void ChoicePanel_Draw(struct ChoicePanel *p);
int ChoicePanel_Choose(struct ChoicePanel *p, int v, int unused);
void ChoicePanel_Close(struct ChoicePanel *p);
#ifdef __cplusplus
}
#endif
#endif

#endif /* GAME_CHOICEPANEL_H */
