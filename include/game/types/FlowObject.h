#ifndef GAME_TYPES_FLOWOBJECT_H
#define GAME_TYPES_FLOWOBJECT_H

class FlowObject {
public:
    virtual int Update(); /* Scene_Update: the next flow index, -2 to stay */
    virtual void Draw();  /* Scene_Draw */
    virtual ~FlowObject();
};

#endif /* GAME_TYPES_FLOWOBJECT_H */
