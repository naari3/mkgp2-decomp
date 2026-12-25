#ifndef GAME_TYPES_ITEMHOLDERS_H
#define GAME_TYPES_ITEMHOLDERS_H

/* The two multi-model items of the accolade and showcase screens: the three
 * shells and the pump with its stand. clCSSceneAccolade.cpp has their
 * members; the constructors are linked as ItemTrio_Init and PumpPair_Init
 * (tools/extab_user_renames.json). */
struct clCSModel;

struct PairHolder {
    int layer;  /* PreviewModel_Queue layer */
    clCSModel *parts[2];
    PairHolder(int layer, float x, float y, float s);
    ~PairHolder();
    void SetAlpha(float alpha);
    void Queue();
    void Update();
};

struct TripleHolder {
    int layer;  /* PreviewModel_Queue layer */
    clCSModel *parts[3];
    TripleHolder(int layer, float x, float y, float s);
    ~TripleHolder();
    void SetAlpha(float alpha);
    void Queue();
    void Update();
};

#endif /* GAME_TYPES_ITEMHOLDERS_H */
