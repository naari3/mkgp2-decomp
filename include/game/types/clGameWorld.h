#ifndef GAME_TYPES_CLGAMEWORLD_H
#define GAME_TYPES_CLGAMEWORLD_H

/* Keyless pure base of the race worlds (clGameSingle, clGameBattle): every
 * TU that constructs one emits its table and inline destructor. */
class clGameWorld {
public:
    clGameWorld() {}
    virtual ~clGameWorld() {}
#if defined(CLGAMEWORLD_VTABLE_ELSEWHERE) && defined(__MWERKS__)
    /* The unit's weak copy of the table was dropped at link (the VS mode
     * unit's is kept); an out-of-line key keeps CodeWarrior from emitting
     * it. */
    virtual int Update();
#else
    virtual int Update() = 0;
#endif
    virtual void Draw() = 0;
};

#endif /* GAME_TYPES_CLGAMEWORLD_H */
