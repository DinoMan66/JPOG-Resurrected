// AGraphHudElement: paints only while it is visible.
#include "AGraphHudElement.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AGUISystem.h"
#include "TGUIScreen.h"

void AGraphHudElement::OnChangeVisibility(bool visible)
{
    if (visible == true)
    {
        if (!m_bListening)
        {
            sm_oGUIPaintListener.Connect(g_oApplication.GetRootTask()->GetGUISystem()->GetScreen()->GetPaintEmitter(), this, OnGUIPaint, 0);
            m_bListening = true;
        }
    }
    else if (m_bListening == true)
    {
        sm_oGUIPaintListener.Disconnect();
        m_bListening = false;
    }
}
