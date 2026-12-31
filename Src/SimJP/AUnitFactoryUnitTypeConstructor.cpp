// AUnitFactoryUnitType: construction.
#include "AUnitFactoryUnitType.h"
#include "AGeomTemplate.h"
#include "TNewDelete.h"

AUnitFactoryUnitType::AUnitFactoryUnitType()
    : m_pProperties(0),
      m_pClass(0),
      m_uiNumUnits(0),
      m_aUnitStaticData(10),
      m_pSteerTraits(0),
      m_iNumUnitsAllowed(0),
      m_pCollisionTemplate(0),
      m_aoPrims(10)
{
    m_pCollisionTemplate = new AGeomTemplate;
    for (int i = 0; i < 4; i++)
    {
        m_apFootprintData[i] = 0;
        m_abCalcFootprintData[i] = false;
    }
}
