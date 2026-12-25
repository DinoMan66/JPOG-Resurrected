// AParkEventLocation: saving, loading and going to the place.
#include "AParkEventLocation.h"
#include "ASaveData.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ACameraManager.h"
#include "ACamera.h"

bool AParkEventLocation::Serialise(ASaveData& data)
{
    if (!AParkEvent::Serialise(data))
    {
        return false;
    }
    data.PutValue("Location", m_oPosition);
    return true;
}

bool AParkEventLocation::Deserialise(ASaveData& data)
{
    if (!AParkEvent::Deserialise(data))
    {
        return false;
    }
    data.GetValue("Location", m_oPosition);
    m_eActionType = static_cast<ActionType>(1);
    return true;
}

void AParkEventLocation::DoAction()
{
    g_oApplication.GetRootTask()->GetCameraManager()->GetActiveCamera()->SetFocalPoint(m_oPosition, false);
}
