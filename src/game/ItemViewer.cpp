/*
 * clItemViewer @ 0x80254398..0x80255000: debug item model viewer scene. The
 * stick edits the selected field (position, rotation, scale, light color, or
 * the item number itself), Y toggles the field list and B leaves.
 *
 * A real class: the compiler emits its base list, __vt__9clCGameKP (804F211C), RTTI
 * records and names. The base clSceneInterface keeps its table elsewhere
 * (__vt__16clSceneInterface). Built with -inline deferred, so the functions are written
 * in reverse address order (docs/notes/rtti_classes.md, "clItemViewer").
 */

#include "game/FlowScene.h"
#include "game/types/clSceneInterface.h"

struct ShowModel {
    ShowModel(void *res, int flag);
    virtual ~ShowModel();
    virtual void Render();
    virtual void _keyM();
    char pad[0x20 - 0x4];
};

#include "game/types/ShowXform.h"

#include "game/types/ViewerEntry.h"

#include "game/types/InputPlayer.h"

struct InfoText {
    char pad00[0x20];
    unsigned int color;
    char pad24[0x230 - 0x24];
    InfoText();
    ~InfoText() {}
    TextManager *tm() { return (TextManager *)this; }
};

extern "C" {
extern float ItemViewer_data_806D0A70;
extern float ItemViewer_data_806D0A74;
extern float ItemViewer_data_806D0A78;
extern const char lbl_806DC1E8[2];
extern const char lbl_806DC218[8];
void *ItemRes_LookupByKey_Thunk(int key);
ShowXform *Item_GetDisplayXform(int item);
void clCSModel_SetRotation(ShowModel *m, float x, float y, float z);
void clCSModel_SetScale(ShowModel *m, float x, float y, float z);
void clCSModel_SetPos(ShowModel *m, float x, float y, float z);
void clCSModel_SetScreenPos(ShowModel *m, float x, float y);
void clCSModel_SetScreenScale(ShowModel *m, float a, float b);
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *mgr, int idx);
const char *Item_GetLocalizedName(int item);
void DebugPrintf(const char *fmt, ...);
void SpriteHandle_DrawOnce(ResCtrl *rc, int a);
void SpriteHandle_DrawSingleLayer(int mode);
void SpriteHandle_DrawAllLayersThunk2(void);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *ctx, InfoText *text, int a);
}

/* Leading zero object of the unit's .rodata; nothing in the unit reads it. */
extern "C" const char ItemViewer_rodata_803F1208[12] = { 0 };

/* The two coin models after the 0x9F item models. */
extern "C" const ViewerEntry ItemViewer_rodata_803F1234[2] = {
    { "item_coin.dat", { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f } },
    { "mario_coin.dat", { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f } }
};

class clItemViewer : public clSceneInterface {
public:
    int item;
    ShowModel *model;
    int field;
    unsigned char showInfo;
    int printWait;
    float pos[3];
    float rot[3];
    float scale;
    float color[3];

    clItemViewer() : item(1), model(0), field(0), showInfo(1), printWait(0) {
        color[0] = ItemViewer_data_806D0A70;
        color[1] = ItemViewer_data_806D0A74;
        color[2] = ItemViewer_data_806D0A78;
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
        model->Render();
    }
    if (showInfo == 1) {
        void *ctx = TextRenderer_GetInstance();
        InfoText text;
        text.color = 0xFFFFFFFF;
        TexMgr_SetPos(text.tm(), 20.0f, 20.0f * field + 50.0f);
        TexMgr_SetTexture(text.tm(), lbl_806DC218);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(text.tm(), 50.0f, 50.0f);
        TexMgr_SetTexture(text.tm(), "Pos   x=%3.1f", pos[0]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(text.tm(), 50.0f, 70.0f);
        TexMgr_SetTexture(text.tm(), "Pos   y=%3.1f", pos[1]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(text.tm(), 50.0f, 90.0f);
        TexMgr_SetTexture(text.tm(), "Pos   z=%3.1f", pos[2]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(text.tm(), 50.0f, 110.0f);
        TexMgr_SetTexture(text.tm(), "Rot   x=%3.1f", rot[0]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(text.tm(), 50.0f, 130.0f);
        TexMgr_SetTexture(text.tm(), "Rot   y=%3.1f", rot[1]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(text.tm(), 50.0f, 150.0f);
        TexMgr_SetTexture(text.tm(), "Rot   z=%3.1f", rot[2]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(text.tm(), 50.0f, 170.0f);
        TexMgr_SetTexture(text.tm(), "Scale  =%2.2f", scale);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(text.tm(), 50.0f, 190.0f);
        TexMgr_SetTexture(text.tm(), "Color r=%1.2f", color[0]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(text.tm(), 50.0f, 210.0f);
        TexMgr_SetTexture(text.tm(), "Color g=%1.2f", color[1]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(text.tm(), 50.0f, 230.0f);
        TexMgr_SetTexture(text.tm(), "Color b=%1.2f", color[2]);
        TextRenderer_Draw(ctx, &text, 7);
        TexMgr_SetPos(text.tm(), 50.0f, 250.0f);
        TexMgr_SetTexture(text.tm(), "Next Item");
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
        model = new ShowModel(ItemRes_LookupByKey_Thunk(item), 0);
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
        const ViewerEntry *e = &ItemViewer_rodata_803F1234[item - 0x9F];
        s = 0.02f * e->xf.scale;
        model = new ShowModel((void *)e->file, 0);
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
