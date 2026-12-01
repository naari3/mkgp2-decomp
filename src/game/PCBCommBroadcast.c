#include "game/types/pcb_link.h"
#include "game/types/bitfields.h"
struct BroadcastInput {
    virtual ~BroadcastInput();
    virtual void Update();
    virtual float Steering();
    virtual float DefaultFloat();
    virtual float Accelerator();
    virtual float Brake();
    virtual int IsPressed(unsigned int);
    virtual int IsHeld(unsigned int);
    virtual unsigned int PressedMasked(unsigned int);
};
struct HeaderByte {
    BITFIELDS5(unsigned char active:1, unsigned char role:3, unsigned char host:1, unsigned char flag2:1, unsigned char low:2)
};
struct StateByte {
    BITFIELDS8(unsigned char sceneLow:1, unsigned char raceEnded:1, unsigned char flag5:1, unsigned char unused4:1, unsigned char active:1, unsigned char scratch:1, unsigned char scratchNext:1, unsigned char flag0:1)
};
struct StatusByte {
    BITFIELDS8(unsigned char flag7:1, unsigned char card:1, unsigned char confirmed:1, unsigned char display:1, unsigned char unused3:1, unsigned char flag2:1, unsigned char host:1, unsigned char displayLow:1)
};
union BroadcastHeader {
    struct { HeaderByte first; unsigned char second; StateByte state; StatusByte status; } bytes;
    struct { BITFIELDS3(unsigned int upper:9, unsigned int scene:8, unsigned int lower:15) } word;
};
struct DisplayByte { BITFIELDS2(unsigned char character:4, unsigned char buffer:4) };
struct RoundByte { BITFIELDS2(unsigned char round:7, unsigned char reverse:1) };
struct ClassByte { BITFIELDS5(unsigned char mode:2, unsigned char cc:2, unsigned char allCleared:1, unsigned char kart:2, unsigned char low:1) };
union ClassHeader {
    struct { ClassByte first; unsigned char second; } bytes;
    struct { BITFIELDS3(unsigned short upper:7, unsigned short wins:4, unsigned short low:5) } half;
};
struct BroadcastSlot {
    BroadcastHeader header;
    DisplayByte display;
    RoundByte round;
    ClassHeader classes;
    unsigned char pad8[4];
    float value;
    unsigned short counters[3];
    unsigned short name[6];
    unsigned short score0, score1;
    unsigned char titles[3];
    unsigned char pad29[3];
    float steering, accelerator, brake;
    unsigned int buttons;
    unsigned char pad3C[0x12];
    unsigned char queued;
    unsigned char tail[5];
};
struct PlayerSnapshot {
    unsigned short name[6];
    unsigned char padC[2];
    unsigned short score0, score1;
    unsigned char pad12[0x189];
    unsigned char title0, title1, card;
    unsigned char pad19E[0x13];
    unsigned char title2;
    unsigned char tail[0x2A];
};
extern "C" {
extern BroadcastSlot PCBComm_BuildBroadcastSlot_bss_805A60C4;
extern PlayerSnapshot g_playerData;
extern unsigned char lbl_80598A60[0x2A];
extern unsigned char g_confirmFlag, g_isCommHost, PCBComm_BuildBroadcastSlot_bss_806D12A0, lbl_806D12AD;
extern unsigned char g_raceEnded, PCBComm_BuildBroadcastSlot_bss_806D12C4, lbl_806D12AE, g_isPcbHost;
extern unsigned char lbl_806D1264[3];
extern int g_localPcbRole, lbl_806D129C, g_currentSceneState;
extern int lbl_806D11A4, lbl_806D11A8, lbl_806CF12C, lbl_806D12BC;
extern int g_reverseRoundFlag, g_characterId, g_ccClass, g_kartVariant;
extern int g_consecutiveWinsTier, g_ringReadIdx, g_ringWriteIdx;
extern float PCBComm_BuildBroadcastSlot_bss_806D12A8;
extern float lbl_806D3148;
extern BroadcastInput** GetInputManager(void);
extern BroadcastInput* InputMgr_GetPlayer(BroadcastInput**, unsigned int);
extern unsigned char GetVBlankFlag(void), VBlankValue_Get(void);
extern int GetDisplayBufferIndex(void);
extern int fn_801D5C88(PlayerSnapshot*, int);

static inline float QuantizeBroadcastInput(float value)
{
    return (float)(int)(lbl_806D3148 * value) / lbl_806D3148;
}

void PCBComm_BuildBroadcastSlot(void)
{
    BroadcastSlot* slot = &PCBComm_BuildBroadcastSlot_bss_805A60C4;
    BroadcastInput* input = InputMgr_GetPlayer(GetInputManager(), 0);
    int card = 1;
    int confirmed = 1;
    if (g_playerData.card == 0) card = 0;
    if (!GetVBlankFlag() || VBlankValue_Get() == 1) confirmed = 0;
    if (g_confirmFlag == 0) confirmed = 0;
    slot->header.bytes.first.active = 1;
    slot->header.bytes.first.role = g_localPcbRole;
    slot->header.bytes.first.host = g_isCommHost;
    slot->header.bytes.first.flag2 = PCBComm_BuildBroadcastSlot_bss_806D12A0;
    slot->header.bytes.state.active = 1;
    slot->header.bytes.state.flag5 = lbl_806D129C;
    PCB_HDR_SET_SCENE(slot->header, g_currentSceneState);
    slot->header.bytes.state.raceEnded = g_raceEnded;
    slot->header.bytes.state.scratch = lbl_806D11A4;
    slot->header.bytes.state.scratchNext = lbl_806D11A8;
    slot->header.bytes.state.flag0 = lbl_806D12AE;
    slot->header.bytes.status.flag7 = lbl_806D12AD;
    slot->header.bytes.status.card = card;
    slot->header.bytes.status.confirmed = confirmed;
    slot->header.bytes.status.display = lbl_80598A60[0x23];
    slot->header.bytes.status.flag2 = PCBComm_BuildBroadcastSlot_bss_806D12C4;
    slot->header.bytes.status.host = g_isPcbHost;
    slot->header.bytes.status.displayLow = lbl_80598A60[0x29];
    slot->display.buffer = GetDisplayBufferIndex();
    slot->display.character = (unsigned char)g_characterId;
    slot->round.round = lbl_806CF12C;
    slot->round.reverse = (unsigned char)g_reverseRoundFlag;
    slot->classes.bytes.first.mode = lbl_806D12BC;
    slot->classes.bytes.first.cc = g_ccClass;
    slot->classes.bytes.first.allCleared = fn_801D5C88(&g_playerData, g_ccClass);
    slot->classes.bytes.first.kart = g_kartVariant;
    PCB_CLASS_SET_WINS(slot->classes, g_consecutiveWinsTier);
    slot->value = PCBComm_BuildBroadcastSlot_bss_806D12A8;
    slot->counters[0] = lbl_806D1264[0];
    slot->counters[1] = lbl_806D1264[1];
    slot->counters[2] = lbl_806D1264[2];
    slot->score0 = g_playerData.score0;
    slot->score1 = g_playerData.score1;
    slot->titles[0] = g_playerData.title0;
    slot->titles[1] = g_playerData.title1;
    slot->titles[2] = g_playerData.title2;
    for (int i = 0; i < 6; ++i) slot->name[i] = g_playerData.name[i];
    slot->steering = QuantizeBroadcastInput(input->Steering());
    slot->accelerator = QuantizeBroadcastInput(input->Accelerator());
    slot->brake = QuantizeBroadcastInput(input->Brake());
    slot->buttons = input->PressedMasked(0xE7FF);
    unsigned char count = 0;
    int read = g_ringReadIdx;
    int write = g_ringWriteIdx;
    while ((read + count) % 64 != write) ++count;
    slot->queued = count;
}
}
