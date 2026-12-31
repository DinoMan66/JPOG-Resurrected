// ACreditsState: the slides of the credits.
#include "AStateClasses.h"
#include "ADialogClasses.h"
#include "ARootState.h"
#include "TSystem.h"
#include "AGUISystem.h"
#include "AMusicManager.h"
#include "PGUIDialog.h"
#include "PPropertyReader.h"
#include "TGUIScreen.h"
#include "TNewDelete.h"

ACreditsState::ACreditsState(const char* name)
    : m_pDialog(0), m_unk70(10), m_unk80(5.0f), m_unk84(0.0f), m_unk8C(1)
{
    Toshi::TSystem::GetCStringPool();
    m_pDialog = AGUISystem::GetGUISystem()->GetSkuDialog(name);
}

void ACreditsState::OnInsertion()
{
    ARootState::OnInsertion();
    SetDialog();
    m_oHUDState.SetBackgroundMatLib("Data/Matlibs/bkg_JPLogo.tml");
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x4008));
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    AGUISystem::GetGUISystem()->GetCachedGameDialog(&AWindowsOptionsDialog::m_sClass)->GetGUIDialog()->SetVisible(false);
    Load("Data/Credits.ini");
}

void ACreditsState::OnActivate()
{
    AMusicManager* musicManager = AMusicManager::GetInstance();
    ARootState::OnActivate();
    AGUISystem::GetGUISystem()->PushDialog(static_cast<AGUISystem::DialogLocation>(1));
    m_pDialog->SetVisible(true);
    m_pDialog->RequestFocus();
    if (musicManager->GetCurrentTrack() != 0x1D)
    {
        musicManager->PlayTrack(static_cast<AMusic::MUSICID>(0x1D), 0);
    }
}

void ACreditsState::OnDeactivate()
{
    m_pDialog->SetVisible(false);
    AGUISystem::GetGUISystem()->PopDialog();
    if (AMusicManager::GetInstance())
    {
        AMusicManager::GetInstance()->StopAllMusic();
    }
    m_unk8C = 1;
    firstUpdate = true;
}

bool ACreditsState::ShowSlide()
{
    AGUIGameHUD& hudState = m_oHUDState;
    hudState.SetBackgroundMatLib(m_sBackground);
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
    m_pDialog->SetVisible(true);
    return true;
}

ACreditsState::~ACreditsState()
{
}

void ACreditsState::OnRemoval()
{
    if (m_pDialog)
    {
        AGUISystem::GetGUISystem()->RemoveDialog(m_pDialog);
    }
    m_unk70.Clear();
    AGUISystem::GetGUISystem()->GetCachedGameDialog(&AWindowsOptionsDialog::m_sClass)->GetGUIDialog()->SetVisible(true);
    ARootState::OnRemoval();
}

bool ACreditsState::Load(const char* fileName)
{
    PPropertyReader reader;
    if (reader.Load(fileName, m_oProperties) == false)
    {
        return false;
    }
    m_unk88 = m_oProperties.GetPropertyCount();
    return true;
}

// Centres the dialog, a tenth of the screen from the top, but above the bottom margin.
void ACreditsState::SetDialog()
{
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    Toshi::TGUIScreen* screen = guiSystem->GetScreen();
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
    guiSystem->AddDialog(m_pDialog);
    int width = m_pDialog->GetWidth();
    int height = m_pDialog->GetHeight();
    int y = screen->GetHeight() / 10;
    if (height + y > screen->GetHeight() - AGUISystem::SCREEN_MARGIN_BOTTOM)
    {
        y = screen->GetHeight() - height - AGUISystem::SCREEN_MARGIN_BOTTOM;
    }
    m_pDialog->SetPosition((screen->GetWidth() - width) / 2, y);
}

// Shows the slide with the number: its template (a dialog), background, titles and the persons below them.
bool ACreditsState::FindSlide(int number)
{
    for (int i = 0; i < NUM_PERSONS; i++)
    {
        m_apPersons[i] = 0;
    }
    for (int j = 0; j < NUM_TITLES; j++)
    {
        m_apTitles[j] = 0;
    }
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TPCString slideKey = pool->Get("Slide");
    Toshi::TPCString titleKey = pool->Get("Title");
    Toshi::TPCString slideNumKey = pool->Get("SlideNum");
    Toshi::TPCString templateKey = pool->Get("Template");
    Toshi::TPCString backgroundKey = pool->Get("Background");
    Toshi::TPCString personKey = pool->Get("Person");
    int slideNumber = 0;
    for (Toshi::TQList<PProperties::PProperty>::Iterator slide = m_oProperties.Begin(); slide != m_oProperties.End(); ++slide)
    {
        if (slide->GetName().GetName() != slideKey)
        {
            continue;
        }
        slideNumber++;
        PProperties* properties = slide->GetValue()->GetProperties();
        if (slideNumber != number)
        {
            continue;
        }
        int row = 0;
        for (Toshi::TQList<PProperties::PProperty>::Iterator it = properties->Begin(); it != properties->End(); ++it)
        {
            const Toshi::TPCString& key = it->GetName().GetName();
            if (key == templateKey)
            {
                Toshi::TPCString templateName(it->GetValue()->GetTPCString());
                if (templateName != m_pDialog->GetName())
                {
                    if (m_pDialog)
                    {
                        AGUISystem::GetGUISystem()->RemoveDialog(m_pDialog);
                    }
                    m_pDialog = AGUISystem::GetGUISystem()->GetSkuDialog(templateName.GetCString());
                    SetDialog();
                }
                Toshi::TCString widgetName;
                for (int person = 0; person < NUM_PERSONS; person++)
                {
                    widgetName.Format("Person%d", person + 1);
                    m_apPersons[person] = m_pDialog->FindNamedChild(widgetName.GetString(0));
                    if (m_apPersons[person])
                    {
                        m_apPersons[person]->SetState(4u, 0u);
                        m_apPersons[person]->SetParameter(0, PPropertyValue());
                        m_apPersons[person]->SetPlaceMode(Toshi::TGUIWidget::PLACE_MODE_0);
                    }
                }
                for (int title = 0; title < NUM_TITLES; title++)
                {
                    widgetName.Format("Title%d", title + 1);
                    m_apTitles[title] = m_pDialog->FindNamedChild(widgetName.GetString(0));
                    if (m_apTitles[title])
                    {
                        m_apTitles[title]->SetState(4u, 0u);
                        m_apTitles[title]->SetParameter(0, PPropertyValue());
                        m_apTitles[title]->SetPlaceMode(Toshi::TGUIWidget::PLACE_MODE_0);
                    }
                }
            }
            else if (key == backgroundKey)
            {
                m_sBackground = static_cast<const char*>(it->GetValue()->GetTPCString().GetCString());
            }
            else if (key == titleKey)
            {
                // An empty row above every title but the first
                if (row > 0)
                {
                    if (m_apTitles[row])
                    {
                        m_apTitles[row]->SetState(4u, 4u);
                        m_apTitles[row]->SetPlaceMode(Toshi::TGUIWidget::PLACE_MODE_1);
                    }
                    row++;
                }
                if (m_apTitles[row])
                {
                    m_apTitles[row]->SetParameter(0, it->GetValue()->GetTLString());
                    m_apTitles[row]->SetState(4u, 4u);
                    m_apTitles[row]->SetPlaceMode(Toshi::TGUIWidget::PLACE_MODE_1);
                }
            }
            else if (key == personKey)
            {
                const PPropertyValue* value = it->GetValue();
                if (value->IsType(PPropertyValue::TYPE_TPCSTRING))
                {
                    it->SetValue(PPropertyValue(locale->GetTemporary(Toshi::TWString(value->GetTPCString().GetCString().GetString(0)))));
                }
                if (m_apPersons[row])
                {
                    m_apPersons[row]->SetParameter(0, value->GetTLString());
                    m_apPersons[row]->SetState(4u, 4u);
                    m_apPersons[row]->SetPlaceMode(Toshi::TGUIWidget::PLACE_MODE_1);
                }
                row++;
            }
        }
        return true;
    }
    return true;
}
