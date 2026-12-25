// AAttachmentObject: taking over the steering of the owner; called out of line by AAttachmentObjectShow.cpp.
#include "AAttachmentObject.h"
#include "ASteer.h"
#include "TNewDelete.h"

bool AAttachmentObject::TryToAssignInteraction()
{
    ASteer* steer = GetOwnerUnit()->GetSteerPointer();
    if (!steer->DoesSupportSteerInteraction() || steer->GetCurrentSteerInteraction())
    {
        return false;
    }
    m_pManualInteraction = new AManualInteraction(steer);
    steer->AssignSteerInteraction(m_pManualInteraction);
    return true;
}
