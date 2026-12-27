#ifndef GAME_CLCSSCENEACCOLADETA_TYPES_H
#define GAME_CLCSSCENEACCOLADETA_TYPES_H
#include "game/ItemDisplay.h"

#include "game/misc3d/Backup_Region.h"

#include "game/bitread/TaPassword.h"

#include "game/miyazakishare/DListUtil.h"
#include "game/ChoicePanel.h"

#include "game/sprite/Sprite.h"

#include "game/Rumble.h"

#include "game/misc3d/Draw2D.h"
#include <vector>
#include "game/types/size_t.h"
#include "game/singleton.h"
#include "game/types/PlayerData.h"

/*
 * 0x8021BC44..0x8021ED88: time attack result scene clCSSceneAccoladeTA (vtable 0x804EDD98,
 * base __vt__16clSceneInterface). Shows the lap time and rank, lets a new record enter
 * its name, then offers the coin continue panel.
 *
 */

extern "C++" {
void *operator new(size_t size);
void operator delete(void *p) throw();
}

#include "game/types/InputState.h"

#include "game/types/ResCtrl.h"

/* 0x30-byte animated sprite (dtor Sprite_Destroy). */
#include "game/types/Sprite.h"

template <class T> struct Own {
    T *p;
    Own(T *q) : p(q) {}
    ~Own() throw() { delete p; }
    T *get() const throw() { return p; }
    T *operator->() const throw() { return p; }
};

#include "game/types/PtrVec.h"

#include "game/types/TextSprite.h"

/* 0x230-byte text manager (ctor __ct__11TextManagerFv, dtor TextManager_Dtor). */
#define TEXTMANAGER_EXTERN_DTOR
#include "game/types/TextManager.h"
#include "game/TexMgr.h"

/* Row of text sprites (ctor TextRow_ctor, dtor __dt__7TextRowFv). */
struct TextRow {
    PtrVec<TextSprite *> sprites;
    int layer;
    int align;
    int visible;
    unsigned char alpha;
    float x;
    float y;
    float sx;
    float sy;
    unsigned char dirty;
    TextRow();
    ~TextRow();
    void SetPos(float px, float py) {
        dirty = 1;
        x = px;
        y = py;
    }
    void SetVisible(int v) {
        dirty = 1;
        visible = v;
    }
    void SetLayer(int l) {
        dirty = 1;
        layer = l;
    }
};

struct SpriteBox;

#include "game/types/SpritePairOwner.h"

#include "game/CreditHud.h"

#define CLCSPARTS_EXTERN_DTOR
#include "game/types/clCSPartsInerface.h"

#include "game/types/clCSPartsResultTimeNum.h"

#include "game/types/clCSPartsTARanking.h"

#include "game/types/clSceneInterface.h"

/* The result-screen title scene (resultscene_nm1.cpp), reached through
 * dynamic_cast from the scene factory's current scene. */
#include "game/types/clCSSceneGetTitle.h"

#include "game/types/clTimerDisp.h"

#include "game/types/ChoicePanel.h"

struct DetailHolder {
    ChoicePanel *p;
    DetailHolder(ChoicePanel *q) : p(q) {}
#ifdef CHOICEPANEL_INLINE
    ~DetailHolder() { delete p; }
#else
    ~DetailHolder();
#endif
};


struct NameEntry;

/* The time attack record, laid out like PlayerData raceTime..kart. */
struct TaEntry {
    int time;
    unsigned char cup;
    bool longRound;
    bool reverse;
    int cc;
    int chara;
    int kart;
    void Set(int k, int ch, int c, bool rev, bool lng, int cu, int t) { time = t; cup = cu; longRound = lng; reverse = rev; cc = c; chara = ch; kart = k; }
};


struct RecName {
    unsigned short c[6];
};

#include "game/types/RoundResult.h"

struct ItemDisplay;

extern "C" {
#include "game/MenuInput.h"
extern TaEntry g_taRaceRecord;
#include "game/clFlowItem.h"
#include "game/types/FlashFx.h"
extern float g_totalRaceTime;
#include "game/clGame.h"
#include "game/BootDispatcher.h"
void DebugPrintf(const char *fmt, ...);
void HSD_StateInvalidate(int state);
#include "game/SpriteHandle.h"
unsigned char SpriteHandle_DrawOnce(ResCtrl *r, int layer);
void ResCtrl_Clear(ResCtrl *r);
clSceneInterface *clCSSceneGetTitle_Create(void);
void ChoicePanel_Update(ChoicePanel *p, int dir, bool confirm);
short Course_GetPreviewAnimId(int cup, int round, int second);
float Course_GetRecordCursorX(int cup, int lng);
void TexMgr_SetTextureW(TextSprite *t, const unsigned short *s, ...);
void TexMgr_Apply(void *mgr);



void TextRow_SetAlpha(TextRow *row, int alpha);
void TextRow_Layout(TextRow *row);
void TextRow_AddText(TextRow *row, const char *text, unsigned char r, unsigned char g, unsigned char b, float spacing);
void TextRow_Draw(TextRow *row);
void SpritePairOwner_Tick(SpritePairOwner *p);
void SpritePairOwner_Reset(SpritePairOwner *p);
const char *GetTextureByIdAndLang(unsigned int id, int lang);
int GetEarnedCoins(void);
int GetCoinMilage(PlayerData *pd);
int TaRecord_GetLastInsertedRank(void);
float TaRecord_GetTime_Current(int idx);
RecName *TaRecord_GetEntry_Current(int rank);
unsigned char has_title_changed(void);
float Saturate_Double(float x, float lo, float hi);
}

static inline void SetCourseAnim(Sprite *s, int key, int idx) {
    s->SetAnimParam(key, Course_GetPreviewAnimId(g_cupId, g_roundIndex, idx));
}

static inline int IsReverse() {
    return g_reverseRoundFlag == 1;
}

#include "game/flowcard/menu_input.hpp"

/* NameEntry's sprite owner. clFlowCard.cpp uses std::auto_ptr<Sprite>; here
 * the inlined ~NameEntry needs Own<Sprite>: with auto_ptr the destructor's
 * extab gets one more exception-spec region (+0xc) than the target. */
typedef Own<Sprite> OwnedSprite;

#include "game/types/SpriteBox.h"

/* "New record" banner with two text rows (0x70C bytes). */
struct RecordBanner {
    TextManager text[3];
    TextRow rows[2];
    Own<Sprite> flash;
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
            flash.p->Draw();
        }
        TextRow_Draw(&rows[0]);
        TextRow_Draw(&rows[1]);
    }
};

struct Blink {
    Sprite *spr;
    unsigned char active;
    unsigned char closing;
    int t;
    Blink() : active(0), closing(0), t(0) { spr = new Sprite(0x9E, 1, 394.0f, 394.0f, 1.0f, 1.0f, 0.0f, 0.0f); }
    ~Blink() { delete spr; }
    void Open() {
        if (active == 1 && closing == 0) {
            return;
        }
        active = 1;
        closing = 0;
        t = 0;
    }
    void Close() {
        if (active == 0 || closing == 1) {
            return;
        }
        closing = 1;
        t = 0;
    }
};

#include "game/types/FadeTrack.h"

/* The menu rows are nsMenuUtil::clMenuNode (keyed in game/clCSPartsTARanking.cpp). */
#define MENUNODE_FRAME_DT 0.0165f
#include "game/types/clMenuNode.h"
inline nsMenuUtil::clMenuNode::~clMenuNode() { delete sprite; }
typedef nsMenuUtil::clMenuNode FadeObj;
#define NSMENUUTIL_SPRITENODE_INLINE_DTOR
#include "game/types/nsMenuUtilNodes.h"
#define NSMENUUTIL_STRINGNODE_INLINE
#include "game/types/nsMenuUtilStringNode.h"
typedef nsMenuUtil::clStringNode TextNode;
#include "game/flowcard/name_entry.hpp"


/* Coin continue panel (0x1C bytes). */
struct CoinContinue {
    int state;
    float timer;
    DetailHolder detail;
    Own<SpritePairOwner> prompt;
    std::vector<FadeObj *> objs;
    CoinContinue();
    ~CoinContinue();
    void Draw();
    void Update();
    void Select();
};

#include "game/ColorPack.h"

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
     * writes them; x18 is only cleared by the constructor. */
    float x10;
    float x14;
    unsigned char x18;
    unsigned char noRecord;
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
    Own<SpritePairOwner> prompt;
    Own<Sprite> course;
    Own<Blink> blink;
    clCSSceneAccoladeTA();
    ~clCSSceneAccoladeTA();
    void Destroy();
    void Update();
    void Draw();
    void DrawResult(float alpha);
};


#endif
