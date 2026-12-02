#ifndef GAME_TRANSITIONEFFECTMEMBERS_H
#define GAME_TRANSITIONEFFECTMEMBERS_H

/* Member holders of clScreenEffect (TransitionEffect.cpp). Under -sym on
 * their out-of-line destructors go to this header's .text. */
extern "C" void Object_DtorWithGXSync(void *, int);

/* The model owner is constructed only after its nested new expression
 * completes. */
template <class T> struct TransitionModelOwnerT {
    void *object;
    TransitionModelOwnerT() : object(new T) {}
    ~TransitionModelOwnerT() throw() { Object_DtorWithGXSync(object, 1); }
};

template <class T> struct TransitionOwner {
    T *p;
    TransitionOwner() : p(new T) {}
    ~TransitionOwner() { delete p; }
};

template <class T> struct TransitionEmptyMember {
    ~TransitionEmptyMember() {}
};

template <class T> struct TransitionRenderState {
    unsigned char opaque[0x4C];
    TransitionRenderState() { NamCamTexture_ctor(this); }
    ~TransitionRenderState() {}
};

#endif
