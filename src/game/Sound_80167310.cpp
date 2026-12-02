/*
 * 0x80167310..0x801674AC: small sound-handle wrappers (stop / restart with
 * fixed fade parameters).
 */

struct SndHandle {
    virtual ~SndHandle();
    virtual void Stop();
};

typedef struct SndVoice {
    char pad00[0x1C];
    float fadeIn;
    float fadeOut;
    float vol24;
    float vol28;
} SndVoice;

typedef struct SndSlot8 {
    int id;
    SndHandle *handle;
    SndVoice *voice;
} SndSlot8;

typedef struct SndSlot4 {
    int id;
    SndVoice *voice;
} SndSlot4;

static inline void SndVoice_SetVol(SndVoice *v, float a, float b) {
    v->vol24 = a;
    v->vol28 = b;
}

static inline void SndVoice_SetFade(SndVoice *v, float a, float b) {
    v->fadeIn = a;
    v->fadeOut = b;
}

extern "C" {
extern void clMnHandleTask_Close(SndVoice *);
extern SndVoice *clMnHandleTask_Create(int, int);
extern void clMnPedalSprTask_Close(SndVoice *);
extern SndVoice *clMnPedalSprTask_Create(int, int, int);

#pragma exceptions on

void fn_80167310(SndSlot8 *self) {
    if (self->voice) {
        clMnHandleTask_Close(self->voice);
    }
}

void fn_8016733C(SndSlot8 *self) {
    if (self->voice) {
        self->handle->Stop();
    }
    self->voice = clMnHandleTask_Create(self->id, 0);
    SndVoice_SetVol(self->voice, 89.0f, 458.0f);
}

void fn_801673A8(SndSlot4 *self) {
    if (self->voice) {
        clMnPedalSprTask_Close(self->voice);
    }
}

void fn_801673D4(SndSlot4 *self) {
    if (self->voice) {
        ((SndHandle *)self->voice)->Stop();
    }
    self->voice = clMnPedalSprTask_Create(0, self->id, 0);
    SndVoice_SetFade(self->voice, 315.0f, 457.0f);
}

void fn_80167440(SndSlot4 *self) {
    if (self->voice) {
        ((SndHandle *)self->voice)->Stop();
    }
    self->voice = clMnPedalSprTask_Create(1, self->id, 0);
    SndVoice_SetFade(self->voice, 315.0f, 457.0f);
}

#pragma exceptions reset
}
