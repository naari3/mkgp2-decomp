#include "game/types/c_region.h"
C_REGION_BEGIN
/* Tornado visual controller. Its fragments follow the target text order. */
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* Constants shared by the effect's animation and render functions. */
extern const float lbl_806D28C8; /* 0.0f */
extern const float lbl_806D28CC; /* 1.0f */
extern const float lbl_806D28D0;
extern const float lbl_806D28F8;
extern unsigned int TornadoEffect_rodata_802EDC30[];
#define TE_PTR(p, o) (*(void **)((char *)(p) + (o)))
#define TE_SPAWN_POS (*(const Vec *)TornadoEffect_rodata_802EDC30)
void DrawEffect_SetBytePairD4D5(void *, signed char, signed char);
void DrawEffect_SetByte10C(void *, int);
unsigned int Terrain_ApplyCup2FlagPatch(unsigned int);
int Terrain_FlagsToTypeId(unsigned int);
float Saturate_Double(float, float, float);
#ifdef __MWERKS__
void *DrawEffect_SpawnWithDescriptor(int, Vec);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
struct DrawEffect;
extern struct DrawEffect *DrawEffect_SpawnWithDescriptor(unsigned char type, const Vec *pos);
static inline struct DrawEffect *DrawEffect_SpawnWithDescriptor_ByValue(unsigned char type, Vec pos)
{
    return DrawEffect_SpawnWithDescriptor(type, &pos);
}
#define DrawEffect_SpawnWithDescriptor DrawEffect_SpawnWithDescriptor_ByValue
#endif
void Object_RenderJObjTree(void *, int);

C_REGION_END
#pragma cplusplus on
typedef struct TornadoEffect TornadoEffect;
struct TEVec3 {
    float x, y, z;
    TEVec3() {}
    ~TEVec3();
};

struct TornadoEffect {
    unsigned char mode;
    int characterId;
    unsigned char tireEffectsEnabled;
    /* These four-byte slots are also used by the GameCube-format callers. */
    int xC;
    int x10;
    int x14;
    float wheelHeight;
    float modelMatrix[16];
    TEVec3 matrixRow;
    float localMatrix[16];
    int xA8;
    float steer;
    float initialTireStrength;
    unsigned char fullTireStrength;
    float tireStrength;
    float tireRate;
    unsigned char suppressTireEffect;
    float pendingTireStrength;
    int leftTerrainType;
    int rightTerrainType;
    unsigned char flagD0, flagD1, warpTransit;
    int scaleMode;
    char padD8[8];
    TEVec3 targetScale;
    TEVec3 scale;
    unsigned char flagF8;
    float valueFC;
    int renderFrames;
    int wheelScaleMode;
    float targetWheelScale;
    float wheelScale;
    float wheelScaleStep;
    float spinAngle;
    float previousSpinAngle;
    float targetLean;
    float lean;
    int visualState;
    int secondaryVisualState;
    unsigned char drawSpecialEffect;
    int visualStateFrames;
    int secondaryVisualStateFrames;
    int itemCooldown;
    int warpFrames;
    int shadowAreaFrames;
    int scaleChange;
    int wheelScaleChange;
    int primaryItem;
    int secondaryItem;
    TornadoEffect(unsigned char a, int b, float x, float y, int c, unsigned char d, float z);
};

#pragma cplusplus off

#include "tornado_fragments/auto_TornadoEffect_InitDe_text.inc"
#include "tornado_fragments/auto_TornadoEffect_Ctor_text.inc"
C_REGION_BEGIN
#include "tornado_fragments/auto_TornadoEffect_Render_text.inc"
#include "tornado_fragments/auto_TornadoEffect_Submit_text.inc"
#include "tornado_fragments/auto_TornadoEffect_Tick_text.inc"
#include "tornado_fragments/auto_TornadoEffect_Trigge_text.inc"
#include "tornado_fragments/KartBody.inc"
#include "tornado_fragments/auto_TornadoEffect_SetCol_text.inc"
#include "tornado_fragments/auto_03_8005778C_text.inc"
#include "tornado_fragments/auto_TornadoEffect_SetFla_text.inc"
#include "tornado_fragments/auto_TornadoEffect_SetSca_text.inc"
#include "tornado_fragments/auto_TireEffect_ResetSpin_text.inc"
#include "tornado_fragments/auto_03_800578C4_text.inc"
#include "tornado_fragments/auto_fn_80057960_text.inc"
#include "tornado_fragments/auto_03_800579D8_text.inc"
#include "tornado_fragments/auto_TornadoEffect_Compos_text.inc"
#include "tornado_fragments/auto_03_80058510_text.inc"
#include "tornado_fragments/auto_TornadoEffect_ApplyI_text.inc"
#include "tornado_fragments/auto_TornadoEffect_ApplyI_text_1.inc"
#include "tornado_fragments/auto_TornadoEffect_ApplyI_text_2.inc"
#include "tornado_fragments/auto_03_80058DDC_text.inc"

/* The linked deleting destructor and exception record are owned by StrPcb.c.
 * fakematch (exception layout): this TU's weak copy is defined after the
 * controller functions so that it is emitted last; its exception record is
 * dropped at link time. Natural: an empty inline destructor in TEVec3 itself
 * (emitted in front of the controller functions instead). */
C_REGION_END
#pragma cplusplus on
inline TEVec3::~TEVec3() {}
