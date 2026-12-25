// AParams: the list of values passed to a script action.
#include "AParams.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AParams)

AParam& AParams::Param(int index)
{
    return m_pParams[index];
}

void AParams::SetParam(int index, const AParam& param)
{
    m_pParams[index] = param;
}
