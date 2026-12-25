// AUnitVaccinationOrderPopup: when the buttons can be pressed.
#include "ADiseaseManager.h"
#include "AUnitVaccinationOrderPopup.h"
#include "PGUIDialog.h"
#include "TSystem.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "AParkManager.h"
#include "ASoundManager.h"
#include "ARootStateController.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AUnitManager.h"
#include "AUnitDinosaur.h"
#include "AStateClasses.h"

bool AUnitVaccinationOrderPopup::EnableUnitButton() const
{
    bool enable = m_iSelectedRow >= 0;
    AUnit* unit = m_pAttachedUnit == 0 ? 0 : m_pAttachedUnit->GetUnit();
    if (enable && unit && !unit->IsUnitDead() && unit->IsDinosaur())
    {
        enable &= !static_cast<AUnitDinosaur*>(unit)->IsVaccinated(m_eSelectedDisease);
    }
    return enable;
}

bool AUnitVaccinationOrderPopup::EnableSpeciesButton() const
{
    bool enable = m_iSelectedRow >= 0;
    enable &= m_iNumUnvaccinated > 0;
    return enable;
}