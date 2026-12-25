/*
 * 0x8016504C..0x80167310: clCSSceneTest, the debug test scene, and its five
 * pages clCSPartsTest (model viewer), clCSPartsRankTest (title names),
 * clCSPartsGetItemTest (item placement editor), clCSPartsTitleTest (title
 * preview) and clCSPartsSpriteTest (sprite/sound id viewer).
 *
 * One TU (was misc3d/fn_8016504C.cpp, misc3d/fn_801652F0.cpp and
 * Scene_80165454.cpp .. Scene_801670FC.cpp, the first function of
 * Sound_8016730C.cpp and the autodata they read), compiled with
 * -inline deferred: the scene's members are in reverse address order. The
 * page classes are written entirely inside their class bodies, so they have
 * no key function: each page's vtable is emitted when the scene constructor
 * first takes its address, and its inline members right after it, which
 * gives the original's name/vtable/code interleaving one page at a time
 * (docs/notes/rtti_classes.md, "the test-mode scene").
 */
#include "game/misc3d/Draw2D.h"
#include "game/KartPreview.h"
#include "game/GameIds.h"
#include "game/TestMenuPage.h"
#include "game/types/PlayerData.h"
#include "game/types/size_t.h"

#include "game/types/operator_new.h"
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */

extern "C" {
#include "game/MemoryManager_Alloc.h"
#include "game/Debug.h"
class clRankLog;
#include "game/singleton/RankLog.h"
/* Backup.cpp takes the four entries as unsigned char; with that prototype
 * this call would truncate g_characterId, which the target does not. */
void TaRecord_InsertResult(unsigned short *name, int, int, int, int, float);
#include "game/PlayerData_AllCupsCleared3rd.h"
#include "game/clGame.h"
/* sysdolphin state functions: no header in include/ declares them */
void HSD_StateInvalidate(int state);
char *get_title_name(clRankLog *, int, unsigned char, int, int);
/* SDK and C library prototypes; see the note above */
void GXDrawDone();
void PreviewModel_ClearLists();
#include "game/ItemTables.h"
#include "game/types/ItemClassColor.h"
/* CourseTables.h functions; that header is not included because it declares
 * Item_GetDisplayXform on ShowXform, and this file copies those records as
 * ParamEntry words (below). */
struct ItemClassColor *ItemClass_GetColor(int);
char *Chara_GetName(int, int);
int Cup_GetModelResource(int, int);
}
struct clCSModel;

#include "game/speed_curves.h"

#define CLSCENEINTERFACE_WEAK_TABLE
#include "game/types/clSceneInterface.h"

#include "game/types/clYTaskInterface.h"

/* The menu parts the scene shows for scene numbers 0..2 and 11 (their own
 * units), and the model page's parts. */
#define CLCSPARTS_INLINE_SLOTS
#include "game/types/clCSPartsInerface.h"
#include "game/types/clCSResultGP.h"
#include "game/types/clCSResultTA.h"
#include "game/types/clCSResultChallenge.h"
#include "game/types/clCSPartsChallenge.h"
#include "game/types/clCSPartsYNWindow.h"
#include "game/types/clCSPartsMsgWindow.h"
#include "game/types/clCSPartsTARanking.h"

#include "game/types/clCSModel.h"
#include "game/SpriteHandle.h"
struct ParamValues { float v[7]; };
struct ParamPair {
    int a, b;
};
struct ParamEntry {
    ParamPair first;
    int c;
    ParamPair second;
    int f;
    float g;
};
extern "C" ParamEntry *Item_GetDisplayXform(int);

#include "game/types/HudPart.h"
#include "game/TitleNameHudUpdate.h"

/* Sprite/sound id viewer (scene 3). */
class clCSPartsSpriteTest : public clCTaskInterface {
public:
    unsigned char quit;
    int layer; /* sprite layer the test screens draw to */
    int soundId;
    int repeat;
    clCSPartsSpriteTest() : clCTaskInterface(0) { quit = 0; layer = 0; soundId = 0x32e; repeat = 0; SpriteHandle_ResetAll(); }
    virtual void Finish() { delete this; }
    virtual ~clCSPartsSpriteTest() { SpriteHandle_ResetAll(); }
    virtual void Update() {
        if (quit == 1) { finishState = 1; return; }
        if (InputMgr_GetPlayer(GetInputManager(), 0)->GetAccelerator() > 0.7f) {
            if (repeat < 0) repeat = 0;
            else if (++repeat > 20) repeat = 18;
        } else if (InputMgr_GetPlayer(GetInputManager(), 0)->GetBrake() > 0.7f) {
            if (repeat > 0) repeat = 0;
            else if (--repeat < -20) repeat = -18;
        } else repeat = 0;
        int step = 0;
        if (repeat == 1 || repeat == 20) {
            if (InputMgr_GetPlayer(GetInputManager(), 0)->IsHeld(0x2000)) step = 10;
            else step = 1;
        }
        if (repeat == -1 || repeat == -20) {
            if (InputMgr_GetPlayer(GetInputManager(), 0)->IsHeld(0x2000)) step = -10;
            else step = -1;
        }
        int old = soundId;
        soundId += step;
        if (soundId <= -1) soundId = 0x2aff;
        if (soundId >= 0x2b00) soundId = 0;
        if (old != soundId) ReleaseResource(old);
        Draw2D_Sprite(layer, 320.0f, 240.0f, soundId, 0);
        Draw2D_TextF0(layer, 20.0f, 20.0f, "スプライトID %04d", soundId);
    }
    virtual void Draw() {}
};

/* Title preview: character, title and variant (scene 4). */
class clCSPartsTitleTest : public clCTaskInterface {
public:
    int layer; /* sprite layer the test screens draw to */
    int cursor;
    int repeat;
    int character;
    int title;
    int variant;
    HudPart *preview;
    clCSPartsTitleTest() : clCTaskInterface(0) {
        layer = 0; cursor = 0; repeat = 0; character = CHARA_MARIO; title = 0; variant = 0; preview = 0;
        SpriteHandle_ResetAll();
        clTitleDisp2_Load();
    }
    virtual void Finish() { delete this; }
    virtual ~clCSPartsTitleTest() { clTitleDisp2_Unload(); SpriteHandle_ResetAll(); }
    virtual void Update() {
        if (InputMgr_GetPlayer(GetInputManager(), 0)->GetAccelerator() > 0.7f) {
            if (repeat < 0) repeat = 0;
            else if (++repeat > 20) repeat = 18;
        } else if (InputMgr_GetPlayer(GetInputManager(), 0)->GetBrake() > 0.7f) {
            if (repeat > 0) repeat = 0;
            else if (--repeat < -20) repeat = -18;
        } else repeat = 0;
        unsigned char changed = 0;
        int step = 0;
        if (InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(1)) {
            ++cursor;
            if (cursor > 2) cursor = 0;
        } else if (InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(2)) {
            --cursor;
            if (cursor < 0) cursor = 2;
        } else if (repeat == 1) step = 1;
        else if (repeat == -1) step = -1;
        if (step != 0) {
            changed = 1;
            switch (cursor) {
            case 0:
                character += step;
                if (character < 0) character = CHARA_BLINKY;
                if (character > CHARA_BLINKY) character = CHARA_MARIO;
                break;
            case 1:
                title += step;
                variant = 0;
                if (title < 0) title = 204;
                if (title > 204) title = 0;
                break;
            case 2:
                variant += step;
                if (variant < 0) variant = 15;
                if (variant > 15) variant = 0;
                break;
            }
        }
        Draw2D_TextF1(layer, 20.0f, 24.0f * cursor + 140.0f, "＞");
        Draw2D_TextF1(layer, 40.0f, 140.0f, "ＣＨＡＲＡ ： %s", Chara_GetName(character, -1));
        Draw2D_TextF1(layer, 40.0f, 164.0f, "ＴＩＴＬＥ ： %d", title);
        Draw2D_TextF1(layer, 40.0f, 188.0f, "ＰＡＲＡＭ ： %d", variant);
        clRankLog *db;
        if ((db = g_rankLog) == 0) db = 0;
        if (db) {
            char *name = get_title_name(db, title, variant, character, 0);
            Draw2D_TextF1(layer, 40.0f, 236.0f, "称号「 %s 」", name);
        }
        if (changed) {
            if (preview) {
                delete preview;
                preview = 0;
            }
        }
        if (!preview) {
            g_playerData.variant = character;
            g_playerData.title = title;
            g_playerData.titleParam = variant;
            preview = clTitleDisp2_Create(layer);
            if (!preview) return;
        }
        preview->Update();
    }
    virtual void Draw() {
        if (preview) {
            preview->Draw();
        }
    }
};

/* Item placement editor: translation, rotation and scale of each item model
 * (scene 5); prints the edited table when it closes. */
class clCSPartsGetItemTest : public clCTaskInterface {
public:
    unsigned char quit;
    int layer; /* sprite layer the test screens draw to */
    int item;
    clCSModel *model;
    int repeat;
    int cursor;
    int editRepeat;
    ParamEntry *table;
    clCSPartsGetItemTest() : clCTaskInterface(0) {
        PreviewModel_InitLists();
        quit = 0; layer = 0; item = 1; model = 0;
        table = (ParamEntry *)AllocArray(0x1e4c);
        cursor = 0; editRepeat = 0;
        for (int i = 0; i < 277; i++) table[i] = *Item_GetDisplayXform(i);
    }
    virtual void Finish() { delete this; }
    virtual ~clCSPartsGetItemTest() {
        PreviewModel_FreeLists();
        if (model) {
            delete model;
        }
        DebugPrintf("static const stCSItemData CSData_ItemData[ SI_END ] = {\n");
        for (int i = 0; i < 0x115; i++) {
            ParamValues *e = (ParamValues *)&table[i];
            DebugPrintf("  ITEM_DATA( %ff,%ff,%ff, %ff,%ff,%ff, %ff ),\n", e->v[0], e->v[1], e->v[2], e->v[3], e->v[4], e->v[5], e->v[6]);
        }
        DebugPrintf("};\n");
        MemoryManager_Free(table);
    }
    virtual void Update() {
        ParamValues *p;
        int next;
        int tier;
        int overlay;
        int icon8;
        int iconC;
        ItemClassColor *params;
        if (quit == 1) { finishState = 1; return; }
        if (InputMgr_GetPlayer(GetInputManager(), 0)->GetAccelerator() > 0.7f) {
            if (repeat < 0) repeat = 0;
            else if (++repeat > 20) repeat = 18;
        } else if (InputMgr_GetPlayer(GetInputManager(), 0)->GetBrake() > 0.7f) {
            if (repeat > 0) repeat = 0;
            else if (--repeat < -20) repeat = -18;
        } else repeat = 0;
        if (InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x400)) {
            if (++cursor >= 7) cursor = 0;
            editRepeat = 0;
        } else {
            float axis = InputMgr_GetPlayer(GetInputManager(), 0)->GetSteering();
            if (axis > 0.2f) {
                if (editRepeat < 0) editRepeat = 0;
                else if (++editRepeat > 20) editRepeat = 18;
            } else if (axis < -0.2f) {
                if (editRepeat > 0) editRepeat = 0;
                else if (--editRepeat < -20) editRepeat = -18;
            } else editRepeat = 0;
        }
        next = item;
        if (repeat == 1) next = item + 1;
        else if (repeat == -1) next = item - 1;
        if (next != item) {
            GXDrawDone();
            PreviewModel_ClearLists();
            if (model) { delete model; model = 0; }
            if (next >= 0x115) item = 1;
            else if (next <= 0) item = 0x114;
            else item = next;
        }
        p = (ParamValues *)&table[item];
        float step = 0.05f;
        if (InputMgr_GetPlayer(GetInputManager(), 0)->IsHeld(0x2000)) step = 1.0f;
        if (editRepeat == 1 || editRepeat == 20) {
            switch (cursor) {
            case 0: p->v[0] += step; break;
            case 1: p->v[1] += step; break;
            case 2: p->v[2] += step; break;
            case 3: p->v[3] += step; break;
            case 4: p->v[4] += step; break;
            case 5: p->v[5] += step; break;
            case 6: p->v[6] += step; break;
            }
        }
        if (editRepeat == -1 || editRepeat == -20) {
            switch (cursor) {
            case 0: p->v[0] -= step; break;
            case 1: p->v[1] -= step; break;
            case 2: p->v[2] -= step; break;
            case 3: p->v[3] -= step; break;
            case 4: p->v[4] -= step; break;
            case 5: p->v[5] -= step; break;
            case 6: p->v[6] -= step; break;
            }
        }
        if (p->v[3] < 0.0f) p->v[3] += 360.0f;
        if (p->v[3] >= 360.0f) p->v[3] -= 360.0f;
        if (p->v[4] < 0.0f) p->v[4] += 360.0f;
        if (p->v[4] >= 360.0f) p->v[4] -= 360.0f;
        if (p->v[5] < 0.0f) p->v[5] += 360.0f;
        if (p->v[5] >= 360.0f) p->v[5] -= 360.0f;
        if (!model) {
            model = new clCSModel(ItemRes_LookupByKey_Thunk(item), 1);
            model->SetScreenScale(0.0f, 1.0f);
        }
        if (model) {
            model->SetScreenPos(114.0f, 358.0f);
            model->SetPos(0.02f * p->v[0], 0.02f * p->v[1], 0.02f * p->v[2]);
            model->SetRotation(0.017453292f * p->v[3], 0.017453292f * p->v[4], 0.017453292f * p->v[5]);
            float scale = 0.02f * p->v[6];
            model->SetScale(scale, scale, scale);
            Draw2D_TextF1(layer, 70.0f, 24.0f * (cursor + 1) + 50.0f, ">");
            Draw2D_TextF1(layer, 100.0f, 50.0f, "アイテムＮＯ %03d", item);
            Draw2D_TextF1(layer, 100.0f, 74.0f, "ＴＸ：%f", p->v[0]);
            Draw2D_TextF1(layer, 100.0f, 98.0f, "ＴＹ：%f", p->v[1]);
            Draw2D_TextF1(layer, 100.0f, 122.0f, "ＴＺ：%f", p->v[2]);
            Draw2D_TextF1(layer, 100.0f, 146.0f, "ＲＸ：%f", p->v[3]);
            Draw2D_TextF1(layer, 100.0f, 170.0f, "ＲＹ：%f", p->v[4]);
            Draw2D_TextF1(layer, 100.0f, 194.0f, "ＲＺ：%f", p->v[5]);
            Draw2D_TextF1(layer, 100.0f, 218.0f, "Ｓ　：%f", p->v[6]);
            tier = Item_GetTier(item);
            overlay = Item_GetOverlayIcon(item);
            if (tier < 0) icon8 = -1;
            else icon8 = tier + 0x503;
            iconC = overlay < 0 ? -1 : overlay + 0x4f3;
            params = ItemClass_GetColor(tier);
            Draw2D_SpriteScaledRGBA(layer, 320.0f, 373.0f, 1.1f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0x8c7, 0);
            Draw2D_SpriteRGBA(layer, 114.0f, 373.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0x8c9, 0);
            int icon = Cup_GetModelResource(g_cupId, 0);
            Draw2D_SpriteRGBA(layer + 1, 114.0f, 418.0f, 1.0f, 1.0f, 1.0f, 1.0f, icon, 0);
            Draw2D_SpriteRGBA(layer, 313.0f, 389.0f, 1.0f, 1.0f, 1.0f, 1.0f, icon8, 0);
            Draw2D_SpriteRGBA(layer, 313.0f, 389.0f, 1.0f, 1.0f, 1.0f, 1.0f, iconC, 0);
            icon = Item_GetIconSprite(item, 0);
            Draw2D_SpriteRGBA(layer, 377.0f, 395.0f, 1.0f, 1.0f, 1.0f, 1.0f, icon, 0);
            Draw2D_TextF1RGBA(layer, 206.0f, 319.0f, 1.0f, 1.0f, 1.0f, 1.0f, "新しいアイテムを獲得しました！！");
            if (params) {
                const char *name = Item_GetLocalizedName(item);
                Draw2D_TextF1ScaledRGBA(layer, 224.0f, 362.0f, 0.66f, 0.66f, params->r, params->g, params->b, params->a, name);
            }
            Draw2D_TextF0RGBA(layer, 416.0f, 362.0f, 1.0f, 1.0f, 1.0f, 1.0f, Item_GetLocalizedVariantText(item, 0));
            Draw2D_TextF0RGBA(layer, 416.0f, 382.0f, 1.0f, 1.0f, 1.0f, 1.0f, Item_GetLocalizedVariantText(item, 1));
            Draw2D_TextF0RGBA(layer, 416.0f, 402.0f, 1.0f, 1.0f, 1.0f, 1.0f, Item_GetLocalizedVariantText(item, 2));
            model->SetAlpha(1.0f);
            PreviewModel_Queue(model, 0);
        }
    }
    virtual void Draw() {}
};

/* Title names one by one (scene 6). */
class clCSPartsRankTest : public clCTaskInterface {
public:
    unsigned char quit;
    int layer; /* sprite layer the test screens draw to */
    int titleId;
    int variant;
    int repeat;
    clCSPartsRankTest() : clCTaskInterface(0) { quit = 0; layer = 0; titleId = 0; variant = 0; repeat = 0; SpriteHandle_ResetAll(); }
    virtual void Finish() { delete this; }
    virtual ~clCSPartsRankTest() { SpriteHandle_ResetAll(); }
    virtual void Update() {
        clRankLog *db;

        if (quit == 1) {
            finishState = 1;
            return;
        }
        if (InputMgr_GetPlayer(GetInputManager(), 0)->GetAccelerator() > 0.7f) {
            if (repeat < 0) {
                repeat = 0;
            } else {
                if (++repeat > 20) {
                    repeat = 18;
                }
            }
        } else if (InputMgr_GetPlayer(GetInputManager(), 0)->GetBrake() > 0.7f) {
            if (repeat > 0) {
                repeat = 0;
            } else {
                if (--repeat < -20) {
                    repeat = -18;
                }
            }
        } else {
            repeat = 0;
        }
        if (repeat == 1 || repeat == 20) {
            if (InputMgr_GetPlayer(GetInputManager(), 0)->IsHeld(0x2000)) {
                titleId += 10;
            } else {
                titleId += 1;
            }
        }
        if (repeat == -1 || repeat == -20) {
            if (InputMgr_GetPlayer(GetInputManager(), 0)->IsHeld(0x2000)) {
                titleId -= 10;
            } else {
                titleId -= 1;
            }
        }
        if (titleId < 0) {
            titleId = 255;
        }
        if (titleId > 255) {
            titleId = 0;
        }
        if ((db = g_rankLog) == 0) {
            db = 0;
        }
        if (db) {
            Draw2D_TextF1(layer, 20.0f, 20.0f, get_title_name(db, titleId, variant, 0, 0));
        }
    }
    virtual void Draw() {}
};

/* Model viewer (scenes 7..10). */
class clCSPartsTest : public clCTaskInterface {
public:
    int type;
    clCSPartsInerface *model;
    clCSPartsTest(int t) : clCTaskInterface(0) {
        type = t; model = 0;
        switch (t) {
        case 0: model = new clCSPartsChallenge; break;
        case 1: model = new clCSPartsYNWindow(0); break;
        case 2: model = new clCSPartsMsgWindow; break;
        case 3:
            model = new clCSPartsTARanking(1, 0, 0);
            model->Start();
            break;
        }
        if (!model) finishState = 1;
    }
    virtual void Finish() { delete this; }
    virtual ~clCSPartsTest() {
        if (model) {
            delete model;
        }
    }
    virtual void Update() {
        if (model) {
            model->Update();
            model->Draw();
            if (model->finished) {
                finishState = 1;
            }
        }
    }
    virtual void Draw() {
        model->Render();
    }
};

class clCSSceneTest : public clSceneInterface {
public:
    /* kind: the test scene's id (the debug menu's selection), named after
     * the panel it shows. */
    enum Kind {
        KIND_RESULT_GP = 0,
        KIND_RESULT_TA = 1,       /* inserts a time record first */
        KIND_RESULT_CHALLENGE = 2, /* value != 0: set the cup ranks instead */
        KIND_SPRITE = 3,
        KIND_TITLE = 4,
        KIND_GET_ITEM = 5,
        KIND_RANK = 6,
        KIND_PARTS_0 = 7,         /* clCSPartsTest(0) on course value + 1 */
        KIND_PARTS_1 = 8,
        KIND_PARTS_2 = 9,
        KIND_PARTS_3 = 10,
        KIND_RESULT_TA_REPEAT = 11 /* the TA result again each time it closes */
    };
    unsigned char active;
    unsigned int kind;
    clCTaskInterface *panel;
    clCSSceneTest(unsigned int id, unsigned int value);
    virtual ~clCSSceneTest();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
};

extern "C" clCSSceneTest *clCSSceneTest_Create(unsigned int id, unsigned int value) {
    return new clCSSceneTest(id, value);
}

void clCSSceneTest::Destroy() {
    delete this;
}

clCSSceneTest::clCSSceneTest(unsigned int id, unsigned int value) {
    SpriteHandle_ResetAll();
    active = 0;
    panel = 0;
    kind = id;
    switch (kind) {
    case KIND_RESULT_GP:
        panel = new clCSResultGP(0, 0);
        break;
    case KIND_RESULT_TA:
        TaRecord_InsertResult(g_playerData.name, 0, 0, 0, g_characterId, 0.0f);
        panel = new clCSResultTA(0, 0);
        break;
    case KIND_RESULT_CHALLENGE:
        if (!value) panel = new clCSResultChallenge(0, 0, 1, 0);
        else {
            int count = PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass) == 1 ? (int)CUPRANK_URA_CLEARED : (int)CUPRANK_CLEARED;
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 8; j++) {
                    if ((unsigned int)j < value) g_playerData.cupRank[i][j] = count;
                    else g_playerData.cupRank[i][j] = 1;
                }
            }
        }
        break;
    case KIND_SPRITE: panel = new clCSPartsSpriteTest; break;
    case KIND_TITLE: panel = new clCSPartsTitleTest; break;
    case KIND_GET_ITEM: panel = new clCSPartsGetItemTest; break;
    case KIND_RANK: panel = new clCSPartsRankTest; break;
    case KIND_PARTS_0:
        SetCourseParams(value + 1, 0, 0, 0);
        panel = new clCSPartsTest(0);
        break;
    case KIND_PARTS_1: panel = new clCSPartsTest(1); break;
    case KIND_PARTS_2: panel = new clCSPartsTest(2); break;
    case KIND_PARTS_3: panel = new clCSPartsTest(3); break;
    case KIND_RESULT_TA_REPEAT: panel = new clCSResultTA(0, 0); break;
    default:
        done = 1;
        return;
    }
}

clCSSceneTest::~clCSSceneTest() {
    SpriteHandle_ResetAll();
    if (panel) {
        panel->Finish();
    }
}

void clCSSceneTest::Update() {
    if (done != 0) return;
    if (active == 0) active = 1;
    if (kind == KIND_RESULT_TA_REPEAT) {
        if (panel == 0) panel = new clCSResultTA(0, 0);
        if (panel == 0) return;
        if (panel->finishState >= 2) {
            panel->Finish();
            panel = 0;
            SpriteHandle_ResetAll();
            return;
        }
        if (panel->CanUpdate()) panel->Update();
    } else {
        if (panel == 0) {
            done = 1;
            return;
        }
        if (panel->finishState >= 2) {
            done = 1;
            return;
        }
        if (panel->CanUpdate()) panel->Update();
    }
}

void clCSSceneTest::Draw() {
    if (done != 0) return;
    if (active == 0) return;
    switch (kind) {
    case KIND_RESULT_GP:
        if (panel->CanDraw()) {
            panel->Draw();
            SpriteHandle_DrawSingleLayer(0);
            ((clCSResultGP *)panel)->DrawModels();
            SpriteHandle_DrawSingleLayer(1);
        }
        break;
    case KIND_RESULT_CHALLENGE:
        if (panel->CanDraw()) {
            panel->Draw();
            SpriteHandle_DrawSingleLayer(0);
            SpriteHandle_DrawSingleLayer(1);
        }
        break;
    case KIND_GET_ITEM:
        if (panel->CanDraw()) {
            panel->Draw();
            SpriteHandle_DrawSingleLayer(0);
            PreviewModel_RenderAll();
            SpriteHandle_DrawSingleLayer(1);
        }
        break;
    case KIND_RESULT_TA_REPEAT:
        if (panel != 0 && panel->CanDraw()) {
            panel->Draw();
        }
        break;
    default:
        if (panel->CanDraw()) {
            panel->Draw();
        }
        break;
    }
    SpriteHandle_DrawAllLayersThunk2();
    HSD_StateInvalidate(-1);
}
