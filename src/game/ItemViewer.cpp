/*
 * clItemViewer: debug item model viewer scene. The pedals (accelerator minus
 * brake) edit the selected field (position, rotation, scale, background color,
 * or the item number itself), the service button picks the next field, the
 * item button toggles the field list and cancel leaves.
 *
 * A real class: the compiler emits its base list, vtable (804F211C), RTTI
 * records and names. The base clSceneInterface keeps its table elsewhere
 * (__vt__16clSceneInterface). Built with -inline deferred, so the functions are written
 * in reverse address order (docs/notes/rtti_classes.md, "clItemViewer").
 */
/* A file setting: zero-initialised data stays in .sdata / .data where it is
 * written with an initialiser (without it this file's image changes). */
#pragma explicit_zero_data on

#include "game/GameIds.h"
#include "game/DegToRad.h"
#include "game/ItemViewer.h"
#include "game/InputButtons.h"
#include "game/FlowScene.h"
#include "game/TextRenderer_Draw.h"
#include "game/types/clSceneInterface.h"
#include "game/types/clCSModel.h"
#include "game/types/stCSItemData.h"
#include "game/types/ViewerEntry.h"
#include "game/types/InputPlayer.h"
#include "game/types/TextManager.h"
#include "game/SpriteHandle.h"
#include "game/ItemTables.h"
#include "game/ColorPack.h"
#include "game/CourseTables.h"
#include "game/InputMgr.h"
#include "game/Debug.h"
#include "game/SafeDelete.h"
#include "game/unused_zero.h"

float g_itemViewerColorR = 0.0f;
float g_itemViewerColorG = 0.0f;
float g_itemViewerColorB = 0.0f;

/* The two coin models after the ITEM_NO_EQUIP item models. */
extern const ViewerEntry g_itemViewerEntries[2] = {
    { "item_coin.dat", { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f } },
    { "mario_coin.dat", { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f } }
};

/* What the pedals edit, in the order of the list on screen. */
enum ViewerField {
    FIELD_POS_X,
    FIELD_POS_Y,
    FIELD_POS_Z,
    FIELD_ROT_X,
    FIELD_ROT_Y,
    FIELD_ROT_Z,
    FIELD_SCALE,
    FIELD_RED, /* of the background */
    FIELD_GREEN,
    FIELD_BLUE,
    FIELD_ITEM
};

class clItemViewer : public clSceneInterface {
public:
    int item;
    clCSModel *model;
    int field; /* ViewerField */
    unsigned char showInfo;
    int printWait;
    float pos[3];
    float rot[3];
    float scale;
    float color[3];

    clItemViewer() : item(1), model(0), field(FIELD_POS_X), showInfo(1), printWait(0) {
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
static float WrapAngle(float v) {
    if (v >= 360.0f) {
        v -= 360.0f;
    }
    if (v < 0.0f) {
        v += 360.0f;
    }
    return v;
}

/* Wraps a color channel into [0, 1). */
static float WrapUnit(float v) {
    if (v >= 1.0f) {
        v -= 1.0f;
    }
    if (v < 0.0f) {
        v += 1.0f;
    }
    return v;
}

clSceneInterface *clItemViewer_Create(void) { return new clItemViewer; }

void clItemViewer::Destroy() { delete this; }

clItemViewer::~clItemViewer() {
    SAFE_DELETE(model);
}

/* Edits the selected field with the pedals, 0.1 a frame for the position, 3
 * degrees for the rotation, 0.01 for the scale and the background color; the
 * item number steps once every 10 frames, printing the old transform first.
 * Item 0 is never reached: stepping past the last coin wraps to 0, which the
 * next check turns back into the last coin (original_bugs.md). */
void clItemViewer::Update() {
    if (done == 1) {
        return;
    }
    InputPlayer *pad = GetInputManager()->GetPlayer(0);
    float pedal = pad->GetAccelerator() - pad->GetBrake();
    if (pad->IsPressed(INPUT_SERVICE)) {
        field++;
        if (field > FIELD_ITEM) {
            field = FIELD_POS_X;
        }
    }
    if (pad->IsPressed(INPUT_ITEM)) {
        showInfo = showInfo != 1;
    }
    if (pad->IsPressed(INPUT_CANCEL)) {
        done = 1;
    }
    if (printWait > 0) {
        printWait--;
    }
    if (pedal != 0.0f) {
        switch (field) {
        case FIELD_POS_X:
            pos[0] += 0.1f * pedal;
            break;
        case FIELD_POS_Y:
            pos[1] += 0.1f * pedal;
            break;
        case FIELD_POS_Z:
            pos[2] += 0.1f * pedal;
            break;
        case FIELD_ROT_X:
            rot[0] += 3.0f * pedal;
            rot[0] = WrapAngle(rot[0]);
            break;
        case FIELD_ROT_Y:
            rot[1] += 3.0f * pedal;
            rot[1] = WrapAngle(rot[1]);
            break;
        case FIELD_ROT_Z:
            rot[2] += 3.0f * pedal;
            rot[2] = WrapAngle(rot[2]);
            break;
        case FIELD_SCALE:
            scale += 0.01f * pedal;
            break;
        case FIELD_RED:
            color[0] += 0.01f * pedal;
            color[0] = WrapUnit(color[0]);
            break;
        case FIELD_GREEN:
            color[1] += 0.01f * pedal;
            color[1] = WrapUnit(color[1]);
            break;
        case FIELD_BLUE:
            color[2] += 0.01f * pedal;
            color[2] = WrapUnit(color[2]);
            break;
        case FIELD_ITEM:
            if (printWait <= 0) {
                printWait = 10;
                PrintTrans();
                item += pedal > 0.0f ? 1 : -1;
                if (item >= ITEM_NO_EQUIP + 2) {
                    item = 0;
                }
                if (item <= 0) {
                    item = ITEM_NO_EQUIP + 1;
                }
                LoadModel();
            }
            break;
        }
    }
    if (model) {
        float size = 0.02f * scale;
        model->SetPos(0.02f * pos[0], 0.02f * pos[1], 0.02f * pos[2]);
        model->SetRotation(MTXDegToRad(rot[0]), MTXDegToRad(rot[1]), MTXDegToRad(rot[2]));
        model->SetScale(size, size, size);
    }
}

/* Fills the screen with the background color, draws the model and, when
 * shown, the field list with a marker at the selected field. */
void clItemViewer::Draw() {
    ResCtrl sheet;
    sheet.FillScreen();
    sheet.SetColor(Color_PackRGBA((int)(255.0f * color[0]), (int)(255.0f * color[1]), (int)(255.0f * color[2]), 0xFF));
    sheet.DrawOnce(0);
    SpriteHandle_DrawSingleLayer(0);
    if (model) {
        model->Draw();
    }
    if (showInfo == 1) {
        TextRenderer *ctx = TextRenderer::GetInstance();
        TextManager text;
        text.color = 0xFFFFFFFF;
        text.SetPos(20.0f, 20.0f * field + 50.0f);
        text.SetText("ここ"); /* "here": marks the selected field */
        ctx->Draw(&text, 7);
        text.SetPos(50.0f, 50.0f);
        text.SetText("Pos   x=%3.1f", pos[0]);
        ctx->Draw(&text, 7);
        text.SetPos(50.0f, 70.0f);
        text.SetText("Pos   y=%3.1f", pos[1]);
        ctx->Draw(&text, 7);
        text.SetPos(50.0f, 90.0f);
        text.SetText("Pos   z=%3.1f", pos[2]);
        ctx->Draw(&text, 7);
        text.SetPos(50.0f, 110.0f);
        text.SetText("Rot   x=%3.1f", rot[0]);
        ctx->Draw(&text, 7);
        text.SetPos(50.0f, 130.0f);
        text.SetText("Rot   y=%3.1f", rot[1]);
        ctx->Draw(&text, 7);
        text.SetPos(50.0f, 150.0f);
        text.SetText("Rot   z=%3.1f", rot[2]);
        ctx->Draw(&text, 7);
        text.SetPos(50.0f, 170.0f);
        text.SetText("Scale  =%2.2f", scale);
        ctx->Draw(&text, 7);
        text.SetPos(50.0f, 190.0f);
        text.SetText("Color r=%1.2f", color[0]);
        ctx->Draw(&text, 7);
        text.SetPos(50.0f, 210.0f);
        text.SetText("Color g=%1.2f", color[1]);
        ctx->Draw(&text, 7);
        text.SetPos(50.0f, 230.0f);
        text.SetText("Color b=%1.2f", color[2]);
        ctx->Draw(&text, 7);
        text.SetPos(50.0f, 250.0f);
        text.SetText("Next Item");
        ctx->Draw(&text, 7);
    }
    SpriteHandle_DrawAllLayersThunk2();
}

/* Loads the model of the current item with its display transform from the
 * item table, or one of the two coin models after the items. */
void clItemViewer::LoadModel() {
    SAFE_DELETE(model);
    if (item < ITEM_NO_EQUIP) {
        stCSItemData *xform = Item_GetDisplayXform(item);
        float size = 0.02f * xform->scale;
        model = new clCSModel(ItemRes_GetModelPathByKey(item), 0);
        model->SetScreenScale(0.0f, 1.0f);
        model->SetScreenPos(320.0f, 240.0f);
        model->SetPos(0.02f * xform->pos.x, 0.02f * xform->pos.y, 0.02f * xform->pos.z);
        model->SetRotation(MTXDegToRad(xform->rot.x), MTXDegToRad(xform->rot.y), MTXDegToRad(xform->rot.z));
        model->SetScale(size, size, size);
        pos[0] = xform->pos.x;
        pos[1] = xform->pos.y;
        pos[2] = xform->pos.z;
        rot[0] = xform->rot.x;
        rot[1] = xform->rot.y;
        rot[2] = xform->rot.z;
        scale = xform->scale;
    } else {
        const ViewerEntry *entry = &g_itemViewerEntries[item - ITEM_NO_EQUIP];
        float size = 0.02f * entry->xf.scale;
        model = new clCSModel(entry->file, 0);
        model->SetScreenScale(0.0f, 1.0f);
        model->SetScreenPos(320.0f, 240.0f);
        model->SetPos(0.02f * entry->xf.pos.x, 0.02f * entry->xf.pos.y, 0.02f * entry->xf.pos.z);
        model->SetRotation(MTXDegToRad(entry->xf.rot.x), MTXDegToRad(entry->xf.rot.y), MTXDegToRad(entry->xf.rot.z));
        model->SetScale(size, size, size);
        pos[0] = entry->xf.pos.x;
        pos[1] = entry->xf.pos.y;
        pos[2] = entry->xf.pos.z;
        rot[0] = entry->xf.rot.x;
        rot[1] = entry->xf.rot.y;
        rot[2] = entry->xf.rot.z;
        scale = entry->xf.scale;
    }
}

/* Prints the current transform for pasting into the item table. Inlined
 * into Update and dropped by the linker; it is generated first (last in the
 * file under -inline deferred), which is why its strings start the pool
 * ahead of Draw's. An inference from the string order, not a fakematch. */
void clItemViewer::PrintTrans() {
    DebugPrintf("\n");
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
