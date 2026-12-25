// ADinopediaDialog: a page of the dinopedia.
#include "ADinopediaDialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinopediaDialog)

void ADinopediaDialog::SetCurDialog(int dialog)
{
    m_iCurDialog = dialog;
}

int ADinopediaDialog::GetNumDialogs() const
{
    return m_iNumDialogs;
}

void ADinopediaDialog::UpdatePage()
{
}

void ADinopediaDialog::PrevPage()
{
    UpdatePage();
}

void ADinopediaDialog::NextPage()
{
    UpdatePage();
}

void ADinopediaDialog::Reset()
{
    m_iCurDialog = 0;
}

void ADinopediaDialog::HandleRight()
{
}

void ADinopediaDialog::HandleLeft()
{
}

void ADinopediaDialog::HandleDown()
{
    if (m_iCurDialog == m_iNumDialogs - 1)
    {
        m_iCurDialog = 0;
    }
    else
    {
        m_iCurDialog++;
    }
}

void ADinopediaDialog::HandleUp()
{
    if (m_iCurDialog == 0)
    {
        m_iCurDialog = m_iNumDialogs - 1;
    }
    else
    {
        m_iCurDialog--;
    }
}

bool ADinopediaDialog::OnDeactivate()
{
    return AFullScreenDialog::OnDeactivate();
}

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaDialog::GetType() const
{
    return (DINOPEDIA_TYPE)0;
}

const Toshi::TClass& ADinopediaDialog::GetNextDialog() const
{
    if (m_iNumDialogs > 0 && m_iCurDialog != -1)
    {
        return *m_apDialogClasses[m_iCurDialog];
    }
    return m_sClass;
}

bool ADinopediaDialog::OnUpdate(float deltaTime)
{
    return AGameDialog::OnUpdate(deltaTime);
}

bool ADinopediaDialog::OnActivate()
{
    m_iCurDialog = 0;
    return AFullScreenDialog::OnActivate();
}
