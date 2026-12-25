// AVisitorInterface: the object a visitor carries (umbrella, souvenir), and the comment for the current state.
#include "AVisitorInterface.h"
#include "AAttachmentObject.h"

// A state comment takes priority over the thought comment.
const AVisitorCommentData& AVisitorInterface::GetCommentDataForStateThought() const
{
    if (m_cState != 0)
        return ms_aStateComments[m_cState].m_oComments;
    return ms_aThoughtComments[m_cThought].m_oComments;
}

void AVisitorInterface::BreakOffAttachment()
{
    m_pAttachment->Hide(0, true);
}

void AVisitorInterface::RemoveAttachment(int animation)
{
    m_pAttachment->Hide(animation, false);
}

void AVisitorInterface::OnRenderChange(bool enabled)
{
    m_pAttachment->OnRenderChange(enabled);
}

void AVisitorInterface::SetVisitorDrive(VisitorDrive drive, float value, AVisitorData::VisitorThoughts thought)
{
    m_afDrive[drive] = value;
    UpdateStateThoughtIcon(thought);
}
