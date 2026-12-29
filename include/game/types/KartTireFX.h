#ifndef GAME_TYPES_KARTTIREFX_H
#define GAME_TYPES_KARTTIREFX_H

/* Per-kart tire model (KartTireFX.cpp): the tire, grid and wheel-rotation
 * joints of each gear stage. */
#include "game/types/Vec.h"
#include "game/types/HSD_JObj.h"
#include "game/types/clNormal3D.h"

/* Which tire the wheels of one side show (KartTireFX::SetLeftStage,
 * SetRightStage, SetStage; ItemEffectBus::Commit picks it from
 * the item effect). */
enum KartTireStage {
    TIRE_STAGE_NORMAL = 0,
    TIRE_STAGE_KAKU = 1,      /* square tires (ITEMFX_KAKUKAKU_TIYA) */
    TIRE_STAGE_OIL = 2,       /* ITEMFX_OIL */
    TIRE_STAGE_PUNK = 3,      /* punctured, one side (ITEMFX_PUNCTURE) */
    TIRE_STAGE_SNOW = 4       /* ITEMFX_YUKI_GUMO */
};

class KartTireFX {
public:
    KartTireFX(int characterId, int kartType, HSD_JObj *srcFL, HSD_JObj *srcFR, HSD_JObj *srcRL,
               HSD_JObj *srcRR);
    ~KartTireFX();

    unsigned char loaded; /* 0x00 */
    float frontSpin;      /* 0x04: X rotation of the front wheel joints */
    float rearSpin;       /* 0x08: X rotation of the rear wheel joints */
    Vec scale;           /* 0x0C: wheel scale at stage 0 (g_kartTireScaleByCharacter) */
    int leftStage;        /* 0x18: enum KartTireStage */
    int rightStage;       /* 0x1C */
    clNormal3D *model;    /* 0x20 */
    HSD_JObj *src[4];     /* 0x24 */
    HSD_JObj *kakuTireFL; /* 0x34 */
    HSD_JObj *kakuTireFR; /* 0x38 */
    HSD_JObj *kakuTireRL; /* 0x3C */
    HSD_JObj *kakuTireRR; /* 0x40 */
    HSD_JObj *oilTireFL; /* 0x44 */
    HSD_JObj *oilTireFR; /* 0x48 */
    HSD_JObj *oilTireRL; /* 0x4C */
    HSD_JObj *oilTireRR; /* 0x50 */
    HSD_JObj *oilGridFL; /* 0x54 */
    HSD_JObj *oilGridFR; /* 0x58 */
    HSD_JObj *oilGridRL; /* 0x5C */
    HSD_JObj *oilGridRR; /* 0x60 */
    HSD_JObj *nomalTireFL; /* 0x64 */
    HSD_JObj *nomalTireFR; /* 0x68 */
    HSD_JObj *nomalTireRL; /* 0x6C */
    HSD_JObj *nomalTireRR; /* 0x70 */
    HSD_JObj *tiresetFL; /* 0x74 */
    HSD_JObj *tiresetFR; /* 0x78 */
    HSD_JObj *tiresetRL; /* 0x7C */
    HSD_JObj *tiresetRR; /* 0x80 */
    HSD_JObj *rotFL; /* 0x84 */
    HSD_JObj *rotFR; /* 0x88 */
    HSD_JObj *rotRL; /* 0x8C */
    HSD_JObj *rotRR; /* 0x90 */
    HSD_JObj *punkTireFL; /* 0x94 */
    HSD_JObj *punkTireFR; /* 0x98 */
    HSD_JObj *punkTireRL; /* 0x9C */
    HSD_JObj *punkTireRR; /* 0xA0 */
    HSD_JObj *punkGridFL; /* 0xA4 */
    HSD_JObj *punkGridFR; /* 0xA8 */
    HSD_JObj *punkGridRL; /* 0xAC */
    HSD_JObj *punkGridRR; /* 0xB0 */
    HSD_JObj *snowTireFL; /* 0xB4 */
    HSD_JObj *snowTireFR; /* 0xB8 */
    HSD_JObj *snowTireRL; /* 0xBC */
    HSD_JObj *snowTireRR; /* 0xC0 */
    int ApplyAndRender();
    void SetFrontSpin(float value);
    void SetRearSpin(float value);
    void AddSpin(float delta);
    void AddFrontSpin(float delta);
    void AddRearSpin(float delta);
    void SetStage(int stage);
    void SetLeftStage(int stage);
    void SetRightStage(int stage);
    unsigned char ResolveJoints(int characterId, int kartType);
    void ShowGearStageJObjs();
    void ShowPart(HSD_JObj *part);
    void HidePart(HSD_JObj *part);
};

#endif /* GAME_TYPES_KARTTIREFX_H */
