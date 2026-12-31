// AConstants: the game wide tuning constants.
#include "AConstants.h"
#include "TNewDelete.h"
#include "AUnitFactoryUnitType.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "TSystem.h"

float AConstants::m_aFloatConstants[708];
int AConstants::m_aIntConstants[154];
Toshi::TVector3 AConstants::m_aVector3Constants[42];
bool AConstants::m_bInitialised;

// Reads every constant from Data/Constant.ini; a constant that the file leaves out stays 0.
void AConstants::Initialise()
{
    PPropertyReader reader;
    PProperties properties;
    if (reader.Load("Data/Constant.ini", properties) == false)
    {
        return;
    }
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    // one counter for the three loops: the compiler keeps a for loop's variable in the enclosing scope
    int i;
    const PPropertyValue* value = properties.GetProperty(pool->Get("FloatConstants"));
    const PProperties* floats = value->GetProperties();
    for (i = 0; i < 708; i++)
    {
        m_aFloatConstants[i] = 0.0f;
        AUnitFactoryUnitType::GetUnitAttribute(m_aFloatConstants[i],
                                               Toshi::TSystem::GetCStringPool()->Get(AConstantTypes::sm_caszFloatConstantNames[i]), floats);
    }
    value = properties.GetProperty(pool->Get("IntConstants"));
    const PProperties* ints = value->GetProperties();
    for (i = 0; i < 154; i++)
    {
        m_aIntConstants[i] = 0;
        AUnitFactoryUnitType::GetUnitAttribute(m_aIntConstants[i],
                                               Toshi::TSystem::GetCStringPool()->Get(AConstantTypes::sm_caszIntConstantNames[i]), ints);
    }
    value = properties.GetProperty(pool->Get("Vector3Constants"));
    const PProperties* vectors = value->GetProperties();
    for (i = 0; i < 42; i++)
    {
        m_aVector3Constants[i] = Toshi::TVector3::VEC_ZERO;
        AUnitFactoryUnitType::GetUnitAttribute(m_aVector3Constants[i],
                                               Toshi::TSystem::GetCStringPool()->Get(AConstantTypes::sm_caszVector3ConstantNames[i]), vectors);
    }
    m_bInitialised = true;
}


AConstants::~AConstants()
{
}

AConstants::AConstants()
{
}
