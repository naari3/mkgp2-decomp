/*
 * clItemViewer @ 0x80254398..0x80255000: debug item model viewer scene. The
 * stick edits the selected field (position, rotation, scale, light color, or
 * the item number itself), Y toggles the field list and B leaves.
 *
 * A real class: the compiler emits its base list, vtable (804F211C), RTTI
 * records and names. The base clSceneInterface keeps its table elsewhere
 * (__vt__16clSceneInterface). Built with -inline deferred, so the functions are written
 * in reverse address order (docs/notes/rtti_classes.md, "clItemViewer").
 */

#include "game/FlowScene.h"
#include "game/types/clSceneInterface.h"

#include "game/types/clCSModel.h"

#include "game/types/ShowXform.h"

#include "game/types/ViewerEntry.h"

#include "game/types/InputPlayer.h"

#include "game/types/TextManager.h"
/* An included header sets TEXTMANAGER_EXTERN_DTOR; this unit emits the destructor. */
inline TextManager::~TextManager() {}

extern "C" {
#pragma push
#pragma explicit_zero_data on
float g_itemViewerColorR = 0.0f;
float g_itemViewerColorG = 0.0f;
float g_itemViewerColorB = 0.0f;
#pragma pop
extern const char lbl_806DC1E8[2];
extern const char lbl_806DC218[8];
void *ItemRes_LookupByKey_Thunk(int key);
ShowXform *Item_GetDisplayXform(int item);
void clCSModel_SetRotation(clCSModel *m, float x, float y, float z);
void clCSModel_SetScale(clCSModel *m, float x, float y, float z);
void clCSModel_SetPos(clCSModel *m, float x, float y, float z);
void clCSModel_SetScreenPos(clCSModel *m, float x, float y);
void clCSModel_SetScreenScale(clCSModel *m, float a, float b);
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *mgr, int idx);
const char *Item_GetLocalizedName(int item);
void DebugPrintf(const char *fmt, ...);
void SpriteHandle_DrawOnce(ResCtrl *rc, int a);
void SpriteHandle_DrawSingleLayer(int mode);
void SpriteHandle_DrawAllLayersThunk2(void);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *ctx, TextManager *text, int a);
}

/* Leading zero object of the unit's .rodata; nothing in the unit reads it. */
extern "C" const char ItemViewer_rodata_803F1208[12] = { 0 };

/* The two coin models after the 0x9F item models. */
extern "C" const ViewerEntry g_itemViewerEntries[2] = {
    { "item_coin.dat", { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f } },
    { "mario_coin.dat", { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f } }
};

class clItemViewer : public clSceneInterface {
public:
    int item;
    clCSModel *model;
    int field;
    unsigned char showInfo;
    int printWait;
    float pos[3];
    float rot[3];
    float scale;
    float color[3];

    clItemViewer() : item(1), model(0), field(0), showInfo(1), printWait(0) {
        color[0] = g_itemViewerColorR;
        color[1] = g_itemViewerColorG;
        color[2] = g_itemViewerColorB;
        LoadModel();
    }
    ~clItemViewer();
    void Destroy();
    void Update();
    void Draw();
    void LoadModel();
    void PrintTrans();
};

/* Wraps an angle into [0, 360). */
static inline float WrapAngle(float v) {
    if (v >= 360.0f) {
        v -= 360.0f;
    }
    if (v < 0.0f) {
        v += 360.0f;
    }
    return v;
}

/* Wraps a color channel into [0, 1). */
static inline float WrapUnit(float v) {
    if (v >= 1.0f) {
        v -= 1.0f;
    }
    if (v < 0.0f) {
        v += 1.0f;
    }
    return v;
}

extern "C" clItemViewer *clItemViewer_Create(void) {
    return new clItemViewer;
}

void clItemViewer::Destroy() {
    delete this;
}

clItemViewer::~clItemViewer() {
    if (model) {
        delete model;
        model = 0;
    }
}

void clItemViewer::Update() {
    InputPlayer *pad;
    float d;
    if (done == 1) {
        return;
    }
    pad = InputMgr_GetPlayer(GetInputManager(), 0);
    d = pad->GetBrake();
    d = pad->GetAccelerator() - d;
    if (pad->IsPressed(0x800)) {
        field++;
        if (field > 10) {
            field = 0;
        }
    }
    if (pad->IsPressed(0x2000)) {
        showInfo = showInfo != 1;
    }
    if (pad->IsPressed(0x400)) {
        done = 1;
    }
    if (printWait > 0) {
        printWait--;
    }
    if (0.0f != d) {
        switch (field) {
        case 0:
            pos[0] += 0.1f * d;
            break;
        case 1:
            pos[1] += 0.1f * d;
            break;
        case 2:
            pos[2] += 0.1f * d;
            break;
        case 3:
            rot[0] += 3.0f * d;
            rot[0] = WrapAngle(rot[0]);
            break;
        case 4:
            rot[1] += 3.0f * d;
            rot[1] = WrapAngle(rot[1]);
            break;
        case 5:
            rot[2] += 3.0f * d;
            rot[2] = WrapAngle(rot[2]);
            break;
        case 6:
            scale += 0.01f * d;
            break;
        case 7:
            color[0] += 0.01f * d;
            color[0] = WrapUnit(color[0]);
            break;
        case 8:
            color[1] += 0.01f * d;
            color[1] = WrapUnit(color[1]);
            break;
        case 9:
            color[2] += 0.01f * d;
            color[2] = WrapUnit(color[2]);
            break;
        case 10:
            if (printWait <= 0) {
                printWait = 10;
                PrintTrans();
                item += d > 0.0f ? 1 : -1;
                if (item >= 0xA1) {
                    item = 0;
                }
                if (item <= 0) {
                    item = 0xA0;
                }
                LoadModel();
            }
            break;
        }
    }
    if (model) {
        float s = 0.02f * scale;
        clCSModel_SetPos(model, 0.02f * pos[0], 0.02f * pos[1], 0.02f * pos[2]);
        clCSModel_SetRotation(model, 0.017453292f * rot[0], 0.017453292f * rot[1], 0.017453292f * rot[2]);
        clCSModel_SetScale(model, s, s, s);
    }
}

void clItemViewer::Draw() {
    ResCtrl rc;
    unsigned int c;
    rc.mode = 2;
    rc.SetSize(640.0f, 480.0f);
    rc.Show(320.0f, 240.0f, 1.0f);
    c = ((unsigned char)(int)(255.0f * color[0]) << 24) |
        ((unsigned char)(int)(255.0f * color[1]) << 16) |
        ((unsigned char)(int)(255.0f * color[2]) << 8) | 0xFF;
    rc.SetColor(c);
    SpriteHandle_DrawOnce(&rc, 0);
    SpriteHandle_DrawSingleLayer(0);
    if (model) {
        model->Draw();
    }
    if (showInfo == 1) {
        void *ctx = TextRenderer_GetInstance();
        TextManager text;
        text.color = 0xFFFFFFFF;
        TexMgr_SetPos(&text, 20.0f, 20.0f * field + 50.0f);
        TexMgr_SetTexture(&text, lbl_806DC218);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(&text, 50.0f, 50.0f);
        TexMgr_SetTexture(&text, "Pos   x=%3.1f", pos[0]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(&text, 50.0f, 70.0f);
        TexMgr_SetTexture(&text, "Pos   y=%3.1f", pos[1]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(&text, 50.0f, 90.0f);
        TexMgr_SetTexture(&text, "Pos   z=%3.1f", pos[2]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(&text, 50.0f, 110.0f);
        TexMgr_SetTexture(&text, "Rot   x=%3.1f", rot[0]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(&text, 50.0f, 130.0f);
        TexMgr_SetTexture(&text, "Rot   y=%3.1f", rot[1]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(&text, 50.0f, 150.0f);
        TexMgr_SetTexture(&text, "Rot   z=%3.1f", rot[2]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(&text, 50.0f, 170.0f);
        TexMgr_SetTexture(&text, "Scale  =%2.2f", scale);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(&text, 50.0f, 190.0f);
        TexMgr_SetTexture(&text, "Color r=%1.2f", color[0]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(&text, 50.0f, 210.0f);
        TexMgr_SetTexture(&text, "Color g=%1.2f", color[1]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(&text, 50.0f, 230.0f);
        TexMgr_SetTexture(&text, "Color b=%1.2f", color[2]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(&text, 50.0f, 250.0f);
        TexMgr_SetTexture(&text, "Next Item");
        TextRenderer_Draw(ctx, &text, 7);
    }
    SpriteHandle_DrawAllLayersThunk2();
}

void clItemViewer::LoadModel() {
    float s;
    if (model) {
        delete model;
        model = 0;
    }
    if (item < 0x9F) {
        ShowXform *xf = Item_GetDisplayXform(item);
        s = 0.02f * xf->scale;
        model = new clCSModel(ItemRes_LookupByKey_Thunk(item), 0);
        clCSModel_SetScreenScale(model, 0.0f, 1.0f);
        clCSModel_SetScreenPos(model, 320.0f, 240.0f);
        clCSModel_SetPos(model, 0.02f * xf->pos[0], 0.02f * xf->pos[1], 0.02f * xf->pos[2]);
        clCSModel_SetRotation(model, 0.017453292f * xf->rot[0], 0.017453292f * xf->rot[1], 0.017453292f * xf->rot[2]);
        clCSModel_SetScale(model, s, s, s);
        pos[0] = xf->pos[0];
        pos[1] = xf->pos[1];
        pos[2] = xf->pos[2];
        rot[0] = xf->rot[0];
        rot[1] = xf->rot[1];
        rot[2] = xf->rot[2];
        scale = xf->scale;
    } else {
        const ViewerEntry *e = &g_itemViewerEntries[item - 0x9F];
        s = 0.02f * e->xf.scale;
        model = new clCSModel((void *)e->file, 0);
        clCSModel_SetScreenScale(model, 0.0f, 1.0f);
        clCSModel_SetScreenPos(model, 320.0f, 240.0f);
        clCSModel_SetPos(model, 0.02f * e->xf.pos[0], 0.02f * e->xf.pos[1], 0.02f * e->xf.pos[2]);
        clCSModel_SetRotation(model, 0.017453292f * e->xf.rot[0], 0.017453292f * e->xf.rot[1], 0.017453292f * e->xf.rot[2]);
        clCSModel_SetScale(model, s, s, s);
        pos[0] = e->xf.pos[0];
        pos[1] = e->xf.pos[1];
        pos[2] = e->xf.pos[2];
        rot[0] = e->xf.rot[0];
        rot[1] = e->xf.rot[1];
        rot[2] = e->xf.rot[2];
        scale = e->xf.scale;
    }
}

/* Prints the current transform for pasting into the item table. Inlined
 * into Update and dropped by the linker; it is generated first (last in the
 * file under -inline deferred), which is why its strings start the pool
 * ahead of Draw's. An inference from the string order, not a fakematch. */
void clItemViewer::PrintTrans() {
    DebugPrintf(lbl_806DC1E8);
    DebugPrintf("[ItemTrans]\n");
    DebugPrintf("ItemName = %s\n", Item_GetLocalizedName(item));
    DebugPrintf("Pos.x = %f\n", pos[0]);
    DebugPrintf("Pos.y = %f\n", pos[1]);
    DebugPrintf("Pos.z = %f\n", pos[2]);
    DebugPrintf("Rot.x = %f\n", rot[0]);
    DebugPrintf("Rot.y = %f\n", rot[1]);
    DebugPrintf("Rot.z = %f\n", rot[2]);
    DebugPrintf("Scal = %f\n", scale);
}
