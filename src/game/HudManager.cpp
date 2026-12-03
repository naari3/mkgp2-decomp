/*
 * HUD manager part factory and draw passes @ 0x80253294..0x80253658.
 *
 * The manager (see HUD_Init.c) owns a FlowSceneList at +0x00 and 23 HUD
 * part slots at +0x10. CreatePart builds the part for one slot, DrawMasked
 * draws the parts selected by a bit mask, DrawAll draws everything.
 */

#include "game/HudManager.h"

extern "C" {
extern int g_gameMode;
HudPart *EnemyFace_Create(int mode, int layer);
HudPart *clLapDisp_Create(int mode, int layer);
HudPart *clRnkDisp_Create(int layer);
HudPart *clRecDisp_Create(int mode, int layer);
HudPart *clTimDisp_Create(int layer);
HudPart *clCoinDisp_Create(int layer);
HudPart *clTitleDisp2_Create(int layer);
HudPart *clCrsDisp_Create(int mode, int layer);
HudPart *clFRnkDisp_Create(int layer);
HudPart *clMrrDisp2_Create(int layer);
HudPart *clNameDisp_Create(int layer);
HudPart *clNoDisp_Create(int layer);
unsigned char ServiceEnable_Get(void);
unsigned char ServiceValue_Get(void);
unsigned char Sci2Card_GetByteFlag1224(void);
clMnTaskInterface *FlowSceneList_Find(FlowSceneList *list, int id);
void SpriteHandle_DrawLayerMask(int flags);
void SpriteHandle_DrawSingleLayer(int mode);
void clCSResultGP_DrawModels(clMnTaskInterface *task);
void SpriteHandle_DrawAllLayersThunk2(void);
}

HudPart *HudManager::CreatePart(int idx, unsigned char force) {
    int gm = g_gameMode;
    switch (idx) {
    case 0:
        if (force) {
            return EnemyFace_Create(mode, 0);
        }
        if (gm == 2) {
            return EnemyFace_Create(mode, 0);
        }
        return 0;
    case 6:
        return clTimDisp_Create(1);
    case 3:
        return clLapDisp_Create(gm, 1);
    case 5:
        return clRecDisp_Create(gm, 1);
    case 1:
        return 0;
    case 2:
        return 0;
    case 10:
        return clCrsDisp_Create(gm, 1);
    case 11:
        if (force) {
            return clFRnkDisp_Create(1);
        }
        return clFRnkDisp_Create(1);
    case 4:
        if (force) {
            return clRnkDisp_Create(1);
        }
        if (gm == 1) {
            return 0;
        }
        return clRnkDisp_Create(1);
    case 7:
        return 0;
    case 8:
        return clCoinDisp_Create(1);
    case 9:
        if (ServiceEnable_Get() && !ServiceValue_Get()) {
            if (Sci2Card_GetByteFlag1224()) {
                return clTitleDisp2_Create(1);
            }
            return 0;
        }
        return 0;
    case 12:
        if (force) {
            return clMrrDisp2_Create(1);
        }
        if (gm == 1) {
            return 0;
        }
        return clMrrDisp2_Create(1);
    case 21:
        return clNameDisp_Create(4);
    case 22:
        return clNoDisp_Create(4);
    }
    return 0;
}

void HudManager::DrawMasked(unsigned int mask) {
    int flags;
    for (int i = 0; i < 23; i++) {
        if ((mask & (1 << i)) && parts[i]) {
            parts[i]->Draw();
        }
    }
    flags = 0;
    if (mask & 1) {
        flags |= 1;
    }
    if (mask & 0x601FFE) {
        flags |= 2;
    }
    if (mask & 0xEE000) {
        flags |= 0x10;
    }
    SpriteHandle_DrawLayerMask(flags);
    if (mask & 0x10000) {
        clMnTaskInterface *t = FlowSceneList_Find(list.p, 0x10);
        if (t && t->CanDraw()) {
            t->Draw();
            switch (style) {
            case 0:
                SpriteHandle_DrawSingleLayer(5);
                clCSResultGP_DrawModels(t);
                SpriteHandle_DrawSingleLayer(6);
                break;
            case 2:
                SpriteHandle_DrawSingleLayer(5);
                SpriteHandle_DrawSingleLayer(6);
                break;
            case 1:
            default:
                SpriteHandle_DrawSingleLayer(5);
                SpriteHandle_DrawSingleLayer(6);
                break;
            }
        }
    }
}

void HudManager::DrawAll() {
    for (int i = 0; i < 23; i++) {
        if (parts[i]) {
            parts[i]->Draw();
        }
    }
    list.p->Draw();
    SpriteHandle_DrawAllLayersThunk2();
}
