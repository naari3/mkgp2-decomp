#ifndef GAME_TYPES_CLGAMEWORLD_H
#define GAME_TYPES_CLGAMEWORLD_H

/* Keyless pure base of the race worlds (clGameSingle, clGameBattle): every
 * TU that constructs one emits its table and inline destructor. */
class clGameWorld {
public:
    clGameWorld() {}
    virtual ~clGameWorld() {}
    virtual int Update() = 0;
    virtual void Draw() = 0;
};

#endif /* GAME_TYPES_CLGAMEWORLD_H */
