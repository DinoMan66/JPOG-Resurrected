// AMessagePopup: the widgets of the popup.
#include "AMessagePopup.h"
#include "AGUISystem.h"
#include "PGUIButton.h"
#include "PGUIDialog.h"
#include "TSystem.h"

void AMessagePopup::Initialise()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AGUISystem::GetGUISystem()->GetGUIInterface();
    m_pHeading = m_pDialog->FindNamedChild(pool->Get("Heading"));
    m_pMessage = m_pDialog->FindNamedChild(pool->Get("Message"));
    m_pButtonBox = m_pDialog->FindNamedChild(pool->Get("ButtonBox"));
    m_apButtons[0] = m_pDialog->FindNamedChild(pool->Get("Button1"));
    m_apButtons[1] = m_pDialog->FindNamedChild(pool->Get("Button2"));
    m_apButtons[2] = m_pDialog->FindNamedChild(pool->Get("Button3"));
    m_apButtons[3] = m_pDialog->FindNamedChild(pool->Get("Button4"));
    for (int i = 0; i < 4; i++)
    {
        m_aoButtonListeners[i].Connect(&static_cast<PGUIButton*>(m_apButtons[i])->m_oActionEmitter, this, OnButtonEvent, 0);
    }
    for (int j = 0; j < 4; j++)
    {
        m_apButtonIcons[j] = 0;
    }
    m_pDialog->Layout(-1, -1);
}
