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

AVisitorInterface::AVisitorInterface()
    : m_cThought(0),
      m_cState(0),
      m_ucIcon(0),
      m_ucWanderRandomCount(0),
      m_ucType(0),
      m_ucExperienceModifierIndex(0),
      m_ucMsgStyle(0),
      m_ucStateCount(0),
      m_cAttractionNum(0),
      m_ucNumAestheticBoosts(0),
      m_ucIgnoreDinoTime(0),
      m_ucDinoInterest(0),
      m_usFlags(0),
      m_uiEntryFee(0),
      m_fEntryTime(0.0f),
      m_uiCash(0),
      m_uiExpectedPayment(0),
      m_fDinoCheckCount(0.0f),
      m_fTimeThought(0.0f),
      m_fTimeIcon(0.0f),
      m_fTimeState(0.0f),
      m_uiLastAttractionBuildingId(0),
      m_fUnkC8(0.0f)
{
    m_pAttachment = new AAttachmentObject();
}
