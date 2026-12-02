#ifndef GAME_TYPES_POPUPROOT_H
#define GAME_TYPES_POPUPROOT_H

struct PopupRoot {
    virtual ~PopupRoot() {}
    virtual void Finish() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
    virtual void _keyR();
    unsigned int id;
    int wait;
    int finishState;
    PopupRoot(int id_) : id(id_), wait(0), finishState(0) {}
    bool CanDraw() {
        if (wait > 0) {
            wait--;
            return 0;
        }
        if (finishState == 1) {
            finishState = 2;
        }
        return finishState <= 0;
    }
    bool CanUpdate() {
        if (wait > 0) {
            return 0;
        }
        return finishState <= 0;
    }
};

#endif /* GAME_TYPES_POPUPROOT_H */
