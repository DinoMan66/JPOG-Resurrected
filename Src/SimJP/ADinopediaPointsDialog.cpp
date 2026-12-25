// ADinopediaPointsDialog (SimJP.exe)
#include "ADialogClasses.h"

bool ADinopediaPointsDialog::OnDeactivate()
{
    return true;
}

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaPointsDialog::GetType() const
{
    return (ADinopediaDialog::DINOPEDIA_TYPE)0;
}

ADinopediaPointsDialog::~ADinopediaPointsDialog()
{
}

void ADinopediaPointsDialog::UpdatePage()
{
    m_pIntroText->SetVisible(true);
    m_apPoints[0]->SetVisible(true);
    m_apPoints[1]->SetVisible(true);
    m_apPoints[2]->SetVisible(true);
    m_apPoints[3]->SetVisible(true);
    m_apPointTexts[0]->SetVisible(true);
    m_apPointTexts[1]->SetVisible(true);
    m_apPointTexts[2]->SetVisible(true);
    m_apPointTexts[3]->SetVisible(true);
}
