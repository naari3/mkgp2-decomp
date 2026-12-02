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
 * no key function: each page's __vt__9clCGameKP is emitted when the scene constructor
 * first takes its address, and its inline members right after it, which
 * gives the original's name/vtable/code interleaving one page at a time
 * (docs/notes/rtti_classes.md, "the test-mode scene").
 */
#include "game/TestMenuPage.h"
#include "game/types/PlayerData.h"
#include "game/types/size_t.h"

void *operator new(size_t);
void operator delete(void *) throw();

extern "C" {
void SpriteHandle_ResetAll(void);
void clTitleDisp2_Load(void);
void clTitleDisp2_Unload(void);
void PreviewModel_InitLists(void);
void PreviewModel_FreeLists(void);
void *FUN_8003b120(unsigned long);
void MemoryManager_Free(void *);
void DebugPrintf(const char *, ...);
extern PlayerData g_playerData;
extern int g_characterId, g_ccClass, g_cupId;
extern void *lbl_806D10A0;
void TaRecord_InsertResult(void *, int, int, int, int, float);
unsigned char PlayerData_AllCupsCleared3rd(void *, int);
void SetCourseParams(unsigned int, int, int, int);
void SpriteHandle_DrawSingleLayer(int on);
void fn_801493B0(void *d);
void PreviewModel_RenderAll(void);
void SpriteHandle_DrawAllLayersThunk2(void);
void HSD_StateInvalidate(int state);
char *get_title_name(void *, int, unsigned char, int, int);
void Draw2D_TextF1(void *, const char *, float, float, ...);
char *fn_8013C26C(int, int);
void ReleaseResource(int);
#ifdef __MWERKS__
void Draw2D_Sprite(void *, float, float, int, unsigned int);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Draw2D_Sprite(void *, int, float, float, unsigned int);
static inline void fn_801698B4_Reordered(void *a0, float a1, float a2, int a3, unsigned int a4) { Draw2D_Sprite(a0, a3, a1, a2, a4); }
#define Draw2D_Sprite fn_801698B4_Reordered
#endif
void Draw2D_TextF0(void *, const char *, float, float, ...);
void GXDrawDone();
void PreviewModel_ClearLists();
void *ItemRes_LookupByKey_Thunk(int);
unsigned int Item_GetDescriptorField8(unsigned int);
unsigned int Item_GetDescriptorFieldC(unsigned int);
float *fn_8013BEC8(int);
int fn_8013BF70(int, int);
int Item_GetDescriptorField0(int, int);
char *Item_GetLocalizedName(int);
char *Item_GetLocalizedVariantText(int, int);
void Draw2D_SpriteScaledRGBA(void *, int, float, float, float, float, float, float, float, float, int);
void Draw2D_SpriteRGBA(void *, int, float, float, float, float, float, float, int);
void Draw2D_TextF1RGBA(void *, const char *, float, float, float, float, float, float, ...);
void Draw2D_TextF1ScaledRGBA(void *, const char *, float, float, float, float, ...);
void Draw2D_TextF0RGBA(void *, const char *, float, float, float, float, float, float, ...);
extern const float lbl_806D8918;
}
struct ParamModel;
extern "C" {
void clCSModel_SetScreenScale(ParamModel *, float, float);
void clCSModel_SetScreenPos(ParamModel *, float, float);
void clCSModel_SetPos(ParamModel *, float, float, float);
void clCSModel_SetRotation(ParamModel *, float, float, float);
void clCSModel_SetScale(ParamModel *, float, float, float);
void clCSModel_SetAlpha(ParamModel *, float);
void PreviewModel_Queue(ParamModel *, int);
}

/* The shared 255-float table that starts many units' .rodata; nothing reads
 * it, but the unit's string pool is addressed from it. */
#pragma force_active on
extern "C" const unsigned int Scene_801661FC_rodata_80369D78[255] = { 0x3F800000, 0x3F333333, 0x3F666666, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB };
#pragma force_active reset

class clSceneInterface {
public:
    virtual ~clSceneInterface() {}
    virtual void Release() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
    unsigned char done;
    unsigned char pad5[3]; /* tail padding, named so a derived class cannot use it */
    clSceneInterface() { done = 0; }
};

struct clYTaskInterface {
    virtual ~clYTaskInterface() {}
    virtual void Finish() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
    int id;
    int wait;
    int done;
    clYTaskInterface() { id = 0; wait = 0; done = 0; }

    /* Counts the start delay down; true once the task is idle. */
    bool Tick() {
        if (wait > 0) {
            wait--;
            return 0;
        }
        if (done == 1) {
            done = 2;
        }
        return done <= 0;
    }
    bool IsIdle() {
        if (wait > 0) {
            return 0;
        }
        return done <= 0;
    }
};

struct clCTaskInterface : clYTaskInterface {
    clCTaskInterface() {}
    virtual ~clCTaskInterface() {}
};

/* The menu parts the scene shows for scene numbers 0..2 and 11 (their own
 * units), and the model page's parts. */
struct clCSPartsInerface {
    char pad0[4];
    unsigned char finished;
    char pad5[0xF];
    virtual ~clCSPartsInerface() {}
    virtual void Start() {}
    virtual void M2() {}
    virtual void Update() {}
    virtual void Animate() {}
    virtual void Draw() {}
};
struct clCSPartsTitle : clCTaskInterface { char bytes[0x78 - 0x10]; clCSPartsTitle(int, int); virtual void Finish(); virtual void Update(); virtual void Draw(); };
struct clCSPartsRanking : clCTaskInterface { char bytes[0x7c - 0x10]; clCSPartsRanking(int, int); virtual void Finish(); virtual void Update(); virtual void Draw(); };
struct clCSPartsKart : clCTaskInterface { char bytes[0xa0 - 0x10]; clCSPartsKart(int, int, int, int); virtual void Finish(); virtual void Update(); virtual void Draw(); };
struct clCSPartsPedal : clCSPartsInerface { char bytes[0x44 - 0x18]; clCSPartsPedal(); };
struct clCSPartsHandle : clCSPartsInerface { char bytes[0x84 - 0x18]; clCSPartsHandle(int); };
struct clCSPartsPageChange : clCSPartsInerface { char bytes[0x48 - 0x18]; clCSPartsPageChange(); };
struct clCSPartsModelD : clCSPartsInerface { char bytes[0xd0 - 0x18]; clCSPartsModelD(int, int, int); };

struct ParamModel {
    virtual ~ParamModel();
    char pad04[0x1c];
    ParamModel(void *, int);
};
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
extern "C" ParamEntry *fn_8013BE98(int);

struct TitlePreview {
    virtual ~TitlePreview();
    virtual void Update();
    virtual void Draw();
};
extern "C" TitlePreview *clTitleDisp2_Create(void *);

/* Sprite/sound id viewer (scene 3). */
class clCSPartsSpriteTest : public clCTaskInterface {
public:
    unsigned char quit;
    void *text;
    int soundId;
    int repeat;
    clCSPartsSpriteTest() { quit = 0; text = 0; soundId = 0x32e; repeat = 0; SpriteHandle_ResetAll(); }
    virtual void Finish() { delete this; }
    virtual ~clCSPartsSpriteTest() { SpriteHandle_ResetAll(); }
    virtual void Update() {
        if (quit == 1) { done = 1; return; }
        if (InputMgr_GetPlayer(GetInputManager(), 0)->StickRight() > 0.7f) {
            if (repeat < 0) repeat = 0;
            else if (++repeat > 20) repeat = 18;
        } else if (InputMgr_GetPlayer(GetInputManager(), 0)->StickLeft() > 0.7f) {
            if (repeat > 0) repeat = 0;
            else if (--repeat < -20) repeat = -18;
        } else repeat = 0;
        int step = 0;
        if (repeat == 1 || repeat == 20) {
            if (InputMgr_GetPlayer(GetInputManager(), 0)->Held(0x2000)) step = 10;
            else step = 1;
        }
        if (repeat == -1 || repeat == -20) {
            if (InputMgr_GetPlayer(GetInputManager(), 0)->Held(0x2000)) step = -10;
            else step = -1;
        }
        int old = soundId;
        soundId += step;
        if (soundId <= -1) soundId = 0x2aff;
        if (soundId >= 0x2b00) soundId = 0;
        if (old != soundId) ReleaseResource(old);
        Draw2D_Sprite(text, 320.0f, 240.0f, soundId, 0);
        Draw2D_TextF0(text, "\203X\203v\203\211\203C\203gID %04d", 20.0f, 20.0f, soundId);
    }
    virtual void Draw() {}
};

/* Title preview: character, title and variant (scene 4). */
class clCSPartsTitleTest : public clCTaskInterface {
public:
    void *text;
    int cursor;
    int repeat;
    int character;
    int title;
    int variant;
    TitlePreview *preview;
    clCSPartsTitleTest() {
        text = 0; cursor = 0; repeat = 0; character = 0; title = 0; variant = 0; preview = 0;
        SpriteHandle_ResetAll();
        clTitleDisp2_Load();
    }
    virtual void Finish() { delete this; }
    virtual ~clCSPartsTitleTest() { clTitleDisp2_Unload(); SpriteHandle_ResetAll(); }
    virtual void Update() {
        if (InputMgr_GetPlayer(GetInputManager(), 0)->StickRight() > 0.7f) {
            if (repeat < 0) repeat = 0;
            else if (++repeat > 20) repeat = 18;
        } else if (InputMgr_GetPlayer(GetInputManager(), 0)->StickLeft() > 0.7f) {
            if (repeat > 0) repeat = 0;
            else if (--repeat < -20) repeat = -18;
        } else repeat = 0;
        unsigned char changed = 0;
        int step = 0;
        if (InputMgr_GetPlayer(GetInputManager(), 0)->Pressed(1)) {
            ++cursor;
            if (cursor > 2) cursor = 0;
        } else if (InputMgr_GetPlayer(GetInputManager(), 0)->Pressed(2)) {
            --cursor;
            if (cursor < 0) cursor = 2;
        } else if (repeat == 1) step = 1;
        else if (repeat == -1) step = -1;
        if (step != 0) {
            changed = 1;
            switch (cursor) {
            case 0:
                character += step;
                if (character < 0) character = 10;
                if (character > 10) character = 0;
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
        Draw2D_TextF1(text, "\201\204", 20.0f, 24.0f * cursor + 140.0f);
        Draw2D_TextF1(text, "\202b\202g\202`\202q\202` \201F %s", 40.0f, 140.0f, fn_8013C26C(character, -1));
        Draw2D_TextF1(text, "\202s\202h\202s\202k\202d \201F %d", 40.0f, 164.0f, title);
        Draw2D_TextF1(text, "\202o\202`\202q\202`\202l \201F %d", 40.0f, 188.0f, variant);
        void *db;
        if ((db = lbl_806D10A0) == 0) db = 0;
        if (db) {
            char *name = get_title_name(db, title, variant, character, 0);
            Draw2D_TextF1(text, "\217\314\215\206\201u %s \201v", 40.0f, 236.0f, name);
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
            preview = clTitleDisp2_Create(text);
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
    void *text;
    int item;
    ParamModel *model;
    int repeat;
    int cursor;
    int editRepeat;
    ParamEntry *table;
    clCSPartsGetItemTest() {
        PreviewModel_InitLists();
        quit = 0; text = 0; item = 1; model = 0;
        table = (ParamEntry *)FUN_8003b120(0x1e4c);
        cursor = 0; editRepeat = 0;
        for (int i = 0; i < 277; i++) table[i] = *fn_8013BE98(i);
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
        int fieldC;
        int icon8;
        int iconC;
        float *params;
        if (quit == 1) { done = 1; return; }
        if (InputMgr_GetPlayer(GetInputManager(), 0)->StickRight() > 0.7f) {
            if (repeat < 0) repeat = 0;
            else if (++repeat > 20) repeat = 18;
        } else if (InputMgr_GetPlayer(GetInputManager(), 0)->StickLeft() > 0.7f) {
            if (repeat > 0) repeat = 0;
            else if (--repeat < -20) repeat = -18;
        } else repeat = 0;
        if (InputMgr_GetPlayer(GetInputManager(), 0)->Pressed(0x400)) {
            if (++cursor >= 7) cursor = 0;
            editRepeat = 0;
        } else {
            float axis = InputMgr_GetPlayer(GetInputManager(), 0)->v2();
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
        if (InputMgr_GetPlayer(GetInputManager(), 0)->Held(0x2000)) step = 1.0f;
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
            model = new ParamModel(ItemRes_LookupByKey_Thunk(item), 1);
            clCSModel_SetScreenScale(model, 0.0f, 1.0f);
        }
        if (model) {
            clCSModel_SetScreenPos(model, 114.0f, 358.0f);
            clCSModel_SetPos(model, 0.02f * p->v[0], 0.02f * p->v[1], 0.02f * p->v[2]);
            clCSModel_SetRotation(model, 0.017453292f * p->v[3], 0.017453292f * p->v[4], 0.017453292f * p->v[5]);
            float scale = 0.02f * p->v[6];
            clCSModel_SetScale(model, scale, scale, scale);
            Draw2D_TextF1(text, ">", 70.0f, 24.0f * (cursor + 1) + 50.0f);
            Draw2D_TextF1(text, "\203A\203C\203e\203\200\202m\202n %03d", 100.0f, 50.0f, item);
            Draw2D_TextF1(text, "\202s\202w\201F%f", 100.0f, 74.0f, p->v[0]);
            Draw2D_TextF1(text, "\202s\202x\201F%f", 100.0f, 98.0f, p->v[1]);
            Draw2D_TextF1(text, "\202s\202y\201F%f", 100.0f, 122.0f, p->v[2]);
            Draw2D_TextF1(text, "\202q\202w\201F%f", 100.0f, 146.0f, p->v[3]);
            Draw2D_TextF1(text, "\202q\202x\201F%f", 100.0f, 170.0f, p->v[4]);
            Draw2D_TextF1(text, "\202q\202y\201F%f", 100.0f, 194.0f, p->v[5]);
            Draw2D_TextF1(text, "\202r\201@\201F%f", 100.0f, 218.0f, p->v[6]);
            tier = Item_GetDescriptorField8(item);
            fieldC = Item_GetDescriptorFieldC(item);
            if (tier < 0) icon8 = -1;
            else icon8 = tier + 0x503;
            iconC = fieldC < 0 ? -1 : fieldC + 0x4f3;
            params = fn_8013BEC8(tier);
            Draw2D_SpriteScaledRGBA(text, 0x8c7, 320.0f, 373.0f, 1.1f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0);
            Draw2D_SpriteRGBA(text, 0x8c9, 114.0f, 373.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0);
            int icon = fn_8013BF70(g_cupId, 0);
            Draw2D_SpriteRGBA((char *)text + 1, icon, 114.0f, 418.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0);
            Draw2D_SpriteRGBA(text, icon8, 313.0f, 389.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0);
            Draw2D_SpriteRGBA(text, iconC, 313.0f, 389.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0);
            icon = Item_GetDescriptorField0(item, 0);
            Draw2D_SpriteRGBA(text, icon, 377.0f, 395.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0);
            Draw2D_TextF1RGBA(text, "\220V\202\265\202\242\203A\203C\203e\203\200\202\360\212l\223\276\202\265\202\334\202\265\202\275\201I\201I", 206.0f, 319.0f, 1.0f, 1.0f, 1.0f, 1.0f);
            if (params) {
                char *name = Item_GetLocalizedName(item);
                Draw2D_TextF1ScaledRGBA(text, name, 224.0f, 362.0f, 0.66f, 0.66f, params[0], params[1], params[2], params[3]);
            }
            Draw2D_TextF0RGBA(text, Item_GetLocalizedVariantText(item, 0), 416.0f, 362.0f, 1.0f, 1.0f, 1.0f, 1.0f);
            Draw2D_TextF0RGBA(text, Item_GetLocalizedVariantText(item, 1), 416.0f, 382.0f, 1.0f, 1.0f, 1.0f, 1.0f);
            Draw2D_TextF0RGBA(text, Item_GetLocalizedVariantText(item, 2), 416.0f, 402.0f, 1.0f, 1.0f, 1.0f, 1.0f);
            clCSModel_SetAlpha(model, 1.0f);
            PreviewModel_Queue(model, 0);
        }
    }
    virtual void Draw() {}
};

/* Title names one by one (scene 6). */
class clCSPartsRankTest : public clCTaskInterface {
public:
    unsigned char quit;
    void *text;
    int titleId;
    int variant;
    int repeat;
    clCSPartsRankTest() { quit = 0; text = 0; titleId = 0; variant = 0; repeat = 0; SpriteHandle_ResetAll(); }
    virtual void Finish() { delete this; }
    virtual ~clCSPartsRankTest() { SpriteHandle_ResetAll(); }
    virtual void Update() {
        void *db;

        if (quit == 1) {
            done = 1;
            return;
        }
        if (InputMgr_GetPlayer(GetInputManager(), 0)->StickRight() > 0.7f) {
            if (repeat < 0) {
                repeat = 0;
            } else {
                if (++repeat > 20) {
                    repeat = 18;
                }
            }
        } else if (InputMgr_GetPlayer(GetInputManager(), 0)->StickLeft() > 0.7f) {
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
            if (InputMgr_GetPlayer(GetInputManager(), 0)->Held(0x2000)) {
                titleId += 10;
            } else {
                titleId += 1;
            }
        }
        if (repeat == -1 || repeat == -20) {
            if (InputMgr_GetPlayer(GetInputManager(), 0)->Held(0x2000)) {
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
        if ((db = lbl_806D10A0) == 0) {
            db = 0;
        }
        if (db) {
            Draw2D_TextF1(text, get_title_name(db, titleId, variant, 0, 0), 20.0f, 20.0f);
        }
    }
    virtual void Draw() {}
};

/* Model viewer (scenes 7..10). */
class clCSPartsTest : public clCTaskInterface {
public:
    int type;
    clCSPartsInerface *model;
    clCSPartsTest(int t) {
        type = t; model = 0;
        switch (t) {
        case 0: model = new clCSPartsPedal; break;
        case 1: model = new clCSPartsHandle(0); break;
        case 2: model = new clCSPartsPageChange; break;
        case 3:
            model = new clCSPartsModelD(1, 0, 0);
            model->Start();
            break;
        }
        if (!model) done = 1;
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
            model->Animate();
            if (model->finished) {
                done = 1;
            }
        }
    }
    virtual void Draw() {
        model->Draw();
    }
};

class clCSSceneTest : public clSceneInterface {
public:
    unsigned char active;
    unsigned int kind;
    clCTaskInterface *panel;
    clCSSceneTest(unsigned int id, unsigned int value);
    virtual ~clCSSceneTest();
    virtual void Release();
    virtual void Update();
    virtual void Draw();
};

extern "C" clCSSceneTest *clCSSceneTest_Create(unsigned int id, unsigned int value) {
    return new clCSSceneTest(id, value);
}

void clCSSceneTest::Release() {
    delete this;
}

clCSSceneTest::clCSSceneTest(unsigned int id, unsigned int value) {
    SpriteHandle_ResetAll();
    active = 0;
    panel = 0;
    kind = id;
    switch (kind) {
    case 0:
        panel = new clCSPartsTitle(0, 0);
        break;
    case 1:
        TaRecord_InsertResult(&g_playerData, 0, 0, 0, g_characterId, lbl_806D8918);
        panel = new clCSPartsRanking(0, 0);
        break;
    case 2:
        if (!value) panel = new clCSPartsKart(0, 0, 1, 0);
        else {
            int count = PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass) == 1 ? 10 : 5;
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 8; j++) {
                    if ((unsigned int)j < value) g_playerData.cupRank[i][j] = count;
                    else g_playerData.cupRank[i][j] = 1;
                }
            }
        }
        break;
    case 3: panel = new clCSPartsSpriteTest; break;
    case 4: panel = new clCSPartsTitleTest; break;
    case 5: panel = new clCSPartsGetItemTest; break;
    case 6: panel = new clCSPartsRankTest; break;
    case 7:
        SetCourseParams(value + 1, 0, 0, 0);
        panel = new clCSPartsTest(0);
        break;
    case 8: panel = new clCSPartsTest(1); break;
    case 9: panel = new clCSPartsTest(2); break;
    case 10: panel = new clCSPartsTest(3); break;
    case 11: panel = new clCSPartsRanking(0, 0); break;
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
    if (kind == 11) {
        if (panel == 0) panel = new clCSPartsRanking(0, 0);
        if (panel == 0) return;
        if (panel->done >= 2) {
            panel->Finish();
            panel = 0;
            SpriteHandle_ResetAll();
            return;
        }
        if (panel->IsIdle()) panel->Update();
    } else {
        if (panel == 0) {
            done = 1;
            return;
        }
        if (panel->done >= 2) {
            done = 1;
            return;
        }
        if (panel->IsIdle()) panel->Update();
    }
}

void clCSSceneTest::Draw() {
    if (done != 0) return;
    if (active == 0) return;
    switch (kind) {
    case 0:
        if (panel->Tick()) {
            panel->Draw();
            SpriteHandle_DrawSingleLayer(0);
            fn_801493B0(panel);
            SpriteHandle_DrawSingleLayer(1);
        }
        break;
    case 2:
        if (panel->Tick()) {
            panel->Draw();
            SpriteHandle_DrawSingleLayer(0);
            SpriteHandle_DrawSingleLayer(1);
        }
        break;
    case 5:
        if (panel->Tick()) {
            panel->Draw();
            SpriteHandle_DrawSingleLayer(0);
            PreviewModel_RenderAll();
            SpriteHandle_DrawSingleLayer(1);
        }
        break;
    case 11:
        if (panel != 0 && panel->Tick()) {
            panel->Draw();
        }
        break;
    default:
        if (panel->Tick()) {
            panel->Draw();
        }
        break;
    }
    SpriteHandle_DrawAllLayersThunk2();
    HSD_StateInvalidate(-1);
}
