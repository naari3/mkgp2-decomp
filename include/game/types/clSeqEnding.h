#include "game/GameIds.h"
#ifndef GAME_TYPES_CLSEQENDING_H
#define GAME_TYPES_CLSEQENDING_H

/* One of the three game modes of GameMode_TitleSelect.cpp, which includes
 * this file after its helpers (input_state, DEMOPuts, ...). Every function
 * here goes to this file's own .text under -sym on. */

struct clSeqEnding : clJobRunner {
    virtual ~clSeqEnding()
    {
        delete (InputStateObject *)g_pInputState;
        g_pInputState = 0;
        delete scene;
    }
    virtual int Update()
    {
        SprSlot_ClearAll();
        switch (state) {
        case 0:
            state++;
            break;
        case 1:
            scene->Update();
            if (scene->done == 1) {
                state++;
            }
            break;
        case 2:
            return -4;
        }
        return -2;
    }
    virtual void Draw()
    {
        scene->Draw();
        SpriteHandle_DrawAllLayersThunk2();
    }
    int state;
    clSceneInterface *scene;
    clSeqEnding() {
        state = 0;
        scene = 0;
        if (input_state() == 0) CreateInputState();
        g_characterId = CHARA_MARIO;
        scene = clCSSceneEnding_Create(0);
    }
};

extern "C" clSeqEnding *GameMode_CharacterSelect_Ctor(void)
{
    return new clSeqEnding;
}

#endif
