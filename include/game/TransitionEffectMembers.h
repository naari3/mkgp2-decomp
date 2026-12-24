#ifndef GAME_TRANSITIONEFFECTMEMBERS_H
#define GAME_TRANSITIONEFFECTMEMBERS_H

/* Member holders of clScreenEffect (TransitionEffect.cpp). Under -sym on
 * their out-of-line destructors go to this header's .text. */
extern "C" void Object_DtorWithGXSync(void *, int);

extern "C++" { /* includers wrap this header in extern "C" */

/* The model owner is constructed only after its nested new expression
 * completes. It acts like std::auto_ptr<clNormal3D>, but VHolder.h gives the
 * destructor its own .text section under -sym on, while the target has it
 * inside this header's section (between the RenderState and Owner
 * destructors), so the owner template stays here. */
template <class T> struct TransitionModelOwnerT {
    struct clNormal3D *object;
    TransitionModelOwnerT() : object((struct clNormal3D *)new T) {}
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

} /* extern "C++" */

#endif
