// AUnitFactoryUnitType: the destructor. Apart from the class's other functions (TU-split rule, MATCHING_NOTES).
#include "TNewDelete.h"
#include "AUnitFactoryUnitType.h"
#include "AGeomTemplate.h"
#include "APrim.h"
#include "ASimJPTerrain.h"
#include "ASteer.h"
#include "AUnitStaticData.h"
#include "PProperties.h"

AUnitFactoryUnitType::~AUnitFactoryUnitType()
{
    int count = m_aUnitStaticData.Count();
    for (int i = 0; i < count; i++)
    {
        delete m_aUnitStaticData[i];
    }
    m_aUnitStaticData.Clear();
    delete m_pSteerTraits;
    delete m_pProperties;
    for (Toshi::TArray<APrim*>::Iterator it = m_aoPrims.Begin(); it.IsValid(); ++it)
    {
        delete *it;
    }
    delete m_pCollisionTemplate;
    for (int footprint = 0; footprint < 4; footprint++)
    {
        delete m_apFootprintData[footprint];
    }
}
