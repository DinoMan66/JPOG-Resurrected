// AParkEventUnit: a park event about one unit.
#include "AParkEventUnit.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AParkEventUnit)

const Toshi::TManagedPtr<AUnitProxy>& AParkEventUnit::GetUnit() const
{
    return m_oUnit;
}

bool AParkEventUnit::CanDoAction(AParkEvent::ActionType& type)
{
    type = m_eActionType;
    return m_oUnit->m_pUnit != NULL;
}
