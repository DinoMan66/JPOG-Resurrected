// ATutorialPopup: closing the popup takes its helper icons away.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "TSystem.h"
#include "TGUIStyle.h"
#include "TGUITextureSection.h"
#include "TGUIInterface.h"
#include "PPropertyValue.h"
#include "AGUISystem.h"
#include "PGUIDialog.h"
#include "TCString.h"

bool ATutorialPopup::OnDeactivate()
{
    Toshi::TPCString first;
    Toshi::TPCString second;
    Toshi::TPCString third;
    SetHelperIcons(first, second, third);
    m_eCommand = static_cast<AGUICommands::eSimJPCommandEnum>(-1);
    SetFace("facebuttonHammond");
    return AMessagePopup::OnDeactivate();
}

void ATutorialPopup::SetFace(const Toshi::TCString& name)
{
    Toshi::TGUIStyle* style = m_pDialog->GetStyle();
    if (style && style->GetParameterCount() > 0)
    {
        int index = style->FindParameter(Toshi::TSystem::GetCStringPool()->Get("FACE"));
        if (index >= 0)
        {
            Toshi::TPCString face = Toshi::TSystem::GetCStringPool()->Get(name);
            Toshi::TGUITextureSection* section = AGUISystem::GetGUISystem()->GetGUIInterface()->FindTextureSection(face);
            PPropertyValue value;
            value.SetTObject(section);
            m_pDialog->SetParameter(index, value);
        }
    }
}

void ATutorialPopup::SetHelperIcons(const Toshi::TPCString& first, const Toshi::TPCString& second, const Toshi::TPCString& third)
{
    if (m_apHelperIcons[0])
    {
        Toshi::TSystem::GetCStringPool();
        Toshi::TGUIInterface* gui = AGUISystem::GetGUISystem()->GetGUIInterface();
        if (first.IsEmpty())
        {
            m_apHelperIcons[0]->SetState(4, false);
            m_apHelperIcons[0]->SetState(1, false);
            m_apHelperIcons[0]->SetPlaceMode(static_cast<Toshi::TGUIWidget::PlaceMode>(0));
        }
        else
        {
            m_apHelperIcons[0]->SetState(4, true);
            m_apHelperIcons[0]->SetState(1, true);
            m_apHelperIcons[0]->SetPlaceMode(static_cast<Toshi::TGUIWidget::PlaceMode>(1));
            m_apHelperIcons[0]->SetParameter(0, gui->FindTextureSection(first));
        }
        if (second.IsEmpty())
        {
            m_apHelperFrames[0]->SetState(4, false);
            m_apHelperFrames[0]->SetState(1, false);
            m_apHelperFrames[0]->SetPlaceMode(static_cast<Toshi::TGUIWidget::PlaceMode>(0));
            m_apHelperIcons[1]->SetState(4, false);
            m_apHelperIcons[1]->SetState(1, false);
            m_apHelperIcons[1]->SetPlaceMode(static_cast<Toshi::TGUIWidget::PlaceMode>(0));
        }
        else
        {
            m_apHelperFrames[0]->SetState(4, true);
            m_apHelperFrames[0]->SetState(1, true);
            m_apHelperFrames[0]->SetPlaceMode(static_cast<Toshi::TGUIWidget::PlaceMode>(1));
            m_apHelperIcons[1]->SetState(4, true);
            m_apHelperIcons[1]->SetState(1, true);
            m_apHelperIcons[1]->SetPlaceMode(static_cast<Toshi::TGUIWidget::PlaceMode>(1));
            m_apHelperIcons[1]->SetParameter(0, gui->FindTextureSection(second));
        }
        if (third.IsEmpty())
        {
            m_apHelperFrames[1]->SetState(4, false);
            m_apHelperFrames[1]->SetState(1, false);
            m_apHelperFrames[1]->SetPlaceMode(static_cast<Toshi::TGUIWidget::PlaceMode>(0));
            m_apHelperIcons[2]->SetState(4, false);
            m_apHelperIcons[2]->SetState(1, false);
            m_apHelperIcons[2]->SetPlaceMode(static_cast<Toshi::TGUIWidget::PlaceMode>(0));
        }
        else
        {
            m_apHelperFrames[1]->SetState(4, true);
            m_apHelperFrames[1]->SetState(1, true);
            m_apHelperFrames[1]->SetPlaceMode(static_cast<Toshi::TGUIWidget::PlaceMode>(1));
            m_apHelperIcons[2]->SetState(4, true);
            m_apHelperIcons[2]->SetState(1, true);
            m_apHelperIcons[2]->SetPlaceMode(static_cast<Toshi::TGUIWidget::PlaceMode>(1));
            m_apHelperIcons[2]->SetParameter(0, gui->FindTextureSection(third));
        }
        m_pDialog->Layout(-1, -1);
    }
}
