/* clMiyoshi (0x80061054..0x8006178C): a debug
 * job that writes a made-up card. A menu picks the character, the clears of
 * each class, used / gold / location-test flags, the wins, the mileage and
 * the items; its last row builds g_playerData from them (Construct) and
 * saves it to the card. Also the card command and test-word name tables. */
extern "C" {
#include "game/types/PlayerData.h"
#include "game/types/size_t.h"
#include "game/types/DisplayContext.h"

/* .rodata 0x802EE028..0x802EE320 belongs to this file (pool_audit): Draw
 * addresses its menu strings from the section start (lbl_802EE028 + 0x220..).
 * The tables below are in the order their strings take in .rodata and
 * .sdata2 (parse order). */
#include "game/Sci2CardRW.h"
extern const char *sMiyCC0[3] = { "Non", "50cc", "50cc URA" };
static const char *sMiyCC1[3] = { "Non", "100cc", "100cc URA" };
static const char *sMiyCC2[3] = { "Non", "150cc", "150cc URA" };
const char *sMiyUsedNames[2] = { "50", "1" };
const char *sMiyGoldNames[2] = { "take RANDOM", "take GOLD" };
const char *sMiyLocTestNames[2] = { "MASTER", "LOCATION TEST" };
static const char *sMiyChara[13] = {
    "MARIO", "LUIGI", "WARIO", "PEACH", "BOWSER", "TOAD", "DONKEY KONG", "YOSHI", "PAC-MAN", "Ms.PAC-MAN", "BLINKY", "WALUIGI", "MAMETCH"
};
const char *sMiyItemModeNames[2] = { "Take Standard", "Take All" };
extern const char *const g_miyCardCommandNames[18] = {
    "CMD RESET", "INIT", "EJECT", "ERASE", "GET CARD", "PRINT", "READ CARD ONLY", "READ CARD AND DATA", "WRITE DATA", "STATUS", "CANCEL", "SETTING", "CLEANING", "cp::Eject", "cp::Insert", "cp::Read", "cp::Write", "cp::Print"
};
extern const char *const g_miyCardTestWords[20] = {
    "MARIO KART", "YAMANA", "YAMASITA", "YAMATO", "KIMURA", "YAMAZAKI", "MARIO", "PACMAN", "X68", "PANIC", "STOP", "1234567890", "ABCDEFGHIJ", "BLUE BACK", "ALPHA BLEND", "tron", "flying disc", "punch", "kick", "jump"
};
/* .data 0x803F9E18..0x803F9F2C is this file's too: Draw indexes the name
 * tables from one data base (addi rX, base, 0x24 / 0x0 / 0xC / 0x18 / 0x58). */
int sMiyWins[16] = { 0, 4, 9, 14, 19, 24, 29, 34, 39, 44, 49, 59, 69, 79, 89, 99 };
struct MiyoshiCardCmd { unsigned char (*init)(); unsigned char (*poll)(); const char *name; };
struct MiyoshiCardCmd sMiyCardCmds[4] = {
    { card_eject_init, card_eject_state_machine, "eject" },
    { card_send_cleaning_cmd_init, card_cleaning_state_machine, "insert" },
    { card_send_read_cmd_init_dup_unused, card_read_state_machine, "read" },
    { Sci2Card_WriteTrackData_StartFlow, Sci2Card_WriteTrackData_PollState, "write" },
};
/* Only observed lifetime/layout: 4B mode, 44B state, 216B display context. */
} /* extern "C" */
#include "game/types/operator_new.h"
struct MiyoshiState;
extern "C" {
MiyoshiState *g_miyoshiState;
#include "game/MemoryManager_Alloc.h"
}
struct MiyoshiState {
    /* The menu rows, in the order DrawMenu lists them. */
    enum Row {
        ROW_CHARACTER, ROW_CLEARS50, ROW_CLEARS100, ROW_CLEARS150, ROW_USED, ROW_GOLD,
        ROW_LOCATION_TEST, ROW_WINS, ROW_MILEAGE, ROW_ITEMS, ROW_EXIT
    };
    /* status: the menu, then save the card and write it. */
    enum Status { STATUS_MENU, STATUS_SAVE, STATUS_WRITE, STATUS_DONE };
    int status, selection, counter, character, clears50, clears100, clears150;
    unsigned char used, gold, locTest, reserved1f;
    int winsIndex, mileage;
    unsigned char allItems;
    MiyoshiState() {
        character = 0;
        clears50 = 0;
        clears100 = 0;
        clears150 = 0;
        used = 0;
        gold = 0;
        locTest = 0;
        winsIndex = 0;
        mileage = 0;
        selection = ROW_CHARACTER;
        allItems = 0;
        status = STATUS_MENU;
        counter = 0;
    }
};
/* clMiyoshi, the card-create test mode. Built with -RTTI on -rostr
 * -inline deferred: the compiler emits the names, base list, table and the
 * two records, and the definitions below come in reverse address order. */
#include "game/types/clJobRunner.h"
class clMiyoshi : public clJobRunner {
public:
    clMiyoshi() { g_miyoshiState = new MiyoshiState; }
    virtual int Update();
    virtual void Draw();
    virtual ~clMiyoshi();
};
extern "C" {
#include "game/DisplayContext.h"
}
static inline void Miyoshi_EnsureContext() {
    if (g_displayContext == 0) {
        g_displayContext = new DisplayContext;
    }
}
#include "game/types/clInputInterface.h"
extern "C" {
#include "game/CardSave_Tick.h"
struct InputManager;
#include "game/InputMgr.h"

#include "game/WrapInRange.h"
}
extern "C" struct clJobRunner *clMiyoshi_Create() { return new clMiyoshi; }
clMiyoshi::~clMiyoshi() {
    MemoryManager_TimedFree(g_miyoshiState);
    g_miyoshiState = 0;
    /* `== 0` as in the target: a slip in the original, which so deletes only
     * a null pointer and never frees the context here. */
    if (g_displayContext == 0) {
        delete g_displayContext;
        g_displayContext = 0;
    }
}
static inline bool MiyoshiState_IsDone(const MiyoshiState *state) {
    if (state->status != MiyoshiState::STATUS_DONE) {
        return false;
    }
    return true;
}

int clMiyoshi::Update() {
    clInputInterface *input = GetInputManager()->GetPlayer(0);
    unsigned char decide = input->IsPressed(1);
    unsigned char next = input->IsPressed(0x80);
    MiyoshiState *state = g_miyoshiState;

    if (state->status == MiyoshiState::STATUS_MENU) {
        if (next == 1) {
            state->selection =
                WrapInRange(state->selection + 1, MiyoshiState::ROW_CHARACTER, MiyoshiState::ROW_EXIT);
        } else if (decide == 1) {
            switch (state->selection) {
            case MiyoshiState::ROW_CHARACTER:
                state->character = WrapInRange(state->character + 1, 0, 12);
                break;
            case MiyoshiState::ROW_CLEARS50:
                state->clears50 = WrapInRange(state->clears50 + 1, 0, 2);
                break;
            case MiyoshiState::ROW_CLEARS100:
                state->clears100 = WrapInRange(state->clears100 + 1, 0, 2);
                break;
            case MiyoshiState::ROW_CLEARS150:
                state->clears150 = WrapInRange(state->clears150 + 1, 0, 2);
                break;
            case MiyoshiState::ROW_USED:
                state->used = state->used != 1;
                break;
            case MiyoshiState::ROW_GOLD:
                state->gold = state->gold != 1;
                break;
            case MiyoshiState::ROW_LOCATION_TEST:
                state->locTest = state->locTest != 1;
                break;
            case MiyoshiState::ROW_WINS:
                state->winsIndex = WrapInRange(state->winsIndex + 1, 0, 16);
                break;
            case MiyoshiState::ROW_MILEAGE:
                state->mileage = WrapInRange(state->mileage + 1, 0, 40);
                break;
            case MiyoshiState::ROW_ITEMS:
                state->allItems = state->allItems != 1;
                break;
            case MiyoshiState::ROW_EXIT: {
                int mileage;
                if (state->mileage <= 0) {
                    mileage = 0;
                } else {
                    mileage = state->mileage * 100 - 1;
                }
                g_playerData.Construct(state->character, state->clears50, state->clears100, state->clears150,
                                       state->used, state->gold, state->locTest, sMiyWins[state->winsIndex],
                                       mileage, state->allItems);
                card_save_trigger(0);
                state->status = MiyoshiState::STATUS_SAVE;
                break;
            }
            }
        }
    } else if (state->status == MiyoshiState::STATUS_SAVE) {
        if (CardSave_Tick() == 1) {
            state->status = MiyoshiState::STATUS_WRITE;
            card_rw_kick_state_machine();
        }
    } else if (state->status == MiyoshiState::STATUS_WRITE) {
        if (card_rw_state_machine() == 1) {
            state->status = MiyoshiState::STATUS_DONE;
        }
    }
    state->counter++;
    if (MiyoshiState_IsDone(state)) {
        return -4;
    }
    return -2;
}
static inline void Miyoshi_DrawMenu(DisplayContext *context) {
    MiyoshiState *state;
    int mileage;
    int y;

    state = g_miyoshiState;
    DrawText(context, 14, 24, 7, 1.0f, "CARD CREATE");
    DrawText(context, 28, 72, 7, 1.0f, "CHR           %s", sMiyChara[state->character]);
    DrawText(context, 28, 96, 7, 1.0f, "50CC CLEAR    %s", sMiyCC0[state->clears50]);
    DrawText(context, 28, 120, 7, 1.0f, "100CC CLEAR   %s", sMiyCC1[state->clears100]);
    DrawText(context, 28, 144, 7, 1.0f, "150CC CLEAR   %s", sMiyCC2[state->clears150]);
    DrawText(context, 28, 168, 7, 1.0f, "USED          %s", sMiyUsedNames[state->used != 0]);
    DrawText(context, 28, 192, 7, 1.0f, "GOLD          %s", sMiyGoldNames[state->gold != 0]);
    DrawText(context, 28, 216, 7, 1.0f, "LOCATION TEST %s", sMiyLocTestNames[state->locTest != 0]);
    DrawText(context, 28, 240, 7, 1.0f, "WINS          %d", sMiyWins[state->winsIndex]);
    if (state->mileage <= 0) {
        mileage = 0;
    } else {
        mileage = state->mileage * 100 - 1;
    }
    DrawText(context, 28, 264, 7, 1.0f, "MILAGE        %d", mileage);
    DrawText(context, 28, 288, 7, 1.0f, "NORMAL ITEM   %s", sMiyItemModeNames[state->allItems != 0]);
    DrawText(context, 28, 312, 7, 1.0f, "EXIT");
    if (state->selection == MiyoshiState::ROW_EXIT) {
        y = 312;
    } else {
        y = (state->selection + 3) * 24;
    }
    state->counter &= 31;
    if (state->counter < 24) {
        DrawText(context, 14, y, 7, 1.0f, "*");
    }
    Miyoshi_EnsureContext();
    DisplayContext_Flush(g_displayContext);
}
void clMiyoshi::Draw() {
    Miyoshi_EnsureContext();
    Miyoshi_DrawMenu(g_displayContext);
}
