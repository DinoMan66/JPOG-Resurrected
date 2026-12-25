// ACameraMove: the length of an attachment transition and the saving of a sequence.
#include "ACameraMove.h"
#include "ASaveData.h"
#include "TAnimation.h"

float ACameraMove::AttachmentTransition::GetLength()
{
    return m_pSequence ? m_pSequence->m_fLength : 0.0f;
}

bool ACameraMove::SequenceTransition::Serialise(ASaveData& data)
{
    data.f512840(m_apTransitions);
    return true;
}