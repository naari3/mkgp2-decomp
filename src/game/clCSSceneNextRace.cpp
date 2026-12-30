/*
 * clCSSceneNextRace (the "next race" scene after a result) and the panel it
 * opens, clCSPartsYNWindowNR (the credit yes/no window asking for coins).
 *
 * `-inline deferred`: ordinary definitions in reverse address order. The
 * scene's key function (its destructor) is defined last, so its class action
 * comes first (base list, table, names), then all ordinary code, then the
 * panel's class action. The panel's IsReady and DrawExtra are inline in the
 * class: they are only generated for its table, i.e. after its names, which
 * is why the label strings follow "clCSPartsYNWindow" in `.rodata` and the
 * two functions are the last code of the unit (0x80162D90, 0x8016303C).
 */
#include "game/InputButtons.h"
#include "game/types/teSingleton.h"
#include "game/types/InputManager.h"
#include "game/types/clRankLog.h"
#include "game/types/clMenuInput.h"
#include "game/CupRoundTable.h"
#include "game/GameIds.h"
#include "game/Rumble.h"
#include "game/types/clSceneInterface.h"
#include "game/CSParts.h"
#include "game/DemoKartScene.h"

#include "game/speed_curves.h"
#include "game/clFlow.h"
#include "game/CreditMgr.h"
#include "game/RankLog.h"
#include "game/BootDispatcher.h"
#include "game/types/RoundResult.h"
#include "game/CardReward.h"
#include "game/CourseTables.h"
#include "game/misc3d/Draw2D.h"
#include "game/types/BackupData.h"
#include "game/ItemTables.h"
#include "game/types/ItemClassColor.h"
#include "game/GetLangText.h"
#include "game/SpriteHandle.h"
#include "game/types/clCSPartsYNWindow.h"

/* Declarations for clCSSceneNextRace.cpp (next-race scene and its credit panel). */

extern "C" {
class clRankLog;
}

/* Yes/no window (table 0x8048EFD4). IsReady and DrawExtra are its last two
 * slots, overridden by the credit panel. */

struct clCSPartsYNWindowNR : clCSPartsYNWindow {
    int coinsNeeded;
    unsigned char creditReady;
    unsigned char movedToYes;  /* the first credit has moved the cursor to yes */
    unsigned char showYen;     /* options.coin: the price in yen (100 per coin), not in coins */
    unsigned char changed, confirmed;
    unsigned char IsCreditReady() const;
    clCSPartsYNWindowNR() : clCSPartsYNWindow(0) {
        this->SetTimer(1200);
        coinsNeeded = CreditMgr_GetCoinsNeeded(CREDIT_SLOT_NEXT_RACE);
        changed = 0;
        int coins = CreditMgr_GetCoinsPerStart(1);
        if (coins > 1 && coins != coinsNeeded) changed = 1;
        creditReady = 0;
        movedToYes = 0;
        showYen = g_backupData.options.coin;
        confirmed = 0;
        CreditMgr_SetActiveSlot(CREDIT_SLOT_NEXT_RACE);
    }
    virtual ~clCSPartsYNWindowNR();
    /* fakematch (goto): both presses jump to the closing code after the
     * timer branch. Moving it into an inline member changes the code.
     * natural: `return Finish();` with the closing code in bool Finish().
     * 12-27: a done flag, or the timer branch in a helper that returns whether
     * to close, keeps the flag in a register (1 to 7 instructions more);
     * `do { ... break; } while (0)` gives the same code as the goto.
     * clRsContinueTaskBT::Select has the same goto. */
    /* Returns 1 once the choice is made. A press on yes with coins still
     * missing only rumbles, and the first such press restarts the
     * 1200-frame timer; with the coins in, it confirms the play
     * (g_continueChosen) and tells the rank log (ResetRaceStagingState,
     * OnRoundComplete). A press on no, or the timer running out, chooses
     * no. A change in the coins needed restarts the timer, and the first
     * credit to come in moves the cursor to yes once. */
    virtual bool IsReady() {
    int oldNeeded = coinsNeeded;
    coinsNeeded = CreditMgr_GetCoinsNeeded(CREDIT_SLOT_NEXT_RACE);
    if (oldNeeded != coinsNeeded) {
        changed = 1;
        SetTimer(1200);
    }
    unsigned char creditReady = IsCreditReady();
    int state = 0;
    unsigned char pressed = 0;
    if (teSingleton<clMenuInput>::GetInstance()) state = teSingleton<clMenuInput>::GetInstance()->dir;
    if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_ACCEL) ||
        GetInputManager()->GetPlayer(0)->IsPressed(INPUT_ITEM)) pressed = 1;
    if (!TickTimer()) {
        SetCursor(1);
    } else {
        if (GetCursor() == 0) {
            if (coinsNeeded > 0) {
                if (pressed) {
                    SetRumbleMode(0, RUMBLE_FLASH, 1);
                    StartSlotAnim(0);
                    if (!confirmed) {
                        confirmed = 1;
                        SetTimer(1200);
                    }
                }
            } else if (pressed) {
                SetRumbleMode(0, RUMBLE_FLICKER, 10);
                goto finish;
            }
            if (state == INPUT_STEP_NEXT) SetCursor(1);
        } else {
            if (pressed) {
                SetRumbleMode(0, RUMBLE_FLICKER, 10);
                goto finish;
            }
            if (state == INPUT_STEP_PREV) {
                SetCursor(0);
            } else if (creditReady && creditReady != this->creditReady && !movedToYes) {
                movedToYes = 1;
                SetCursor(0);
            }
        }
        this->creditReady = creditReady;
        return 0;
    }
finish:
    if (GetCursor() == 0) {
        if (coinsNeeded <= 0 && CreditMgr_TryConfirmPlay(CREDIT_SLOT_NEXT_RACE)) {
            g_continueChosen = 1;
            clRankLog *t = teSingleton<clRankLog>::GetInstance();
            if (t) {
                t->ResetRaceStagingState();
                t->OnRoundComplete();
            }
        } else {
            SetCursor(1);
        }
    }
    return 1;
}
    virtual void DrawExtra() {
    DrawSprite(0, RES_SEL_PIC_INSERT_COIN, 0, 4.0f, -29.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    if (coinsNeeded > 0) {
        if (isEnglishVersion() == 1) {
            if (changed) {
                DrawText(0, "Please insert", -105.0f, 46.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                DrawText(0, "　　more %d coin(s)", -105.0f, 76.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, coinsNeeded);
            } else {
                DrawText(0, "Please insert", -105.0f, 46.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                DrawText(0, "　　　　　　 %d coin(s)", -105.0f, 76.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, coinsNeeded);
            }
        } else if (showYen) {
            if (changed) {
                DrawText(0, "あと%d00円", -105.0f, 46.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, coinsNeeded);
                DrawText(0, "　　入れてください", -105.0f, 76.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
            } else {
                DrawText(0, "%d00円", -105.0f, 46.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, coinsNeeded);
                DrawText(0, "　　入れてください", -105.0f, 76.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
            }
        } else if (changed) {
            DrawText(0, "コインをあと%d枚", -105.0f, 46.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, coinsNeeded);
            DrawText(0, "　　入れてください", -105.0f, 76.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        } else {
            DrawText(0, "コインを%d枚", -105.0f, 46.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, coinsNeeded);
            DrawText(0, "　　入れてください", -105.0f, 76.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        }
    } else if (isEnglishVersion() == 1) {
        if (coinsNeeded < 0) {
            DrawText(0, "Step on gas pedal", -105.0f, 46.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
            DrawText(0, "　　　　　　to start", -105.0f, 76.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        }
    } else {
        DrawText(0, GetLangText(LANG_CHALLENGE_YES), -45.0f, 46.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    }
    DrawSprite(1, RES_SEL_PIC_WALK_AWAY, 0, 4.0f, -29.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    DrawText(1, GetLangText(LANG_CHALLENGE_NO), -57.0f, 46.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
}
};

/* coinsNeeded is the coins still missing (CreditMgr_GetCoinsNeeded): 0 or less
 * means the next race can be paid for. */
inline unsigned char clCSPartsYNWindowNR::IsCreditReady() const {
    return coinsNeeded <= 0;
}

struct clCSSceneNextRace : clSceneInterface {
    virtual ~clCSSceneNextRace();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    void DrawInfo(float alpha);
    clCSPartsYNWindow *panel;
    int padC;
    unsigned char active;
    /* phase: the title slides in, the credit fades in, the yes/no window
     * asks, everything slides out, then done. */
    enum Phase { PHASE_TITLE_IN, PHASE_INFO_IN, PHASE_ASK, PHASE_LEAVE, PHASE_DONE = 99 };
    int phase;
    float timer;
    unsigned char cardRw;  /* card reader usable: without it no reward item is picked or shown */
    int cup, round;  /* the next race (clRsInfomation) */
    int longRound, variant;  /* from CupRoundTable: which of the cup's two courses (as
                              * g_longRoundFlag) and its variant; -1 without the table */
    int item;
    clCSSceneNextRace();
};

clSceneInterface *clCSSceneNextRace_Create() { return new clCSSceneNextRace; }
/* The next race screen: the cup and round from the round result, their
 * course and variant, and the card's prize item for them (none without
 * the card reader). */
inline clCSSceneNextRace::clCSSceneNextRace() {
    panel = 0;
    active = 0;
    phase = PHASE_TITLE_IN;
    timer = 0.0f;
    cardRw = 1;
    if (!CardRwAvailable_Get() || CardRwOff_Get() == 1) {
        cardRw = 0;
    }
    cup = RoundResult_GetInstance()->nextCup;
    round = RoundResult_GetInstance()->nextRound;
    longRound = -1;
    variant = -1;
    item = 0;
    CupRoundTable *p = CupRoundTable::GetInstance();
    if (p != 0) {
        longRound = p->GetLongRound(cup, round);
        variant = p->GetVariant(cup, round);
        item = CardReward_Pick(cup, round);
        if (item <= 0 || item >= ITEM_COUNT) {
            item = 0;
        } else if (cardRw == 0) {
            item = 0;
        }
        CupRoundTable::Destroy();
    }
    CreditMgr_SetActiveSlot(CREDIT_SLOT_NEXT_RACE);
    InitRumbleController(1);
}
void clCSSceneNextRace::Destroy() {
    delete this;
}
clCSPartsYNWindowNR::~clCSPartsYNWindowNR() {
    CreditMgr_SetActiveSlot(CREDIT_SLOT_GAME);
}
clCSSceneNextRace::~clCSSceneNextRace() {
    SpriteHandle_ResetAll();
    if (panel) {
        delete panel;
    }
    DestroyRumbleController();
}
/* The next race's course picture and its round and course names; with a card,
 * the item the winner gets (its icon, a plus for the special items from 159,
 * and its name in its class colour). */
inline void clCSSceneNextRace::DrawInfo(float alpha) {
    Draw2D_SpriteAlpha(0, 104.0f, 113.0f, alpha, Cup_GetSpriteResource(cup, longRound, variant));
    Draw2D_TextF1Alpha(0, 185.0f, 93.0f, alpha, "%s　%s", Round_GetName(round, -1),
                       Course_GetName(cup, longRound, -1));
    if (cardRw && item != 0) {
        int special = (item >= ITEM_NO_EQUIP) ? 1 : 0;
        int descriptor = Item_GetTier(item);
        Item_GetOverlayIcon(item);
        ItemClassColor *color = ItemClass_GetColor(descriptor);
        Draw2D_SpriteAlpha(0, 281.0f, 134.0f, alpha, Item_GetIconSprite(item));
        if (special) {
            Draw2D_SpriteAlpha(0, 301.0f, 120.0f, alpha, RES_CARD_PLUS);
        }
        Draw2D_TextF0Alpha(0, 332.0f, 121.0f, alpha, GetLangText(LANG_WINNERS_PRIZE));
        if (color) {
            Draw2D_TextF0RGBA(0, 332.0f, 141.0f, color->r, color->g, color->b, color->a * alpha,
                              Item_GetLocalizedName(item));
        } else {
            Draw2D_TextF0Alpha(0, 332.0f, 141.0f, alpha, Item_GetLocalizedName(item));
        }
    }
}

/* Updates and draws: the "next round?" title slides in from the right in
 * 30 frames, the race info comes in over 30, the yes/no window asks (lamp 0
 * on), and when it finishes both leave to the left in 30 frames; the frame
 * after that sets done. */
void clCSSceneNextRace::Update() {
    float t;
    if (done) {
        return;
    }
    if (phase == PHASE_DONE) {
        done = 1;
        return;
    }
    switch (phase) {
    case PHASE_TITLE_IN:
        Draw2D_Sprite(0, 640.0f * (1.0f - timer / 30.0f) + 284.0f, 46.0f, RES_SEL_NEXT_ROUND_QUESTION);
        if (timer >= 30.0f) {
            phase = PHASE_INFO_IN;
            timer = 0.0f;
        }
        break;
    case PHASE_INFO_IN: {
        t = timer / 30.0f;
        DrawInfo(t);
    }
        Draw2D_Sprite(0, 284.0f, 46.0f, RES_SEL_NEXT_ROUND_QUESTION);
        if (timer >= 30.0f) {
            phase = PHASE_ASK;
            timer = 0.0f;
            if (!panel) {
                SetRumbleOutput(0, 1);
                panel = new clCSPartsYNWindowNR;
            }
        }
        break;
    case PHASE_ASK: {
        DrawInfo(1.0f);
    }
        Draw2D_Sprite(0, 284.0f, 46.0f, RES_SEL_NEXT_ROUND_QUESTION);
        if (panel) {
            panel->Update();
            if (panel->finished) {
                phase = PHASE_LEAVE;
                timer = 0.0f;
            }
        } else {
            phase = PHASE_LEAVE;
            timer = 0.0f;
        }
        break;
    case PHASE_LEAVE: {
        t = timer / 30.0f;
        DrawInfo(1.0f - t);
        Draw2D_Sprite(0, 284.0f - 640.0f * t, 46.0f, RES_SEL_NEXT_ROUND_QUESTION);
        if (timer >= 30.0f) {
            phase = PHASE_DONE;
            timer = 0.0f;
        }
        break;
    }
    }
    if (panel) {
        panel->Draw();
    }
    RumbleUpdate();
    timer += 1.0f;
    if (!active) {
        active = 1;
    }
}
/* Every sprite layer and the panel's model. */
void clCSSceneNextRace::Draw() {
    if (!done && active == 1) {
        for (int i = 0; i < 8; i++) {
            SpriteHandle_DrawSingleLayer(i);
        }
        if (panel) {
            panel->Render();
        }
        HSD_StateInvalidate(HSD_STATE_ALL);
    }
}
