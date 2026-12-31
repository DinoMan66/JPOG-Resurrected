// ATutorialPopup: construction. In a file of its own: the original calls the base constructor out of line.
#include "ADialogClasses.h"
#include "PGUIDialog.h"
#include "TSystem.h"

// Not every version of the dialog has the help box with the icons in it
ATutorialPopup::ATutorialPopup()
    : AMessagePopup("ATutorialPopup")
{
    for (int i = 0; i < 3; i++)
    {
        m_apHelperIcons[i] = 0;
    }
    for (int j = 0; j < 2; j++)
    {
        m_apHelperFrames[j] = 0;
    }
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    if (m_pDialog->FindNamedChild(pool->Get("HelpBox")) != 0)
    {
        m_apHelperIcons[0] = m_pDialog->FindNamedChild(pool->Get("Build1"));
        m_apHelperIcons[0]->SetVisible(false);
        m_apHelperIcons[0]->SetEnabled(false);
        m_apHelperIcons[0]->SetPlaceMode(Toshi::TGUIWidget::PLACE_MODE_0);
        m_apHelperIcons[1] = m_pDialog->FindNamedChild(pool->Get("Build2"));
        m_apHelperIcons[1]->SetVisible(false);
        m_apHelperIcons[1]->SetEnabled(false);
        m_apHelperIcons[1]->SetPlaceMode(Toshi::TGUIWidget::PLACE_MODE_0);
        m_apHelperIcons[2] = m_pDialog->FindNamedChild(pool->Get("Build3"));
        m_apHelperIcons[2]->SetVisible(false);
        m_apHelperIcons[2]->SetEnabled(false);
        m_apHelperIcons[2]->SetPlaceMode(Toshi::TGUIWidget::PLACE_MODE_0);
        m_apHelperFrames[0] = m_pDialog->FindNamedChild(pool->Get("Arrow1"));
        m_apHelperFrames[0]->SetVisible(false);
        m_apHelperFrames[0]->SetEnabled(false);
        m_apHelperFrames[0]->SetPlaceMode(Toshi::TGUIWidget::PLACE_MODE_0);
        m_apHelperFrames[1] = m_pDialog->FindNamedChild(pool->Get("Arrow2"));
        m_apHelperFrames[1]->SetVisible(false);
        m_apHelperFrames[1]->SetEnabled(false);
        m_apHelperFrames[1]->SetPlaceMode(Toshi::TGUIWidget::PLACE_MODE_0);
    }
    SetFace("facebuttonHammond");
    Toshi::TGUIWidget* panel = m_pDialog->FindNamedChild(pool->Get("VictoryPanel"));
    if (panel)
    {
        panel->SetVisible(false);
    }
    m_pDialog->Pack();
    m_pDialog->Layout(-1, -1);
    m_pDialog->Layout(-1, -1);
}
