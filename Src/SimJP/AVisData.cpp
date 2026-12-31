// AVisData: the figures of one visitor attraction.
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AVisData.h"
#include "AUnitFactoryUnitType.h"
#include "AUnit.h"
#include "TLString.h"
#include "TSystem.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AVisData)



int AVisData::GetVisitorCapacityStep() const
{
    return m_iVisitorCapacityStep;
}

int AVisData::GetMaxVisitorCapacity() const
{
    return m_iMaxVisitorCapacity;
}

int AVisData::GetMinVisitorCapacity() const
{
    return m_iMinVisitorCapacity;
}


const Toshi::TLString& AVisData::GetAttractionName(int index) const
{
    return m_aAttractionNames[index];
}

// The names of the attraction are the texts "Unit_<type>_uname_0" to "Unit_<type>_uname_3"
// The figures of the attraction; "Capacity", "Quality" and "Duration" set all of their range at once
void AVisData::Initialise(const PProperties* properties)
{
    AUnitStaticData::Initialise(properties);
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_oDegTimeRate = pool->Get("DegTimeRate");
    static Toshi::TPCString s_oDegVisRate = pool->Get("DegVisRate");
    static Toshi::TPCString s_oCapacity = pool->Get("Capacity");
    static Toshi::TPCString s_oMinCapacity = pool->Get("MinCapacity");
    static Toshi::TPCString s_oMaxCapacity = pool->Get("MaxCapacity");
    static Toshi::TPCString s_oInitialCapacity = pool->Get("InitialCapacity");
    static Toshi::TPCString s_oStepCapacity = pool->Get("StepCapacity");
    static Toshi::TPCString s_oMinVisitorFee = pool->Get("MinVisitorFee");
    static Toshi::TPCString s_oMaxVisitorFee = pool->Get("MaxVisitorFee");
    static Toshi::TPCString s_oInitialVisitorFee = pool->Get("InitialVisitorFee");
    static Toshi::TPCString s_oVisitorFeeStep = pool->Get("VisitorFeeStep");
    static Toshi::TPCString s_oExpectedVisitorFee = pool->Get("ExpectedVisitorFee");
    static Toshi::TPCString s_oQuality = pool->Get("Quality");
    static Toshi::TPCString s_oBaseQuality = pool->Get("BaseQuality");
    static Toshi::TPCString s_oRangeQuality = pool->Get("RangeQuality");
    static Toshi::TPCString s_oDuration = pool->Get("Duration");
    static Toshi::TPCString s_oBaseDuration = pool->Get("BaseDuration");
    static Toshi::TPCString s_oRangeDuration = pool->Get("RangeDuration");
    AUnitFactoryUnitType::GetUnitAttribute(m_fDegTimeRate, s_oDegTimeRate, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fDegVisitorRate, s_oDegVisRate, properties);
    int capacity;
    if (AUnitFactoryUnitType::GetUnitAttribute(capacity, s_oCapacity, properties))
    {
        m_iMinVisitorCapacity = capacity;
        m_iMaxVisitorCapacity = capacity;
        m_iInitialVisitorCapacity = capacity;
    }
    AUnitFactoryUnitType::GetUnitAttribute(m_iMinVisitorCapacity, s_oMinCapacity, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iMaxVisitorCapacity, s_oMaxCapacity, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iInitialVisitorCapacity, s_oInitialCapacity, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iVisitorCapacityStep, s_oStepCapacity, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iMinVisitorFee, s_oMinVisitorFee, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iMaxVisitorFee, s_oMaxVisitorFee, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iInitialVisitorFee, s_oInitialVisitorFee, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iVisitorFeeStep, s_oVisitorFeeStep, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iExpectedVisitorFee, s_oExpectedVisitorFee, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fBaseQuality, s_oQuality, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fBaseQuality, s_oBaseQuality, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fRangeQuality, s_oRangeQuality, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fBaseDuration, s_oDuration, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fBaseDuration, s_oBaseDuration, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fRangeDuration, s_oRangeDuration, properties);
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    for (int i = 0; i < 4; i++)
    {
        m_aAttractionNames[i] = locale->Get(0x1c2b);
    }
}

void AVisData::InitialiseNames(AUnit& unit)
{
    Toshi::TSystem::GetCStringPool();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TPCString typeName = unit.GetTypeInfo()->m_oTypeName;
    Toshi::TCString prefix = "Unit_" + *typeName + "_uname_";
    for (int i = 0; i < 4; i++)
    {
        char number[4];
        Toshi::TSystem::StringIntToString(i, number, 10);
        Toshi::TCString name = prefix;
        name += number;
        m_aAttractionNames[i] = locale->Get(static_cast<const char*>(name));
    }
}
