// AUnitInfoState: the state that shows unit information.
#include "AUnitInfoState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitInfoState)

AUnitDialog* AUnitInfoState::GetActiveDialog()
{
    return m_pActiveDialog;
}

bool AUnitInfoState::ProcessMoreInfo(Toshi::TInputInterface::EventType type)
{
    return false;
}
