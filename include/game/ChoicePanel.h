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
 * What a unit needs:
 *   - game/ChoicePanelClass.h as its first include (the class with its
 *     std::vector lists and TextManager's inline destructor), then
 *     game/ChoicePanelInline.h behind its own headers;
 *   - the TexMgr_* setters declared with TextManager * (types/TextManager.h,
 *     game/TextRenderer_Draw.h);
 *   - the MSL headers (MslObject in configure.py);
 *   - the confirm flag of ChoicePanel::Update passed as a bool
 *     (clMenuInput::Decided());
 *   - the container names of tools/extab_user_renames.json (copy them from
 *     clFlowEntry.cpp's entry).
 */

struct ChoicePanel;

#endif /* GAME_CHOICEPANEL_H */
