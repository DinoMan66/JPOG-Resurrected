// AAnimationRef: one animation in an animation list, with the way it is played.
#include "AAnimationRef.h"
#include "AAnimationState.h"

AAnimationRef::AAnimationRef(AAnimationState* state, unsigned int animationID, float weight, float speed, float loop, bool looping, float,
                             float blendIn, float blendOut, unsigned int unk, float, float)
    : m_pState(state),
      m_uiAnimationID(animationID),
      m_unk2C(unk),
      m_unk30(0.0f),
      m_pBreakpoints(0),
      m_pMoveNode(0)
{
    m_fWeight = weight;
    m_fBlendIn = blendIn;
    m_fBlendOut = blendOut;
    m_fSpeed = speed;
    m_fLoop = loop;
    m_pAnimation = 0;
    if (looping == true)
    {
        m_uiFlags = FLAG_LOOPING;
    }
    else
    {
        m_uiFlags = 0;
    }
    m_pBreakpoints = state->GetAnimBreakpoints(animationID);
}

AAnimationRef::AAnimationRef()
    : m_pState(0),
      m_uiFlags(0),
      m_uiAnimationID(0),
      m_unk2C(0),
      m_unk30(0.0f),
      m_pMoveNode(0),
      m_pAnimation(0)
{
    m_pBreakpoints = 0;
}

AAnimationRef::AAnimationRef(const AAnimationRef& other)
    : Toshi::TNodeList<AAnimationRef>::TNode(other),
      m_pState(other.m_pState),
      m_uiFlags(other.m_uiFlags),
      m_uiAnimationID(other.m_uiAnimationID),
      m_unk2C(other.m_unk2C),
      m_unk30(other.m_unk30),
      m_pBreakpoints(other.m_pBreakpoints),
      m_pMoveNode(other.m_pMoveNode)
{
    m_fWeight = other.m_fWeight;
    m_fBlendIn = other.m_fBlendIn;
    m_fBlendOut = other.m_fBlendOut;
    m_fSpeed = other.m_fSpeed;
    m_fLoop = other.m_fLoop;
    m_pAnimation = other.m_pAnimation;
}

AAnimationRef::~AAnimationRef()
{
}

void AAnimationRef::Set(AAnimationState* state, unsigned int animationID, float weight, float speed, float loop, bool looping, float,
                        float blendIn, float blendOut, unsigned int unk, float, float)
{
    m_pState = state;
    m_uiAnimationID = animationID;
    m_unk2C = unk;
    m_unk30 = 0.0f;
    m_fWeight = weight;
    m_fBlendIn = blendIn;
    m_fBlendOut = blendOut;
    m_fSpeed = speed;
    m_fLoop = loop;
    m_pAnimation = 0;
    if (looping == true)
    {
        m_uiFlags = FLAG_LOOPING;
    }
    else
    {
        m_uiFlags = 0;
    }
    m_pBreakpoints = state->GetAnimBreakpoints(animationID);
    m_pMoveNode = 0;
}
