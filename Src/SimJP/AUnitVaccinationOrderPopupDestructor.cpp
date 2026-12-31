// AUnitVaccinationOrderPopup: destruction.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AUnitVaccinationOrderPopup.h"
#include "TGUIWidget.h"
#include "TLString.h"

AUnitVaccinationOrderPopup::~AUnitVaccinationOrderPopup()
{
    if (m_pSpeciesTotalCost)
    {
        m_pSpeciesTotalCost->SetParameter(0, Toshi::TLString());
    }
    if (m_pUnitTotalCost)
    {
        m_pUnitTotalCost->SetParameter(0, Toshi::TLString());
    }
    if (m_pUnitCostEquation)
    {
        m_pUnitCostEquation->SetParameter(0, Toshi::TLString());
    }
    if (m_pSpeciesCostEquation)
    {
        m_pSpeciesCostEquation->SetParameter(0, Toshi::TLString());
    }
    m_oFocusListener.Disconnect();
}
