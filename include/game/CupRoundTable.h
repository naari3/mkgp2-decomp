#ifndef GAME_CUPROUNDTABLE_H
#define GAME_CUPROUNDTABLE_H

/* The cup round table: a stateless singleton whose getters read
 * CupRoundParamTable[cup - 1][round]. */
class CupRoundTable {
public:
    unsigned char unused;

    int GetReverse(int cup, int roundIndex);
    int GetVariant(int cup, int roundIndex);
    int GetLongRound(int cup, int roundIndex);
    static void Destroy(void);
    static CupRoundTable *GetInstance(void);
};

#endif /* GAME_CUPROUNDTABLE_H */
