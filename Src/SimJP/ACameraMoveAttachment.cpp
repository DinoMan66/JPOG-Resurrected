// ACameraMove::AttachmentTransition: a camera that follows a locator of an animated object.
#include "ACameraMove.h"
#include "TModel.h"
#include "TGFXFileObject.h"
#include "TGFXFileInstanceObject.h"
#include "TCString.h"
#include "TAnimation.h"
#include "ALocator.h"
#include "AInstanceNode.h"
#include "AAnimationState.h"
#include "AAnimatableObjectType.h"
#include "AAnimatableObject.h"
#include "TNewDelete.h"

namespace ACameraMove
{

AttachmentTransition::AttachmentTransition()
    : m_iBone(-1), m_pSequence(0), m_iSequence(-1), m_pObject(0)
{
}

AttachmentTransition::AttachmentTransition(AAnimatableObject* object, const ANamedAnimation& animation, ALocator* locator)
{
    Set(object, animation, locator);
}

} // namespace ACameraMove

void ACameraMove::AttachmentTransition::Set(AAnimatableObject* object, const ANamedAnimation& animation, ALocator* locator)
{
    AAnimationState* state = object->GetObjectType()->GetState(static_cast<OBJECT_ANIM_STATES>(animation.m_iState));
    if (!state)
    {
        return;
    }
    int sequence = state->GetAnimationID(Toshi::TCString(animation.m_oName.GetString(0))) - 1;
    m_pSequence = object->GetModelInstance()->GetSequence()->GetGFXFile()->GetModel()->GetSkeleton()->m_ppSequences[sequence];
    m_iSequence = sequence;
    if (!m_pSequence)
    {
        return;
    }
    m_iBone = locator->GetID();
    m_pObject = object;
}
