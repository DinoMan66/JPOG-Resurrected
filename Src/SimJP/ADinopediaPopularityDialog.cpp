// ADinopediaPopularityDialog: the dinopedia popularity page.
#include "ADinopediaPopularityDialog.h"
#include "ASoundManager.h"
#include "PGUIDialog.h"
#include "TGUIWidget.h"
#include "PGUIPushButton.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinopediaPopularityDialog)

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaPopularityDialog::GetType() const
{
    return DINOPEDIA_TYPE_4;
}

void ADinopediaPopularityDialog::HandleDown()
{
    NextPage();
}

void ADinopediaPopularityDialog::HandleUp()
{
    PrevPage();
}

bool ADinopediaPopularityDialog::OnDeactivate()
{
    m_iPage = 0;
    s_fRoationCount = 0.0f;
    s_iCurCarn = 0;
    s_iCurHerb = 0;
    m_oScrollUpListener.Disconnect();
    m_oScrollDownListener.Disconnect();
    return true;
}

bool __stdcall ADinopediaPopularityDialog::OnScrollDown(ADinopediaPopularityDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event)
{
    dialog->HandleDown();
    return true;
}

bool __stdcall ADinopediaPopularityDialog::OnScrollUp(ADinopediaPopularityDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event)
{
    dialog->HandleUp();
    return true;
}

bool ADinopediaPopularityDialog::OnActivate()
{
    ConnectPushButton(m_oScrollUpListener, m_pDialog, "ScrollUp", this, OnScrollUp);
    ConnectPushButton(m_oScrollDownListener, m_pDialog, "ScrollDown", this, OnScrollDown);
    m_unk100->SetState(4u, 0u);
    m_unk104->SetState(4u, 4u);
    m_unk9C->SetState(4u, 4u);
    m_unk9C->SetParameter(0, m_apRotationTextures[s_aRotationLoop[0][0][0]]);
    m_unkA0->SetState(4u, 4u);
    m_unkA0->SetParameter(0, m_apRotationTextures[s_aRotationLoop[0][1][0]]);
    s_fRoationCount = 0.0f;
    s_iCurCarn = 0;
    s_iCurHerb = 0;
    UpdatePage();
    return true;
}

// Shows the carnivore and the herbivore of the page.
void ADinopediaPopularityDialog::PrevPage()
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
        m_unk100->SetState(4u, 0u);
    }
    else
    {
        m_unk100->SetState(4u, 4u);
    }
    m_unk104->SetState(4u, 4u);
    s_fRoationCount = 0.0f;
    s_iCurCarn = 0;
    s_iCurHerb = 0;
    if (s_aRotationLoop[m_iPage][0][0] != -1)
    {
        m_unk9C->SetState(4u, 4u);
        m_unk9C->SetParameter(0, m_apRotationTextures[s_aRotationLoop[m_iPage][0][0]]);
    }
    else
    {
        m_unk9C->SetState(4u, 0u);
    }
    if (s_aRotationLoop[m_iPage][1][0] != -1)
    {
        m_unkA0->SetState(4u, 4u);
        m_unkA0->SetParameter(0, m_apRotationTextures[s_aRotationLoop[m_iPage][1][0]]);
    }
    else
    {
        m_unkA0->SetState(4u, 0u);
    }
    UpdatePage();
}

void ADinopediaPopularityDialog::NextPage()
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
        m_unk104->SetState(4u, 0u);
    }
    else
    {
        m_unk104->SetState(4u, 4u);
    }
    m_unk100->SetState(4u, 4u);
    s_fRoationCount = 0.0f;
    s_iCurCarn = 0;
    s_iCurHerb = 0;
    if (s_aRotationLoop[m_iPage][0][0] != -1)
    {
        m_unk9C->SetState(4u, 4u);
        m_unk9C->SetParameter(0, m_apRotationTextures[s_aRotationLoop[m_iPage][0][0]]);
    }
    else
    {
        m_unk9C->SetState(4u, 0u);
    }
    if (s_aRotationLoop[m_iPage][1][0] != -1)
    {
        m_unkA0->SetState(4u, 4u);
        m_unkA0->SetParameter(0, m_apRotationTextures[s_aRotationLoop[m_iPage][1][0]]);
    }
    else
    {
        m_unkA0->SetState(4u, 0u);
    }
    UpdatePage();
}
