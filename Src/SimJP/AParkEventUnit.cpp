// AParkEventUnit: a park event about one unit.
#include "AParkEventUnit.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AParkEventUnit)

bool AParkEventUnit::CanDoAction(AParkEvent::ActionType& type)
{
    type = m_eActionType;
    return m_oUnit->m_pUnit != NULL;
}
