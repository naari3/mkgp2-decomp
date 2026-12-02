#ifndef GAME_TYPES_CLCPOPTASKS_H
#define GAME_TYPES_CLCPOPTASKS_H

/* Real task interfaces used by the card popups. */
struct clYTaskInterface {
    virtual ~clYTaskInterface() {}
    unsigned int id;
    int wait;
    int finishState;
    clYTaskInterface(int id_) : id(id_), wait(0), finishState(0) {}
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

struct clCTaskInterface : clYTaskInterface {
    clCTaskInterface(int id_) : clYTaskInterface(id_) {}
    virtual ~clCTaskInterface() {}
    virtual void Finish() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
};

/* Use the existing task-list declarations with their canonical task type. */
#define GAME_TYPES_POPUPROOT_H
#define GAME_TYPES_POPUPTASK_H
typedef clYTaskInterface PopupRoot;
typedef clCTaskInterface PopupTask;

#endif
