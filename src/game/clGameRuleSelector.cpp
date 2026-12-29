/* clGameRuleSelector (0x800A5578..0x800A58A0): the debug stage/type/player
 * selector job that runs before a VS race. Destroying it applies the chosen
 * course and seats the chosen player. Built with RTTI, so the class names
 * of the selector and its clJobRunner base lead the file's .rodata; with
 * -inline deferred the functions are written in reverse .text order. */

#include "game/clGame.h"
#include "game/InputButtons.h"
#include "game/WrapInRange.h"
#include "game/Profiler.h"

#include "game/types/InputPlayer.h"

#include "game/InputMgr.h"
#include "game/types/clJobRunner.h"

struct clGameRuleSelector : clJobRunner {
    int cursor;
    int cup;        /* g_cupId to start; 0x11 values (CUP_TEST .. CUP_DN_CHALLENGE) */
    int longRound;  /* 0 short, 1 long */
    int variant;    /* never changed from 0 */
    int player;

    clGameRuleSelector() {
        cursor = 0;
        cup = 0;
        longRound = 0;
        variant = 0;
        player = 0;
    }
    virtual int Update();
    virtual void Draw();
    virtual ~clGameRuleSelector();
};

extern "C" clJobRunner *VSModeIntro_Ctor()
{
    return new clGameRuleSelector;
}

/* The debug rule page: INPUT_DECIDE steps the row under the cursor (stage
 * 0..16, short or long, player 0..14), INPUT_UP and INPUT_DOWN move the
 * cursor. Returns FLOWJUMP_NEXT on INPUT_CANCEL, else FLOWJUMP_STAY; the
 * page is printed here, not in Draw. */
int clGameRuleSelector::Update() {
    InputPlayer *pad = GetInputManager()->GetPlayer(0);
    unsigned char pressed = pad->IsPressed(INPUT_DECIDE);

    switch (cursor) {
    case 0:
        if (pressed == 1) {
            cup++;
            cup = WrapInRange(cup, 0, 0x10);
        }
        break;
    case 1:
        if (pressed == 1) {
            longRound++;
            longRound = WrapInRange(longRound, 0, 1);
        }
        break;
    case 2:
        if (pressed == 1) {
            player++;
            player = WrapInRange(player, 0, 0xE);
        }
        break;
    }

    if (pad->IsPressed(INPUT_UP) == 1) {
        cursor--;
    } else if (pad->IsPressed(INPUT_DOWN) == 1) {
        cursor++;
    }
    cursor = WrapInRange(cursor, 0, 2);

    if (pad->IsPressed(INPUT_CANCEL) == 1) {
        return FLOWJUMP_NEXT;
    }
    OverlayText(2, 2, 4, "Select stage %d max %d", cup, 0x11);
    OverlayText(2, 2, 5, "Select type  0 is short 1 is long %d", longRound);
    OverlayText(2, 2, 6, "Select player %d", player);
    OverlayText(2, 0, cursor + 4, "=>");
    return FLOWJUMP_STAY;
}

void clGameRuleSelector::Draw() {}

clGameRuleSelector::~clGameRuleSelector() {
    SetCourseParams(cup, longRound, variant, 0);
    RaceSlot_InitSlot(7, 0, player, 1, 0);
}
