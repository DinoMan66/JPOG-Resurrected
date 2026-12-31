// AAnimatableObject: stopping animation states and moving.
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AAnimationSystem.h"
#include "AAnimationState.h"
#include "ARandomAnimations.h"
#include "AAnimatableObjectType.h"
#include "AMoveAnimationSet.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

bool AAnimatableObject::StopAnimExplicit(OBJECT_ANIM_STATES state, unsigned int animationID)
{
    if (animationID == 0 || !m_pObjectType->GetState(state))
    {
        return false;
    }
    AAnimationRef* animation = GetAnimFromList(m_oAnimations, animationID);
    if (animation)
    {
        animation->m_uiFlags |= 0x10;
    }
    return true;
}

bool AAnimatableObject::StopAnimState(OBJECT_ANIM_STATES state)
{
    bool stopped = false;
    if (m_pObjectType->GetState(state))
    {
        AAnimationRef* animation = GetAnimFromList(m_oAnimations, state);
        while (animation)
        {
            animation->m_uiFlags |= 0x10;
            animation = GetNextAnimFromList(m_oAnimations, state, animation);
            stopped = true;
        }
    }
    return stopped;
}

bool AAnimatableObject::IsAnimStatePlaying(OBJECT_ANIM_STATES state, bool exact)
{
    if (!m_pObjectType->GetState(state))
    {
        return false;
    }
    AAnimationRef* animation = GetAnimFromList(m_oAnimations, state);
    if (!animation || (exact == true && !(animation->m_uiFlags & 8)))
    {
        return false;
    }
    return true;
}

// Starts with three free nodes for the animations of a move
AAnimatableObject::AAnimatableObject()
    : m_pMoveAnimation(0), m_pMoveNode(0), m_unk50(0), m_unk54(0), m_unk58(0), m_pMoveSet(&sm_oDefaultMoveSet)
{
    m_pObjectType = 0;
    m_pRandomAnimations = new ARandomAnimations(*this);
    m_pModelInstance = 0;
    for (int i = 0; i < 3; i++)
    {
        m_oFreeMoveNodes.InsertTail(new AMoveAnimNode);
    }
}

AAnimatableObject::~AAnimatableObject()
{
    if (g_oTheApp.GetRootTask()->GetAnimationSystem())
    {
        g_oTheApp.GetRootTask()->GetAnimationSystem()->DeInitialiseModel(m_pModelInstance);
        m_pModelInstance = 0;
    }
    delete m_pRandomAnimations;
}
