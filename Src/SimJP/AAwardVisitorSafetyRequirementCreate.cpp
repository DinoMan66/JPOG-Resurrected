// AAwardVisitorSafetyRequirement: creation from the award file.
#include "AAwardVisitorSafetyRequirement.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

AAwardRequirement* AAwardVisitorSafetyRequirement::Create(const PPropertyValue* value, AAwardItem* item, AAwardManager* manager)
{
    AAwardVisitorSafetyRequirement* requirement = new AAwardVisitorSafetyRequirement;
    if (value->GetType() != PPropertyValue::TYPE_INT)
    {
        return 0;
    }
    requirement->m_iSafety = value->GetInteger();
    return requirement;
}

bool AAwardVisitorSafetyRequirement::IsSatisfied()
{
    return false;
}
