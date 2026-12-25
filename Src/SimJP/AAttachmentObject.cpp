// AAttachmentObject: an object a unit carries, shown and hidden with animations.
#include "AAttachmentObject.h"
#include "TNewDelete.h"
#include "AActiveUnit.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AAttachmentObject)

AAttachmentObject::AAttachmentObject()
    : m_pObject(0)
    , m_pType(0)
    , m_eState(static_cast<State>(0))
    , m_fStateTime(0.0f)
    , m_iShowAnimation(0)
    , m_iHideAnimation(0)
{
}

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
