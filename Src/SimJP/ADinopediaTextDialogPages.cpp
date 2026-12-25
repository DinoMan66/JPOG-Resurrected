// ADinopediaTextDialog: turns the pages of a long text.
#include "ADinopediaTextDialog.h"
#include "ASoundManager.h"
#include "PGUIDialog.h"
#include "PGUIPushButton.h"

ADinopediaTextDialog::ADinopediaTextDialog()
    : ADinopediaDialog("ADinopediaTextDialog"),
      m_iPage(0),
      m_iNumPages(0)
{
    m_pHeading = m_pDialog->FindNamedChild("Heading");
    m_pTextHeading = m_pDialog->FindNamedChild("Heading1");
    m_pText = m_pDialog->FindNamedChild("Text1");
    m_apIcons[0] = m_pDialog->FindNamedChild("Icon1");
    m_apIcons[1] = m_pDialog->FindNamedChild("Icon2");
    m_pScrollUp = m_pDialog->FindNamedChild("ScrollUp");
    m_pScrollUp->SetVisible(false);
    m_pScrollDown = m_pDialog->FindNamedChild("ScrollDown");
    m_iPage = 0;
    m_apPictures[0] = 0;
    m_apPictures[1] = 0;
}

ADinopediaTextDialog::ADinopediaTextDialog(const char* name)
    : ADinopediaDialog(name),
      m_iPage(0),
      m_iNumPages(0)
{
}

ADinopediaTextDialog::~ADinopediaTextDialog()
{
}

bool ADinopediaTextDialog::OnActivate()
{
    ConnectPushButton(m_oScrollUpListener, m_pDialog, "ScrollUp", this, OnScrollUp);
    ConnectPushButton(m_oScrollDownListener, m_pDialog, "ScrollDown", this, OnScrollDown);
    m_pScrollUp->SetVisible(false);
    if (m_iNumPages > 1)
    {
        m_pScrollDown->SetVisible(true);
    }
    else
    {
        m_pScrollDown->SetVisible(false);
    }
    UpdatePage();
    return true;
}

bool ADinopediaTextDialog::OnDeactivate()
{
    m_iPage = 0;
    m_oScrollUpListener.Disconnect();
    m_oScrollDownListener.Disconnect();
    return true;
}

void ADinopediaTextDialog::NextPage()
{
    if (m_iPage < m_iNumPages - 1)
    {
        m_iPage++;
    }
    else
    {
        ASoundManager::GetInstance()->PlaySound(0xB);
    }
    if (m_iPage == m_iNumPages - 1)
    {
        m_pScrollDown->SetVisible(false);
    }
    else
    {
        m_pScrollDown->SetVisible(true);
    }
    m_pScrollUp->SetVisible(true);
    UpdatePage();
}

void ADinopediaTextDialog::PrevPage()
{
    if (m_iPage > 0)
    {
        m_iPage--;
    }
    else
    {
        ASoundManager::GetInstance()->PlaySound(0xB);
    }
    if (m_iPage == 0)
    {
        m_pScrollUp->SetVisible(false);
    }
    else
    {
        m_pScrollUp->SetVisible(true);
    }
    m_pScrollDown->SetVisible(true);
    UpdatePage();
}
