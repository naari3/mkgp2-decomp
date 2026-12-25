#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
/*
 * 0x80224ECC..0x802253EC: fade-in/out banner scene (vtable __vt__16clCSSceneGetRace,
 * base clSceneInterface __vt__16clSceneInterface). Fades the screen in, shows a sprite
 * for up to two seconds (or until the button is pressed) and fades out.
 */

#include "game/types/size_t.h"
#include "game/types/ResCtrl.h"
extern "C++" {
void *operator new(size_t size);
void operator delete(void *p) throw();
}

#include "game/types/InputState.h"

#include "game/types/Sprite.h"

#include "game/types/SpritePairOwner.h"

#include "game/types/RoundResult.h"

extern "C" {
#include "game/MenuInput.h"
#include "game/clGame.h"
#include "game/CreditMgr.h"
#include "game/types/SpriteResourceId.h"
void Sprite_CreateOnce(Sprite **out, const SpriteResourceId *resource, int enabled, float x, float y);
int SpriteHandle_CreateDefault(ResCtrl *ctrl, int layer);
void SpriteHandle_Destroy(int sprite);
void SpriteHandle_SetCornerAlpha(int sprite, int alpha);
void SpriteHandle_RecomputeCull(int sprite);
}

static inline void DeleteSprite(Sprite *&s) {
    if (s) {
        delete s;
        s = 0;
    }
}

#include "game/MenuInput.h"

#include "game/types/clSceneInterface.h"

struct clCSSceneGetRace : clSceneInterface {
    /* state: Update's steps; a scene with nothing to show starts at
     * FADE_OUT, already done */
    enum State {
        STATE_FADE_IN = 0,
        STATE_SHOW_IN = 1,
        STATE_SHOW = 2,       /* until a press or 120 frames */
        STATE_SHOW_OUT = 3,
        STATE_FADE_OUT = 4
    };
    SpritePairOwner *obj;
    int xc;
    int timer;
    int state;
    Sprite *spr[1];
    int fade;
    clCSSceneGetRace();
    ~clCSSceneGetRace();
    void Destroy();
    void Update();
    void Draw();
};

