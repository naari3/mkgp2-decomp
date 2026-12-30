#ifndef GAME_TYPES_KARTDRIVER_H
#define GAME_TYPES_KARTDRIVER_H

#include "game/types/Vec.h"
#include "game/MathLib.h"

struct HomingMarker;
struct ISESlot;
struct ItemUseStats;
struct RearTargetPicker;
struct HSD_JObj;
struct clHitReaction;
struct ItemEffectBus;
struct clFAllDisp;
struct clNormal3D;
struct KartTireFX;

/* What KartDriver::Render / KartDriver::RenderTimed draw: everything, or one
 * part, so that a caller can draw the parts in separate passes (car.cpp
 * draws the driver, the kart body with the reflection offset, then the
 * tyres). */
enum KartRenderPass {
    KART_RENDER_ALL = 0,
    KART_RENDER_KART_AND_DRIVER = 1,  /* no tyre effect */
    KART_RENDER_TIRES = 2,
    KART_RENDER_DRIVER = 3,  /* driver, accessory, ponytail */
    KART_RENDER_KART = 4
};

/* How far the held item's effect is (KartDriver::effectPhase). */
enum ItemEffectPhase {
    EFFECTPHASE_WAITING, /* for the animation's frame */
    EFFECTPHASE_RUNNING,
    EFFECTPHASE_DONE
};

/* What the bazooka (KartDriver::ShowCannonAmmo) is loaded with. */
enum CannonAmmo {
    CANNONAMMO_BANANA,
    CANNONAMMO_POISON_BANANA,
    CANNONAMMO_DASH_MUSHROOM,
    CANNONAMMO_KILLER
};

/* A kart and its driver: the models, the item and hit state, the effects
 * and sounds attached to it (KartDriver::InitFull, KartItem.cpp). Members
 * are named as far as some unit reads them; the rest is padding. */
typedef struct KartDriver KartDriver;
struct KartDriver {
    /* 0x000 */ struct clNormal3D *model;
    /* 0x004 */ struct clNormal3D *lodMid;
    /* 0x008 */ struct clNormal3D *lodFar;
    /* 0x00C */ struct clNormal3D *driver;
    /* 0x010 */ struct clNormal3D *animation;
    /* 0x014 */ struct clNormal3D *other;
    /* 0x018 */ struct clNormal3D *shadow;  /* mario_shadow_dat model (far table for modes 2/3) */
    /* 0x01C */ struct clNormal3D *accessory;
    /* 0x020 */ struct clNormal3D *ponytail;  /* Peach only: sPeachPonytailModel */
    /* 0x024 */ struct clNormal3D *parts[49];
    /* 0x0E8 */ struct HSD_JObj *wheel[4];
    /* 0x0F8 */ struct HSD_JObj *ground[4];
    /* 0x108 */ struct HSD_JObj *barJoint;  /* Mametchi kart bar joint (modes 2/3) */
    /* 0x10C */ struct HSD_JObj *engine;
    /* 0x110 */ struct HSD_JObj *body;
    /* 0x114 */ struct HSD_JObj *mufflerL;
    /* 0x118 */ struct HSD_JObj *mufflerR;
    /* 0x11C */ struct HSD_JObj *handNull;
    /* 0x120 */ struct HSD_JObj *teresa;
    /* 0x124 */ struct HSD_JObj *info;
    /* 0x128 */ struct HSD_JObj *head;
    /* 0x12C */ struct HSD_JObj *fireJoint;  /* Bowser only: chara_koopa_fire_null_joint */
    /* 0x130 */ struct HSD_JObj *handGoo;
    /* 0x134 */ struct HSD_JObj *handPa;
    /* 0x138 */ struct HSD_JObj *handFinJoint;  /* chara_mario_hand_fin_joint (none for the special karts) */
    /* 0x13C */ struct HSD_JObj *bazookaItemJoint;  /* joints of the accessory model item_bazooka.dat */
    /* 0x140 */ struct HSD_JObj *bazookaBananaJoint;
    /* 0x144 */ struct HSD_JObj *bazookaPoisonBananaJoint;
    /* 0x148 */ struct HSD_JObj *bazookaDashMushroomJoint;
    /* 0x14C */ struct HSD_JObj *bazookaKillerJoint;
    /* 0x150 */ struct HSD_JObj *ponytailJoint;  /* Peach only; nonzero also enables drawing ponytail */
    /* 0x154 */ struct HSD_JObj *positionJoint;  /* mario_cart_position_joint (modes 2/3) */
    /* 0x158 */ struct HSD_JObj *headHappyJoint;  /* Mametchi head variants, shown/hidden by face */
    /* 0x15C */ struct HSD_JObj *headNormalJoint;
    /* 0x160 */ struct HSD_JObj *headSadJoint;
    /* 0x164 */ struct HSD_JObj *suspensionJoint;  /* Waluigi kart suspension (modes 2/3) */
    /* 0x168 */ struct HSD_JObj *propellerJoint;  /* Monster kart; spun through baseRotZ */
    /* 0x16C */ struct HSD_JObj *wingJoint;  /* Monster kart wing */
    /* 0x170 */ float baseRotZ;
    /* 0x174 */ unsigned char showAccessory;
    /* 0x178 */ int equipTimer;  /* the equip timer KartDriver::UpdateEquipped counts down */
    /* 0x17C */ float (*matrixSource)[4];
    /* 0x180 */ float matrix[3][4];  /* KartDriver::ItemStateMachine's world matrix copy */
    /* 0x1B0 */ int gapToNext;  /* path nodes behind the human kart one place ahead (VS, clGameBattle); nothing reads it */
    /* 0x1B4 */ int gapToLeader;  /* path nodes behind the leading human kart (VS, clGameBattle); car.cpp's boost blend reads it */
    /* 0x1B8 */ int wallHitTimer;
    /* 0x1BC */ int humanRank;  /* place among the human karts (VS) */
    /* 0x1C0 */ float steering;  /* 0x1C0..0x1F0: the animation state of KartDriver::ItemStateMachine (KartItem.cpp) */
    /* 0x1C4 */ float smoothSteering;
    /* 0x1C8 */ float turnBlend;
    /* 0x1CC */ float animSpeed;  /* added to the item timers each tick */
    /* 0x1D0 */ float inBlendStep;
    /* 0x1D4 */ float inBlend;
    /* 0x1D8 */ float outBlendStep;  /* the jump gauge scales it by its step (clCGameDN) */
    /* 0x1DC */ float outBlend;  /* set when the equip timer runs out (KartDriver::UpdateEquipped) */
    /* 0x1E0 */ float animFrame;  /* GabyouItem takes it as the hand animation frame (60 per cycle); the item effect stages advance it by animSpeed */
    /* 0x1E4 */ float frameEnd;  /* 60 at Init; animFrame + 2 when an item stage starts */
    /* 0x1E8 */ int visible;  /* -1 at Init */
    /* 0x1EC */ int previousState;  /* enum KartAnimId, the animation before currentState */
    /* 0x1F0 */ int currentState;  /* enum KartAnimId (SetAnimState) */
    /* 0x1F4 */ int slot;
    /* 0x1F8 */ int chara;
    /* 0x1FC */ unsigned char pad_1FC[0x8];
    /* 0x204 */ unsigned char animLoop;  /* SetAnimState */
    /* 0x205 */ unsigned char throwBack;  /* set when the item is thrown backwards; cleared whenever it is dropped */
    /* 0x206 */ unsigned char pad_206[0x12];
    /* 0x218 */ int contextSlot;
    /* 0x21C */ unsigned char pad_21C[0x10];
    /* 0x22C */ int a22C;  /* the constructor's fifth argument: every caller passes 0, nothing reads it */
    /* 0x230 */ unsigned char unk230;  /* 1 at Init; nothing else reads it */
    /* 0x234 */ struct ItemClassRow *animItem;  /* the item the animation uses; never read */
    /* 0x238 */ int effectsEnabled;  /* kart effects (sparks, dust, horn) are drawn while set; the challenge modes set it after creating the kart */
    /* 0x23C */ int rank;  /* race position, 0 = first */
    /* 0x240 */ int lapsLeft;  /* counting the one being driven: 1 on the final lap (SetRemainingLaps) */
    /* 0x244 */ unsigned char rankFixed;  /* 1 once the finish rank is recorded (KartDriver::RecordRank) */
    /* 0x248 */ int raceSlot;  /* index into the race entry / AI item slot tables */
    /* 0x24C */ int lapSegment;  /* which of the two alternating paths (CUP_YI) the kart is on; KartDriver::ToggleLapSegment flips it, PathManager, clCGameRB and clCrsDisp read it */
    /* 0x250 */ unsigned char pad_250[0x40];
    /* 0x290 */ int usesLeft;  /* how often the held item can still be used, set by UseItem and counted down by the item's stages; -1 no limit; 1 once the bero (ITEM_BERO) caught a kart. For the klaxon KLAXON_SE_STOPPED plus the frames its sound goes on */
    /* 0x294 */ float attackSide;  /* the side the hammer, the spring punch and the tongue strike to, as RearTarget::side: 0 straight or behind, 1 right, 2 left; -1 takes the locked target's */
    /* 0x298 */ unsigned char stageArmed;
    /* 0x29C */ struct HomingMarker *homingMarker;  /* lock-on marker over the homing target */
    /* 0x2A0 */ float stageTimer;  /* item effect stage timer, advanced by animSpeed */
    /* 0x2A4 */ int holdPose;  /* enum KartHoldPose (KartAnimId.h): how the held item is held, an offset into the KartAnimId groups */
    /* 0x2A8 */ signed char handPose;  /* HANDPOSE_*: which of the hand joints is shown */
    /* 0x2A9 */ signed char lastHandPose;  /* -1 at Init */
    /* 0x2AC */ int participantIndex;  /* the kart's PathManager entry (path id), -1 none */
    /* 0x2B0 */ unsigned char refusesItems;  /* 1: KartDriver::CanReceiveItem refuses every item */
    /* 0x2B1 */ unsigned char noItems;
    /* 0x2B2 */ unsigned char noItemsClearPending;  /* clears noItems on the next update when 1; nothing sets it to 1 */
    /* 0x2B3 */ unsigned char iseActive;  /* the current item effect slot is running */
    /* 0x2B4 */ int effectPhase; /* ItemEffectPhase */
    /* 0x2B8 */ unsigned char goalReached;  /* clCrsDisp hides the marker of kart slot 4 while it is set */
    /* 0x2BC */ float a2BC;  /* -1 when an item is equipped (KartDriver::EquipItem); nothing reads it */
    /* 0x2C0 */ long currentItemId;
    /* 0x2C4 */ signed char itemKind;  /* enum ItemTargetPick of the held item (game/types/ItemClassRow.h) */
    /* 0x2C5 */ unsigned char finished;
    /* 0x2C8 */ int currentISESlot;  /* index into seSlots, -1 when none */
    /* 0x2CC */ int coins;
    /* 0x2D0 */ unsigned char localPlayer;  /* 1: the kart this cabinet drives (raceSlot == g_kartStartSlot). Coin.h: human, RaceSound: player */
    /* 0x2D4 */ float turnTransition;  /* 1 at Init; turnTransition/turnBank: KartDriver::ItemStateMachine */
    /* 0x2D8 */ int turnBank;  /* the steering pose group last drawn: KARTANIM_TAMB_CEN (Init), _TAMB_L, _TAMB_R or HANDLE */
    /* 0x2DC */ struct ISESlot *seSlots[10];  /* item effect (ISE) slots */
    /* 0x304 */ struct ItemEffectBus *itemBus;
    /* 0x308 */ struct clHitReaction *hitReaction;  /* the owner's hit interface */
    /* 0x30C */ struct KartTireFX *tireFX;
    /* 0x310 */ float klaxonTime;  /* frames of the klaxon left once it is first sounded (60; KartDriver::TickKlaxon) */
    /* 0x314 */ unsigned char starLocked;  /* 1 from EquipItem until the klaxon is first sounded; TickKlaxon waits while set (a mkgp2-pc patch quotes the name) */
    /* 0x318 */ float bouncePhase;
    /* 0x31C */ float sway;
    /* 0x320 */ float swayPhase;
    /* 0x324 */ float engineRestY;  /* the engine joint's Y translation after Init (joint 8) */
    /* 0x328 */ float bodyRestY;  /* the body joint's Y translation after Init (joint 9) */
    /* 0x32C */ struct RearTargetPicker *targetPicker;
    /* 0x330 */ unsigned char pad_330[0x8];
    /* 0x338 */ Vec velocity;
    /* 0x344 */ struct ItemUseStats *itemStats;
    /* 0x348 */ unsigned char swingPending;  /* KartFx_Master_Update shows the swing effect and clears it */
    /* 0x34A */ unsigned short playerName[6];  /* from PlayerData or the peer's info; copied into the rank slot */
    /* 0x358 */ int rankIcon;  /* RankSlot icon: the display buffer index or the camera peer */
    /* 0x35C */ struct clFAllDisp *fAllDisp;  /* (localPlayer == 1 only) */
    /* 0x360 */ struct clMslDisp *mslDisp;  /* localPlayer == 1 only */
    /* 0x364 */ struct ItemSelect *itemSelect;  /* the kart's ItemSelect */
    /* 0x368 */ unsigned char freezeAnim;
    /* 0x36C */ float spinAngle;  /* KartDriver::UpdateEquipped spins the held item */
    /* 0x370 */ int spinFrame;
    /* 0x374 */ int rubDispId;
    /* 0x378 */ struct clRubDisp *rubDisp;  /* drawn while rubDispId != -1 */
    /* 0x37C */ float animStep;  /* advances animFrame in its 60-frame loop (KartItem.cpp); the jump gauge sets it with animSpeed, 1 otherwise */
    /* 0x380 */ struct clRubStar *rubStar;
    /* start is the start matrix. */
    KartDriver(int disp, int chara, float (*matrix)[4], int slot, int a22C, int kartType);
    KartDriver();
    void Init();  /* clears the members */
    ~KartDriver();
    inline void DetachModel();
    int GetChara() const { return chara; }
    unsigned char IsGoalReached() const { return goalReached; }
    int GetSlot() const { return slot; }
    int GetRaceSlot() const { return raceSlot; }
    float GetOutBlendStep() const { return outBlendStep; }  /* clCGameDN jump gauge */
    int AddFrontTireSpin(float value);
    int AddTireSpin(float value);
    unsigned char IsHidden();
    int Render(int mode, int context);
    void RenderDriver(int mode);
    int SetSteerYaw(float y);
    int AddRearTireSpin(float value);
    int SetWheel0TranslateY(float y);
    int SetWheel1TranslateY(float y);
    int SetWheel2TranslateY(float y);
    int SetWheel3TranslateY(float y);
    int SetRearTireSpin(float value);
    int SetFrontTireSpinAndPropeller(float pitch);
    int InitFull(int id,int characterId,float (*matrix)[4],int slot,int a22C,int kartType);
    void FindDriverJoints(int characterId, int special);
    void FindCannonJoints();
    void CreateItemDisplays();
    unsigned char IsBehind(struct Vec *from, struct Vec *to);
    int ShowCannonAmmo(int ammo);
    int UpdateEquipped();
    void GetBazookaShot(int &alias, int &id);
    void SpinCannon();
    int TickKlaxon(int buttons);
    int TickBeroAttack();
    int TickBiyoyonPunch();
    int TickHammerAttack();
    int TickConga();
    int TickHonooNoMoto();
    int ReleaseHeldItem(int releaseMode);
    void ReportStuckItem(int itemId);
    void ToggleLapSegment(int segment);
    void SetRankIcon(int value);
    void SetPlayerName(unsigned short *src);
    void SetGoalReached(unsigned char value);
    struct ISESlot *GetCurrentISESlot();
    void SetParticipantIndex(int value);
    int RecordRank();
    int RecordFinishRank(unsigned char finished);
    void SetRemainingLaps(int laps);
    float GetVelocityMagnitude();
    struct Vec *GetVelocityPtr();
    int SetVelocity(struct Vec *vec);
    int DrawHomingMarker();
    void UpdateHomingMarker();
    unsigned char CanReceiveItem(unsigned char checkNoItems);
    int GetAnimState();
    int ResetHoldPose();
    /* The kart shows its effects; it is this cabinet's player's. */
    void EnableEffects() { effectsEnabled = 1; }
    void SetLocalPlayer() { localPlayer = 1; }
    /* The slow motion of the jump challenge (JumpGauge). */
    void SetAnimStep(float step) { animStep = step; }
    void SetAnimSpeed(float speed) { animSpeed = speed; }
    void SetOutBlendStep(float step) { outBlendStep = step; }
    void AddSway(float phase) { swayPhase += phase; }
    unsigned char UseItem(unsigned char force, unsigned char throwBack);
    void SelectTarget(unsigned char throwBack, ItemClassRow *itemClass);
    unsigned char EquipItem(int item);
    void SelectHoldPose();
    void LoadCannon();
    void ShowAimLine();
    int CancelHeldItem();
    int GetCurrentItemId();
    void ClearCurrentItem();
    void CancelCurrentItem();
    void ShowHead(HSD_JObj *head);
    void HideHead(HSD_JObj *head);
    void ResetOnTimeout();
    void ResetOnGoal();
    int Cheer(int victimSlot); /* JOY pose when this driver's item hits another kart (Item.cpp); victimSlot is unused */
    int SurpriseA();
    int SurpriseB();
    int SetAnimJump();
    int ReactHitR();
    int ReactHitL();
    int ReactRear();
    void GetJointPosition(int idx, struct Vec *out);
    int GetHumanRank() const { return humanRank; }
    int GetLapSegment() const { return lapSegment; }
    int GetParticipantIndex() const { return participantIndex; }
    ItemEffectBus *GetItemBus() const { return itemBus; }
    void GetJointMatrixTransposed(int idx, float out[4][4]);
    float (*GetJointByIdx(int idx))[4]; /* a KARTJOINT_* joint's matrix, 0 when the kart has none */
    void SetAnimState(int state, struct ItemClassRow *item, unsigned char loop, float speed,
                      float inStep, float outStep, float frameEnd);
    void PlayJumpAnim(int anim);
    void PlaySurpriseAnim(int anim, float frameEnd);
    void PlayItemAnim(int anim, struct ItemClassRow *item, float frameEnd);
    void PlayItemAnim(int anim, struct ItemClassRow *item);
    int SetWheelTranslateY(int index, float y);
    int ReactSideHit(int anim, const float &speed, const float &inStep, const float &outStep, const float &frameEnd);
    float (*GetKartRootMtx())[4];
    /* Where the kart is: the translation of its root matrix. */
    void GetRootPosition(struct Vec *out) { Mtx44_GetTranslation_RowMajor(out, GetKartRootMtx()); }
    /* The root matrix in the row order of the item and effect code. */
    void GetRootMatrix44(float (*out)[4]) { Mtx_TransposeToMtx44(out, GetKartRootMtx()); }
    /* The same with the position in it, */
    void GetRootMatrix44(float (*out)[4], struct Vec *position) {
        GetRootMatrix44(out);
        Mtx44_GetTranslation_ColMajor(position, out);
    }
    /* or with its inverse, which takes a world position into the kart's space. */
    void GetRootMatrix44(float (*out)[4], float (*inverse)[4]) {
        GetRootMatrix44(out);
        Mtx44_Inverse_GaussJordan(inverse, out);
    }
    /* The same two for a joint of the kart or its driver (KARTJOINT_*). */
    void GetJointTranslation(int joint, struct Vec *out) { Mtx44_GetTranslation_RowMajor(out, GetJointByIdx(joint)); }
    void GetJointMatrix44(int joint, float (*out)[4]) { Mtx_TransposeToMtx44(out, GetJointByIdx(joint)); }
    int SetUniformScale_4Wheels(float s);
    int SetRightTireStage(int value);
    int SetLeftTireStage(int value);
    int SetTireStage(int value);
    struct clNormal3D *GetJObjRootIfReady();
    void RenderTimed(int mode, int context);
    int ItemStateMachine(int input, float steering, float spin);
    int ItemStateMachine_Timed(int input, float steering, float spin);
    int InitModels(int id, int characterId, float (*matrix)[4], int slot, int unused, int kartType);

    void GrantItemIfBounded(int id, unsigned char force);
    int CancelItem();
    float GetKartSizeFactor() const;
    float GetItemSizeFactor();
    float GetFxSizeFactor() const;
    float GetVfxBindHeightOffset() const;
    float GetHeldItemScale() const;
    int GetCharaIndex() const;
    int GetItemCollision() const;
    int GetMaskVariant();
    void RecordItemHit(int item, int modelIndex);
    void TickStage(float hit, float rearm);
    void SpendUse();
    void EnterRace(int id, int characterId, float (*matrix)[4], int slot);
    void FindSpecialJoints(int characterId, int kartType);
    void FindPonytail();
    void FindBaseJoints(int characterId);
    void FindHandJoints(int characterId);
    void FindModelJoints(int characterId);
    void BlendRoots(struct HSD_JObj *to);
    void ApplyPose();
    void BlendFromPart(const int &from, const float &blend);
    void StepLoop();
    void CountUses();
    void CloseItemSlot();
    void SteerPose(float steering);
    void ShowHand();
    void AimAtRival(signed char itemType);
    void FollowShadow();
    void SwingPonytail();
    void StepTransition();
    int IsRacer();
    inline void StopItemSound(); /* KartItem.cpp */
    int EffectsEnabled();
    unsigned char InFirstPersonView();
    bool IsFirstPersonViewer();
};

#endif /* GAME_TYPES_KARTDRIVER_H */
