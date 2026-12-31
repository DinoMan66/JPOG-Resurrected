// ADialogVisibleDinosField: destruction, which clears the numbers of the rows.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "TGUIWidget.h"
#include "TLString.h"
#include "TNewDelete.h"

ADialogVisibleDinosField::~ADialogVisibleDinosField()
{
    for (int i = 0; i < 4; i++)
    {
        if (m_aRows[i].m_pDinoCount)
        {
            m_aRows[i].m_pDinoCount->SetParameter(0, Toshi::TLString());
        }
        if (m_aRows[i].m_pSpeciesCount)
        {
            m_aRows[i].m_pSpeciesCount->SetParameter(0, Toshi::TLString());
        }
    }
}
