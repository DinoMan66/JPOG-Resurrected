// AAwardDinoInParkRequirement: creation from the award file.
#include "AAwardDinoInParkRequirement.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"

// The value is a unit type, an array of them or a group with the unit types and the DNA that is needed.
AAwardRequirement* AAwardDinoInParkRequirement::Create(const PPropertyValue* value, AAwardItem* item, AAwardManager* manager)
{
    AAwardDinoInParkRequirement* requirement = new AAwardDinoInParkRequirement;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_oUnit = pool->Get("unit");
    static Toshi::TPCString s_oDNA = pool->Get("dna");
    if (value->GetType() == PPropertyValue::TYPE_TPCSTRING || value->GetType() == PPropertyValue::TYPE_ARRAY)
    {
        GetUnitList(value, requirement->m_aUnitTypes);
        requirement->m_iDNA = 0;
    }
    else
    {
        if (value->GetType() != PPropertyValue::TYPE_PROPS)
        {
            return 0;
        }
        PProperties* properties = value->GetProperties();
        const PPropertyValue* unit = properties->GetProperty(s_oUnit);
        if (!unit)
        {
            delete requirement;
            return 0;
        }
        GetUnitList(unit, requirement->m_aUnitTypes);
        const PPropertyValue* dna = properties->GetRequiredProperty(s_oDNA, PPropertyValue::TYPE_INT);
        if (!dna)
        {
            delete requirement;
            return 0;
        }
        requirement->m_iDNA = dna->GetInteger();
    }
    return requirement;
}