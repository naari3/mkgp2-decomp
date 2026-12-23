#ifndef GAME_TYPES_CLCSPARTSTARANKING_H
#define GAME_TYPES_CLCSPARTSTARANKING_H

#include "game/sprite/Sprite.h"

/* The time-attack ranking panel (game/clCSPartsTARanking.cpp): 0xD0 bytes.
 * vec holds its rows (MenuNodeVector.h's std::vector stand-in), cursor the
 * highlight sprite (Cursor is defined by the .cpp). */
#include "game/types/clCSPartsInerface.h"
#include "game/types/MenuNodeVector.h"
#include "game/types/SpriteNodeInfo.h"

namespace nsMenuUtil { struct clMenuNode; }
struct Sprite;
struct Cursor;
extern "C" {
extern const short g_taRankingColumnNodes[];
}

struct clCSPartsTARanking : clCSPartsInerface {
    unsigned char visible;
    float timer;
    int state;
    unsigned char done;
    float xs[0x26];
    PtrVector<nsMenuUtil::clMenuNode *> vec;
    ScopedPtr<Cursor> cursor;
    virtual ~clCSPartsTARanking();
    virtual void Start();
    virtual void Close();
    virtual void Update();
    virtual void Draw();
    clCSPartsTARanking();
    clCSPartsTARanking(int a, int b, int c);
    void AdjustColumns();
    void LoadColumns(Sprite *s) {
        for (int i = 0; i < 0x26; i++) {
            SpriteNodeInfo info;
            SpriteAnim_Sample(s, g_taRankingColumnNodes[i], (struct SpriteAnimSample *)&info);
            xs[i] = info.x;
        }
    }
};

#endif /* GAME_TYPES_CLCSPARTSTARANKING_H */
