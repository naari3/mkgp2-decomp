#ifndef GAME_TYPES_FLOWOBJECT_H
#define GAME_TYPES_FLOWOBJECT_H

class FlowObject {
public:
    virtual void Init();
    virtual void Draw();  /* Scene_Draw */
    virtual ~FlowObject();
};

#endif /* GAME_TYPES_FLOWOBJECT_H */
