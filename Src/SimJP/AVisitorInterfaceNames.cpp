// AVisitorInterface: the names shown in the dialogs.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AVisitorInterface.h"
#include "PPropertyValue.h"

void AVisitorInterface::GetVisitorNameAux(PPropertyValue& value)
{
    value = sm_poAllTypes->GetVisitorName(m_oName, sm_poAllTypes->GetTypeInfo(m_ucType).IsMale(), static_cast<AVisitorNameInfo::Style>(1));
}

Toshi::TLString AVisitorInterface::GetVisitorName() const
{
    return sm_poAllTypes->GetVisitorName(m_oName, sm_poAllTypes->GetTypeInfo(m_ucType).IsMale(), static_cast<AVisitorNameInfo::Style>(1));
}
