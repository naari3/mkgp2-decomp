#ifndef GAME_TYPES_COINCOUNTER_H
#define GAME_TYPES_COINCOUNTER_H

/*
 * The coin / credit counter of the card and continue screens: shows the
 * credits of one CreditMgr slot in a window. 0x10 bytes; the methods are in
 * game/ContinueScene*.cpp (CoinCounter_Update, _Draw, _Show, _dtor; the
 * constructor is fn_8024E2A4).
 */
struct CoinWindow;

struct CoinCounter {
    int slot;           /* CreditMgr slot */
    int timer;
    unsigned char done; /* the window has finished its animation */
    CoinWindow *window;
    CoinCounter(int s);
    ~CoinCounter();
    void Update();
    void Draw();
    void Show();
};

#endif /* GAME_TYPES_COINCOUNTER_H */
