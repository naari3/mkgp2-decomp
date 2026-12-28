#ifndef GAME_TYPES_CLRUBSTAR_H
#define GAME_TYPES_CLRUBSTAR_H

extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}

struct clFloatCounter;
struct SpriteBox;
struct TextManager;
struct KartDriver;

/* The star shown when the roulette hands the kart an item,
 * KartDriver::rubStar (clRubStar.cpp). */
struct clRubStar {
    virtual ~clRubStar();
    unsigned char active;
    unsigned char hold;
    unsigned char hidden;
    std::auto_ptr<clFloatCounter> fader;
    SpriteBox *sprites[2];
    TextManager *text;
    KartDriver *kart;
    int timer;
    int item;
    clRubStar();
    void OnItem(int id, KartDriver *k);
    void Update();
    void Refresh();

    void Restart();
};

#endif /* GAME_TYPES_CLRUBSTAR_H */
