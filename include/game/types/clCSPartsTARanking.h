#ifndef GAME_TYPES_CLCSPARTSTARANKING_H
#define GAME_TYPES_CLCSPARTSTARANKING_H

#include "game/sprite/Sprite.h"
#include "game/types/clCSPartsInerface.h"
#include "game/types/SpriteAnimSample.h"

/* The time-attack ranking panel (game/clCSPartsTARanking.cpp): 0xD0 bytes.
 * vec holds its rows, reverseMark the
 * mark of a reverse round. */
#include <vector>
#include <memory>

namespace nsMenuUtil { struct clMenuNode; }
struct Sprite;
struct ReverseMark;
extern "C" {
extern const short g_taRankingColumnNodes[];
}

/* The time attack ranking board (clCSPartsTARanking.cpp). */
struct clCSPartsTARanking : clCSPartsInerface {
    /* state: Start slides the rows in, Close slides them out and sets done. */
    enum State {
        STATE_HIDDEN = 0,
        STATE_OPEN = 1,
        STATE_SHOWN = 2,
        STATE_CLOSE = 3
    };
    unsigned char visible;
    float timer;
    int state; /* State */
    unsigned char done;
    float xs[0x26];
    std::vector<nsMenuUtil::clMenuNode *> vec;
    std::auto_ptr<ReverseMark> reverseMark;
    virtual ~clCSPartsTARanking();
    virtual void Start();
    virtual void Close();
    virtual void Update();
    virtual void Draw();
    clCSPartsTARanking();
    clCSPartsTARanking(int, int, int); /* the ints are not read; clCSSceneTest passes 1, 0, 0 */
    void AdjustColumns();
    void Show();
    void LoadColumns(Sprite *s) {
        for (int i = 0; i < 0x26; i++) {
            SpriteAnimSample info;
            s->Sample(g_taRankingColumnNodes[i], &info);
            xs[i] = info.x;
        }
    }
};

#endif /* GAME_TYPES_CLCSPARTSTARANKING_H */
