// AAwardVisitorEntryRequirement: creation from the award file.
#include "AAwardVisitorEntryRequirement.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"

AAwardRequirement* AAwardVisitorEntryRequirement::Create(const PPropertyValue* value, AAwardItem* item, AAwardManager* manager)
{
    AAwardVisitorEntryRequirement* requirement = new AAwardVisitorEntryRequirement;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_oType = pool->Get("type");
    static Toshi::TPCString s_oCount = pool->Get("count");
    if (value->GetType() != PPropertyValue::TYPE_PROPS)
    {
        return 0;
    }
    PProperties* properties = value->GetProperties();
    const PPropertyValue* type = properties->GetRequiredProperty(s_oType, PPropertyValue::TYPE_INT);
    if (!type)
    {
        delete requirement;
        return 0;
    }
    requirement->m_iType = type->GetInteger();
    const PPropertyValue* count = properties->GetRequiredProperty(s_oCount, PPropertyValue::TYPE_INT);
    if (!count)
    {
        delete requirement;
        return 0;
    }
    requirement->m_iCount = count->GetInteger();
    return requirement;
}