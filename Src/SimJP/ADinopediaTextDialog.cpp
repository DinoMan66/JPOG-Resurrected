// ADinopediaTextDialog: a dinopedia page of text.
#include "ADinopediaTextDialog.h"
#include "TNewDelete.h"
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "PGUIDialog.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinopediaTextDialog)

void ADinopediaTextDialog::HandleDown()
{
    NextPage();
}

void ADinopediaTextDialog::HandleUp()
{
    PrevPage();
}

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaTextDialog::GetType() const
{
    return (DINOPEDIA_TYPE)0;
}

bool __stdcall ADinopediaTextDialog::OnScrollDown(ADinopediaTextDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event)
{
    dialog->HandleDown();
    return true;
}

bool __stdcall ADinopediaTextDialog::OnScrollUp(ADinopediaTextDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event)
{
    dialog->HandleUp();
    return true;
}

void ADinopediaTextDialog::UpdatePage()
{
    if (m_pTextHeading)
    {
        m_pTextHeading->SetVisible(true);
    }
    if (m_pText)
    {
        m_pText->SetVisible(true);
    }
    Toshi::TManagedPtr<Toshi::TGUIInterface> guiInterface = AGUISystem::GetGUISystem()->GetGUIInterface();
    if (m_apPictures[0])
    {
        m_apIcons[0]->SetVisible(true);
        m_apIcons[0]->SetParameter(0, m_apPictures[0]);
    }
    else
    {
        m_apIcons[0]->SetVisible(false);
    }
    if (m_apPictures[1])
    {
        m_apIcons[1]->SetVisible(true);
        m_apIcons[1]->SetParameter(0, m_apPictures[1]);
    }
    else
    {
        m_apIcons[1]->SetVisible(false);
    }
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
}
