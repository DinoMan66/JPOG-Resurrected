// AMissionController: the texts of one objective.
#include "AMissionController.h"

Toshi::TLString AMissionController::GetObjectiveName(int objective)
{
    RefreshObjectiveStrings(m_pObjectives[objective]);
    return m_pObjectives[objective].m_strName;
}

Toshi::TLString AMissionController::GetObjectiveTip(int objective)
{
    RefreshObjectiveStrings(m_pObjectives[objective]);
    return m_pObjectives[objective].m_strTip;
}
