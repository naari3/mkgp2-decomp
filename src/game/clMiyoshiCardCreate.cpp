extern "C" {
#include "game/types/PlayerData.h"
#include "game/types/size_t.h"
#include "game/types/DisplayContext.h"

/* .rodata 0x802EE028..0x802EE320 belongs to this file (pool_audit): Draw
 * addresses its menu strings from the section start (lbl_802EE028 + 0x220..).
 * The tables below are in the order their strings take in .rodata and
 * .sdata2 (parse order). */
extern void card_eject_init(), card_eject_state_machine(), card_send_cleaning_cmd_init(),
    card_cleaning_state_machine(), card_send_read_cmd_init_dup_unused(), card_read_state_machine(),
    Sci2Card_WriteTrackData_StartFlow(), Sci2Card_WriteTrackData_PollState();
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
struct MiyoshiCardCmd { void (*init)(); void (*poll)(); const char *name; };
struct MiyoshiCardCmd sMiyCardCmds[4] = {
    { card_eject_init, card_eject_state_machine, "eject" },
    { card_send_cleaning_cmd_init, card_cleaning_state_machine, "insert" },
    { card_send_read_cmd_init_dup_unused, card_read_state_machine, "read" },
    { Sci2Card_WriteTrackData_StartFlow, Sci2Card_WriteTrackData_PollState, "write" },
};
/* Only observed lifetime/layout: 4B mode, 44B state, 216B display context. */
} /* extern "C" */
void *operator new(size_t);
void operator delete(void *);
struct MiyoshiState;
extern "C" {
MiyoshiState *g_miyoshiState;
extern DisplayContext *g_displayContext;
void MemoryManager_TimedFree(void *);
}
struct MiyoshiState {
    int status, selection, counter, character, cc0, cc1, cc2;
    unsigned char flag0, flag1, flag2, reserved1f;
    int kart, points;
    unsigned char flag3;
    MiyoshiState() {
        character = 0;
        cc0 = 0;
        cc1 = 0;
        cc2 = 0;
        flag0 = 0;
        flag1 = 0;
        flag2 = 0;
        kart = 0;
        points = 0;
        selection = 0;
        flag3 = 0;
        status = 0;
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
void DrawText(void *, int, int, int, float, const char *, ...);
void DisplayContext_Flush(void *);
}
static inline void Miyoshi_EnsureContext() {
    if (g_displayContext == 0) {
        g_displayContext = new DisplayContext;
    }
}
struct MiyoshiInput {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual unsigned char IsTriggered(int mask);
};
extern "C" {
unsigned char CardSave_Tick();
struct InputManager;
struct InputManager *GetInputManager(void);
MiyoshiInput *InputMgr_GetPlayer(struct InputManager *, int);

int WrapInRange(int, int, int);
void card_rw_kick_state_machine();
unsigned char card_rw_state_machine();
void card_save_trigger(int);
extern PlayerData g_playerData;
}
extern "C" clMiyoshi *clMiyoshiCardCreate_Ctor() { return new clMiyoshi; }
clMiyoshi::~clMiyoshi() {
    MemoryManager_TimedFree(g_miyoshiState);
    g_miyoshiState = 0;
    /* Counterintuitive but authoritative: call when the pointer is NULL. */
    if (g_displayContext == 0) {
        delete g_displayContext;
        g_displayContext = 0;
    }
}
int clMiyoshi::Update() {
    MiyoshiInput *input = InputMgr_GetPlayer(GetInputManager(), 0);
    unsigned char decide = input->IsTriggered(1);
    unsigned char next = input->IsTriggered(0x80);
    MiyoshiState *state = g_miyoshiState;

    if (state->status == 0) {
        if (next == 1) {
            state->selection = WrapInRange(state->selection + 1, 0, 10);
        } else if (decide == 1) {
            switch (state->selection) {
            case 0:
                state->character = WrapInRange(state->character + 1, 0, 12);
                break;
            case 1:
                state->cc0 = WrapInRange(state->cc0 + 1, 0, 2);
                break;
            case 2:
                state->cc1 = WrapInRange(state->cc1 + 1, 0, 2);
                break;
            case 3:
                state->cc2 = WrapInRange(state->cc2 + 1, 0, 2);
                break;
            case 4:
                state->flag0 = state->flag0 != 1;
                break;
            case 5:
                state->flag1 = state->flag1 != 1;
                break;
            case 6:
                state->flag2 = state->flag2 != 1;
                break;
            case 7:
                state->kart = WrapInRange(state->kart + 1, 0, 16);
                break;
            case 8:
                state->points = WrapInRange(state->points + 1, 0, 40);
                break;
            case 9:
                state->flag3 = state->flag3 != 1;
                break;
            case 10: {
                int points;
                if (state->points <= 0) {
                    points = 0;
                } else {
                    points = state->points * 100 - 1;
                }
                g_playerData.Construct(state->character, state->cc0, state->cc1, state->cc2, state->flag0,
                                     state->flag1, state->flag2, sMiyWins[state->kart], points, state->flag3);
                card_save_trigger(0);
                state->status = 1;
                break;
            }
            }
        }
    } else if (state->status == 1) {
        if (CardSave_Tick() == 1) {
            state->status = 2;
            card_rw_kick_state_machine();
        }
    } else if (state->status == 2) {
        if (card_rw_state_machine() == 1) {
            state->status = 3;
        }
    }
    state->counter++;
    /* fakematch (hand): natural code is `return state->status == 3 ? -4 : -2;`.
     * Every plain form lets the peephole hoist `li r3, -2` above the compare;
     * the target keeps both `li` in their own blocks, which only the goto
     * form (or `#pragma peephole off`, 3 lines) reproduces.
     * Tried 12-23: `if (== 3) return -4; return -2;`, if/else, a result
     * variable and `if (!= 3) return -2; return -4;` are all 4 bytes short
     * (the hoist); `switch` forms are 4 bytes long. The unit as a whole is
     * not built without the peephole pass: with it off this function still
     * differs (`lwz r12, 0(r3)` for the target's forwarded `0(r31)`) and the
     * constructor wrapper and the destructor grow by 4 and 8 bytes.
     * Tried 12-24: the two values as enumerators of a result enum (the
     * conditional, if/return and an enum-typed result local) hoist the
     * `li r3, -2` the same way. */
    if (state->status != 3) {
        goto running;
    }
    return -4;
running:
    return -2;
}
static inline void Miyoshi_DrawMenu(DisplayContext *context) {
    MiyoshiState *state;
    int points;
    int y;

    state = g_miyoshiState;
    DrawText(context, 14, 24, 7, 1.0f, "CARD CREATE");
    DrawText(context, 28, 72, 7, 1.0f, "CHR           %s", sMiyChara[state->character]);
    DrawText(context, 28, 96, 7, 1.0f, "50CC CLEAR    %s", sMiyCC0[state->cc0]);
    DrawText(context, 28, 120, 7, 1.0f, "100CC CLEAR   %s", sMiyCC1[state->cc1]);
    DrawText(context, 28, 144, 7, 1.0f, "150CC CLEAR   %s", sMiyCC2[state->cc2]);
    DrawText(context, 28, 168, 7, 1.0f, "USED          %s", sMiyUsedNames[state->flag0 != 0]);
    DrawText(context, 28, 192, 7, 1.0f, "GOLD          %s", sMiyGoldNames[state->flag1 != 0]);
    DrawText(context, 28, 216, 7, 1.0f, "LOCATION TEST %s", sMiyLocTestNames[state->flag2 != 0]);
    DrawText(context, 28, 240, 7, 1.0f, "WINS          %d", sMiyWins[state->kart]);
    if (state->points <= 0) {
        points = 0;
    } else {
        points = state->points * 100 - 1;
    }
    DrawText(context, 28, 264, 7, 1.0f, "MILAGE        %d", points);
    DrawText(context, 28, 288, 7, 1.0f, "NORMAL ITEM   %s", sMiyItemModeNames[state->flag3 != 0]);
    DrawText(context, 28, 312, 7, 1.0f, "EXIT");
    if (state->selection == 10) {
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

