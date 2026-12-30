#ifndef GAME_CLCSSCENEACCOLADETA_TYPES_H
#define GAME_CLCSSCENEACCOLADETA_TYPES_H

#include "game/Debug.h"
#include "sysdolphin/baselib/state.h"
#include "game/clCSSceneCreators.h"
#include "game/CourseUiTables.h"
#include "game/CoinMilage.h"
#include "game/PlayerData.h"
#include "game/TitleDisplay.h"
#include "game/misc3d/Backup_Region.h"
#include "game/bitread/TaPassword.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/Rumble.h"
#include "game/misc3d/Draw2D.h"
#include "game/types/operator_new.h"
#include "game/types/ResCtrl.h"
#include "game/sprite/Sprite.h"
#include "game/types/TextManager.h"
#include "game/TextRenderer_Draw.h"
#include "game/types/TextRow.h"
#include "game/types/SpritePairOwner.h"
#include "game/CreditHud.h"
#include "game/types/clCSPartsInerface.h"
#include "game/types/clCSPartsResultTimeNum.h"
#include "game/types/clCSPartsTARanking.h"
#include "game/types/clSceneInterface.h"
#include "game/types/clTimerDisp.h"
#include "game/types/ChoicePanel.h"
#include "game/types/RoundResult.h"
#include "game/clFlowItem.h"
#include "game/types/FlashFx.h"
#include "game/RaceClock.h"
#include "game/clGame.h"
#include "game/BootDispatcher.h"
#include "game/GetLangText.h"
#include "game/types/SpriteBox.h"
#include "game/types/ReverseMark.h"
#include "game/types/clMenuNode.h"

#include <vector>
#include <memory>
#include "game/types/clCSSceneGetTitle.h"
#include "game/types/TaEntry.h"
#include "game/flowcard/menu_input.hpp"
#include "game/flowcard/name_entry.hpp"
#include "game/Backup.h"
#include "game/resultscene/resultscene_nm1.h"

/* 0x8021BC44..0x8021ED88: time attack result scene clCSSceneAccoladeTA (vtable
 * 0x804EDD98, base __vt__16clSceneInterface). Shows the lap time and rank, lets
 * a new record enter its name, then offers the coin continue panel.
 *
 *  */

/* 0x230-byte text manager. */

struct SpriteBox;

/* The result-screen title scene (resultscene_nm1.cpp), reached through
 * dynamic_cast from the scene factory's current scene. */

struct NameEntry;

/* The time attack record, laid out like PlayerData raceTime..kart. */
struct TaRun {
    int time;
    unsigned char cup;
    bool longRound;
    bool reverse;
    int cc;
    int chara;
    int kart;
    void Set(int kart_, int chara_, int cc_, bool reverse_, bool longRound_, int cup_, int time_) { time = time_; cup = cup_; longRound = longRound_; reverse = reverse_; cc = cc_; chara = chara_; kart = kart_; }
};

/* A player name as the name entry builds it (TaEntry::name). */
struct RecName {
    unsigned short c[6];
};

struct TitleDisplay;

extern "C" {
extern TaRun g_taRaceRecord;

}

static inline void SetCourseAnim(Sprite *s, int key, int idx) {
    s->SetAnimParam(key, Course_GetBgImage(g_cupId, g_roundIndex, idx));
}

/* NameEntry's sprite owner. */
typedef std::auto_ptr<Sprite> OwnedSprite;

/* RecordBanner::state */
enum RecordBannerState { RECORDBANNER_OPENING, RECORDBANNER_SHOWN, RECORDBANNER_CLOSING, RECORDBANNER_CLOSED };

/* "New record" banner with two text rows (0x70C bytes). */
struct RecordBanner {
    TextManager text[3];
    TextRow rows[2];
    std::auto_ptr<Sprite> flash;
    SpriteBox *glow;
    SpriteBox *label;
    SpriteBox *back;
    int state;
    int timer;
    unsigned char done;
    RecordBanner();
    ~RecordBanner() {
        if (glow != 0) {
            delete glow;
            glow = 0;
        }
        if (label != 0) {
            delete label;
            label = 0;
        }
        if (back != 0) {
            delete back;
            back = 0;
        }
    }
    void Update();
    void Draw() {
        if (state == 0 || state == 2) {
            flash->Draw();
        }
        rows[0].Draw();
        rows[1].Draw();
    }
};

typedef nsMenuUtil::clMenuNode FadeObj;
typedef nsMenuUtil::clStringNode TextNode;

/* Coin continue panel (0x1C bytes): shows the run's password under the
 * LANG_SAVE_PASSWORD text with a two-way choice. Choice 0 stores the run in
 * the player data, choice 1 clears the password; when the 20 seconds run
 * out, choice 1 is taken. */
struct CoinContinue {
    enum State {
        STATE_OPENING = 0, /* until the yes/no panel is open */
        STATE_CHOOSING = 1,
        STATE_CLOSING = 2, /* until the panel is closed; then the texts fade */
        STATE_DONE = 3
    };
    int state;
    float timer;
    std::auto_ptr<ChoicePanel> detail;
    std::auto_ptr<SpritePairOwner> prompt;
    std::vector<FadeObj *> objs;
    CoinContinue();
    ~CoinContinue();
    void Draw();
    void Update();
    void Select();
};

struct clCSSceneAccoladeTA : clSceneInterface {
    /* state: Update's steps; Draw shows the title, coin and record windows
     * over their IN..OUT ranges. */
    enum State {
        STATE_FADE_IN = 0,
        STATE_RESULT_IN = 1,
        STATE_RESULT = 2,          /* until a press or the time runs out */
        STATE_RESULT_OUT = 3,
        STATE_BANNER_IN = 4,       /* new record: RecordBanner */
        STATE_BANNER = 5,
        STATE_BANNER_OUT = 6,
        STATE_NAME_ENTRY_START = 7,
        STATE_NAME_ENTRY = 8,      /* NameEntry, into the record table */
        STATE_NAME_ENTERED = 9,
        STATE_RECORD_IN = 10,      /* the record table */
        STATE_RECORD = 11,
        STATE_RECORD_OUT = 12,
        STATE_FADE_OUT = 13,
        STATE_COURSE_RESET = 14,
        STATE_REVEAL = 15,
        STATE_TITLE_IN = 16,       /* a new title */
        STATE_TITLE = 17,
        STATE_TITLE_OUT = 18,
        STATE_COIN_IN = 19,        /* CoinContinue with the password */
        STATE_COIN = 20,
        STATE_COIN_OUT = 21,
        STATE_FINISH = 22,
        STATE_DONE = 23
    };
    int state;
    float timer;
    /* x10 and x14 are read (both in DrawResult, x10 for a discarded value) but nothing
     * writes them; unused18 is only cleared by the constructor. */
    float x10;
    float x14;
    unsigned char unused18;
    unsigned char cardInReader;
    int rank;
    unsigned char showBanner;
    float time;
    float best;
    float fade;
    CreditHud *credit;
    clCSPartsResultTimeNum *digits[9];
    clCSPartsTARanking *record;
    RecordBanner *banner;
    clCSSceneGetTitle *title;
    CoinContinue *coin;
    RecName name;
    NameEntry *entry;
    std::auto_ptr<SpritePairOwner> prompt;
    std::auto_ptr<Sprite> course;
    std::auto_ptr<ReverseMark> reverseMark;
    clCSSceneAccoladeTA();
    ~clCSSceneAccoladeTA();
    void Destroy();
    void Update();
    void Draw();
    void DrawResult(float alpha);
    void MakeDigits(int &res);
};

#endif
