// AAnimationRef (SimJP.exe): one animation in an animation list.
#ifndef AANIMATIONREF_H
#define AANIMATIONREF_H
#include "TNodeList.h"

namespace Toshi
{
class TAnimation;
}

class AAnimationState;
class AAnimBreakpoint;
struct AMoveAnimNode;

class __declspec(dllexport) AAnimationRef : public Toshi::TNodeList<AAnimationRef>::TNode
{
public:
    // Bits of m_uiFlags
    enum
    {
        FLAG_STARTED = 2,                             // name: caller (AddAnimationControlled)
        FLAG_ADDED = 4,                               // name: caller (AddAnimationControlled)
        FLAG_LOOPING = 8,                             // name: caller (Set)
        FLAG_STOPPED = 0x20,                          // name: caller (StopAnimation)
        FLAG_LOCK_LAST_POSE = 0x200                   // name: caller (AddAnimationControlled)
    };

    AAnimationRef();
    AAnimationRef(const AAnimationRef& other);
    AAnimationRef(AAnimationState* state, unsigned int animationID, float weight, float speed, float loop, bool looping, float priority,
                  float blendIn, float blendOut, unsigned int unk, float start, float end);
    ~AAnimationRef();
    void Set(AAnimationState* state, unsigned int animationID, float weight, float speed, float loop, bool looping, float priority,
             float blendIn, float blendOut, unsigned int unk, float start, float end);

    // What the script functions pass for the arguments of the animation functions that a script leaves out
    static const float DEFAULT_ANIM_WEIGHT;
    static const float DEFAULT_ANIM_SPEED;
    static const float DEFAULT_ANIM_LOOP;
    static const float DEFAULT_ANIM_BLENDIN_DURATION;
    static const float DEFAULT_ANIM_BLENDOUT_DURATION;
    static const float DEFAULT_ANIM_START;
    static const float DEFAULT_ANIM_END;
    static const float DEFAULT_ANIM_PRIORITY;
    static const bool DEFAULT_NOTIFY_MODE;
    static const unsigned int DEFAULT_LINKED_ANIM;

    /* 0x0C */ AAnimationState* m_pState; // name: guess (first argument of AAnimationRef::Set)
    /* 0x10 */ unsigned int m_uiFlags;
    /* 0x14 */ unsigned int m_uiAnimationID;
    /* 0x18 */ float m_fWeight;                       // name: caller (AddAnimationControlled)
    /* 0x1C */ float m_fBlendIn;                      // name: caller (AddAnimationControlled)
    /* 0x20 */ float m_fBlendOut;                     // name: caller (RemoveAnimation)
    /* 0x24 */ float m_fSpeed;                        // name: caller (SetAnimationParam)
    /* 0x28 */ float m_fLoop;                         // name: guess (the third float of Set, not negative for a timed loop)
    /* 0x2C */ unsigned int m_unk2C;
    /* 0x30 */ float m_unk30;
    /* 0x34 */ Toshi::TNodeList<AAnimBreakpoint>* m_pBreakpoints;
    /* 0x38 */ AMoveAnimNode* m_pMoveNode;            // name: caller (AAnimatableObject::SetMoveAnimPtr)
    /* 0x3C */ Toshi::TAnimation* m_pAnimation;       // name: caller (AddAnimationControlled)
};

#endif
