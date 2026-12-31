// ASafariSteer::Imp_Create: a safari jeep starts where it is placed, at rest and with a full tank.
#include "ASafariSteer.h"
#include "AActiveUnit.h"
#include "AUnitFactoryUnitType.h"
#include "ASimJPTerrain.h"
#include "TNewDelete.h"
#include "TSystem.h"

// The collision box covers one block of the terrain; the turn rate comes from the unit's file, 0.5 when it has none
bool ASafariSteer::Imp_Create(const ASteerTraits& traits, const Toshi::TVector3& position, int)
{
    m_pTraits = const_cast<ASteerTraits*>(&traits);
    Toshi::TVector3 zero(0.0f, 0.0f, 0.0f);
    m_oFacing = zero;
    m_oDFacing = zero;
    m_oPosition = position;
    m_oDesiredPosition = m_oPosition;
    float blockSize = static_cast<float>(ASimJPTerrain::s_uiTerrainUIBlockSize);
    m_oUnk104.CreateBoundingBox(Toshi::TVector2(0.0f, 0.0f), Toshi::TVector2(0.0f, 1.0f), blockSize, blockSize);
    AUnitFactoryUnitType* typeInfo = m_pUnitProxy->GetUnit()->GetTypeInfo();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString section = pool->Get("UnitSpecific");
    if (typeInfo->GetUnitAttribute(m_fMaxTurnRate, pool->Get("UserControlledNHRate"), section) == false)
    {
        m_fMaxTurnRate = 0.5f;
    }
    LoadUnitSpecificData();
    m_fFuel = m_fMaxFuel;
    m_uiFlags &= ~0x200;
    for (int i = 0; i < 5; i++)
    {
        m_oUnk348.InsertTail(new AUnitProxyNode);
    }
    return true;
}
