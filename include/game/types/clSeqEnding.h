#ifndef GAME_TYPES_CLSEQENDING_H
#define GAME_TYPES_CLSEQENDING_H

#include "game/GameIds.h"
#include "game/types/clJobRunner.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/types/clSceneInterface.h"
#include "game/clGame.h"
#include "game/clCSSceneCreators.h"
#include "game/SpriteHandle.h"
#include "game/sprite/Sprite.h"

/* One of the three game modes of main.cpp, which includes
 * this file after its helpers (input_state, DEMOPuts, ...). Every function
 * here goes to this file's own .text under -sym on. */

struct clSeqEnding : clJobRunner {
    virtual ~clSeqEnding()
    {
        teSingleton<clMenuInput>::DeleteInstance();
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
            return FLOWJUMP_MENU;
        }
        return FLOWJUMP_STAY;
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
        if (teSingleton<clMenuInput>::GetInstance() == 0) new clMenuInput;
        g_characterId = CHARA_MARIO;
        scene = clCSSceneEnding_Create(0);
    }
};

extern "C" clJobRunner *GameMode_Ending_Ctor(void)
{
    return new clSeqEnding;
}

#endif
