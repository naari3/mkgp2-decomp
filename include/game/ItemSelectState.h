#ifndef GAME_ITEMSELECTSTATE_H
#define GAME_ITEMSELECTSTATE_H

#include "game/types/RefillChoice.h"

struct PlayerData;
struct ResCtrl;
struct ItemSelectState {
    RefillChoice *refill;  /* the item chooser (cursor and the items picked) */
    /* groups[]; SELECT_PICK is the first of the three picked items. */
    enum Group {
        SELECT_OPENING, SELECT_MESSAGE, SELECT_FRAME, SELECT_PICK,
        SELECT_PACK = SELECT_PICK + 3, SELECT_ARROW_R, SELECT_ARROW_L, SELECT_GROUPS
    };
    struct SpriteAnimHandle *groups[SELECT_GROUPS];
    /* sprites[]; SPRITE_BAR marks the cursor's row, SPRITE_DIM darkens the screen. */
    enum SpriteIndex { SPRITE_PANEL, SPRITE_HEAD, SPRITE_OWN_ITEMS, SPRITE_BAR, SPRITE_DIM, SPRITE_COUNT };
    unsigned int sprites[SPRITE_COUNT];
    unsigned int itemSprites[66];
    TextManager *prompt;   /* "pick three items" */
    /* phase: SLIDE_IN brings the item table in (Begin), DIM_IN and
     * DIM_OUT fade the overlay sprite, PICK takes three items, and PICKED
     * sets doneFlag 90 frames later; WAIT does nothing. phaseFrames counts
     * the frames of the phase. */
    enum Phase {
        PHASE_IDLE, PHASE_SLIDE_IN, PHASE_WAIT, PHASE_DIM_IN, PHASE_DIM_OUT,
        PHASE_PICK, PHASE_PICKED
    };
    int fadeAlpha,slotIndex,phaseFrames,phase;
    unsigned char doneFlag,shownFlag,pad15a[2];
    struct Slot { int col, row, item; } slots[3];
    ItemSelectState();
    void CreatePanel(ResCtrl &plate);
    void CreatePrompt();
    void CreateBar(ResCtrl &plate);
    ~ItemSelectState();
    void Update();
    void MoveArrows();
    void InitSprites();
    void FillRemainingSlots();
    RefillChoice *GetRefillChoice() const { return refill; }
    int RecordRefill(PlayerData *playerData, const RefillChoice *choice, int &row, int &item);
    void ApplyFade(float fade);
    void DrawItems();
    void Begin();
    void Ready();
};
#endif
