// ADialogVisibleDinosField: finding the widgets of the four rows.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "AGameDialog.h"
#include "PGUIDialog.h"
#include "TSystem.h"

void ADialogVisibleDinosField::Connect(AGameDialog* dialog)
{
    PGUIDialog* guiDialog = dialog->GetGUIDialog();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_aRows[0].m_pDinoCount = guiDialog->FindNamedChild("DinoCount1");
    m_aRows[1].m_pDinoCount = guiDialog->FindNamedChild("DinoCount2");
    m_aRows[2].m_pDinoCount = guiDialog->FindNamedChild("DinoCount3");
    m_aRows[3].m_pDinoCount = guiDialog->FindNamedChild("DinoCount4");
    m_aRows[0].m_pDinoIcon = guiDialog->FindNamedChild("DinoIcon1");
    m_aRows[1].m_pDinoIcon = guiDialog->FindNamedChild("DinoIcon2");
    m_aRows[2].m_pDinoIcon = guiDialog->FindNamedChild("DinoIcon3");
    m_aRows[3].m_pDinoIcon = guiDialog->FindNamedChild("DinoIcon4");
    m_aRows[0].m_pSpeciesCount = guiDialog->FindNamedChild("SpeciesCount1");
    m_aRows[1].m_pSpeciesCount = guiDialog->FindNamedChild("SpeciesCount2");
    m_aRows[2].m_pSpeciesCount = guiDialog->FindNamedChild("SpeciesCount3");
    m_aRows[3].m_pSpeciesCount = guiDialog->FindNamedChild("SpeciesCount4");
    for (int i = 0; i < 4; i++)
    {
        m_aRows[i].m_pDinoCount->SetParameter(0, locale->GetVolatile(L""));
        m_aRows[i].m_pSpeciesCount->SetParameter(0, locale->GetVolatile(L""));
    }
}
