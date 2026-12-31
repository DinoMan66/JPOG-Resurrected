// AFossilHuntManager: the settings of the fossil hunts.
#include "AFossilHuntManager.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TSystem.h"

void AFossilHuntManager::LoadData(const PProperties* properties)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_oMaxDinos = pool->Get("MaxDinos");
    static Toshi::TPCString s_oBaseCRPLevel = pool->Get("BaseCRPLevel");
    static Toshi::TPCString s_oBaseDigTime = pool->Get("BaseDigTime");
    static Toshi::TPCString s_oAlwaysHave5Star = pool->Get("AlwaysHave5Star");
    const PPropertyValue* value = properties->GetRequiredProperty(s_oMaxDinos, PPropertyValue::TYPE_INT);
    if (value)
    {
        m_iMaxDinos = value->GetInteger();
    }
    value = properties->GetRequiredProperty(s_oBaseCRPLevel, PPropertyValue::TYPE_INT);
    if (value)
    {
        m_iBaseCRPLevel = value->GetInteger();
    }
    value = properties->GetRequiredProperty(s_oBaseDigTime, PPropertyValue::TYPE_FLOAT);
    if (value)
    {
        m_fBaseDigTime = value->GetFloat();
    }
    value = properties->GetRequiredProperty(s_oAlwaysHave5Star, PPropertyValue::TYPE_INT);
    if (value)
    {
        m_bAlwaysHave5Star = value->GetInteger() != 0;
    }
}
