// AAttachmentObject: an object a unit carries, shown and hidden with animations.
#include "AAttachmentObject.h"
#include "TNewDelete.h"
#include "AActiveUnit.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AAttachmentObject)

const AAttachmentObjectTypeData* AAttachmentObject::GetType() const
{
    return m_pType;
}

void AAttachmentObject::ClearType()
{
    if (m_pType != 0)
    {
        m_pType = 0;
    }
}

void AAttachmentObject::SetType(const AAttachmentObjectTypeData* type)
{
    if (type != m_pType)
    {
        m_pType = type;
    }
}

AAttachmentObject::State AAttachmentObject::GetState() const
{
    return m_eState;
}

bool AAttachmentObject::IsTransitionHiding() const
{
    return m_eState == 7;
}

bool AAttachmentObject::IsTransitionShowing() const
{
    return m_eState == 3;
}

bool AAttachmentObject::IsHidden() const
{
    return m_eState == 0;
}

bool AAttachmentObject::IsShown() const
{
    return m_eState == 4;
}

AManualInteraction* AAttachmentObject::GetManualInteraction()
{
    return m_pManualInteraction;
}

AVisibleUnit* AAttachmentObject::GetOwnerUnit() const
{
    return static_cast<AVisibleUnit*>(m_pOwnerProxy->m_pUnit);
}

void AAttachmentObject::SetState(AAttachmentObject::State state)
{
    m_eState = state;
    m_fStateTime = 0.0f;
}

AAnimatableObject* AAttachmentObject::GetOwnerAnimObject() const
{
    return static_cast<AActiveUnit*>(m_pOwnerProxy->m_pUnit)->m_pAnimatableObject;
}
