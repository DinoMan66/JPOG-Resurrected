// AAttachmentObject: showing and hiding the object; TryToAssignInteraction is in AAttachmentObjectInteraction.cpp.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AAttachmentObject.h"
#include "AAnimatableObject.h"
#include "ASteer.h"
#include "TNewDelete.h"

AAttachmentObject::~AAttachmentObject()
{
    if (m_pObject)
    {
        delete m_pObject;
    }
    if (m_pManualInteraction.Get())
    {
        GetManualInteraction()->SetFinished();
        m_pManualInteraction = 0;
    }
}

void AAttachmentObject::SetOwner(AUnit& unit, Toshi::TPCString name)
{
    m_pOwnerProxy = unit.m_oProxy;
    m_oName = name;
}

void AAttachmentObject::Show(int animation, bool immediate)
{
    m_iShowAnimation = animation;
    if (immediate)
    {
        AttachObject(true);
        GetOwnerAnimObject()->ChangeMoveAnimationSet(m_pType->m_pMoveAnimationSet);
        SetState(static_cast<State>(4));
        if (m_pManualInteraction.Get())
        {
            GetManualInteraction()->SetFinished();
            m_pManualInteraction = 0;
        }
        return;
    }
    if (TryToAssignInteraction())
    {
        SetState(static_cast<State>(2));
    }
    else
    {
        SetState(static_cast<State>(1));
    }
}

void AAttachmentObject::Hide(int animation, bool immediate)
{
    m_iHideAnimation = animation;
    if (immediate || m_pObject == 0)
    {
        if (m_pObject)
        {
            delete m_pObject;
            m_pObject = 0;
        }
        GetOwnerAnimObject()->ChangeMoveAnimationSet(0);
        if (m_eState != 0)
        {
            SetState(static_cast<State>(0));
        }
        if (m_pManualInteraction.Get())
        {
            GetManualInteraction()->SetFinished();
            m_pManualInteraction = 0;
        }
    }
    else if (TryToAssignInteraction())
    {
        SetState(static_cast<State>(6));
    }
    else
    {
        SetState(static_cast<State>(5));
    }
}

// Starts the animation of the object again, or its loop when it is shown
void AAttachmentObject::OnRenderChange(bool enabled)
{
    if (enabled)
    {
        switch (m_eState)
        {
        case 3:
        {
            const ANamedAnimation& animation = m_pType->m_pAnimations[m_iShowAnimation].m_oObjectAnim;
            if (m_pObject && !m_pObject->IsAnimStatePlaying(animation))
            {
                m_pObject->PlayAnim(animation, false, false);
            }
            break;
        }
        case 4:
        {
            const ANamedAnimation& animation = m_pType->m_pAnimations[m_iShowAnimation].m_oObjectAnim;
            if (animation.IsStartAnimation())
            {
                m_pObject->StopAllUserAnimationsInstant(false);
                m_pObject->PlayAnim(animation.GetLoopAnimFromStartName(), true, false);
            }
            break;
        }
        }
    }
}
