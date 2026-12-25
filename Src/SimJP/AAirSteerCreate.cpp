// AAirSteer: the settings of a flying unit.
#include "AAirSteer.h"
#include "AActiveUnit.h"
#include "AUnitFactoryUnitType.h"
#include "TSystem.h"

bool AAirSteer::Imp_Create(const ASteerTraits& traits, const Toshi::TVector3& position, int lod)
{
    m_oTraits = traits;
    SetPosition(const_cast<Toshi::TVector3&>(position));
    AUnitFactoryUnitType* typeInfo = m_pUnitProxy->GetUnit()->GetTypeInfo();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString section = pool->Get("UnitSpecific");
    typeInfo->GetUnitAttribute(m_fMaxForceForwards, pool->Get("MaxForceForwards"), section);
    typeInfo->GetUnitAttribute(m_fMaxForceRight, pool->Get("MaxForceRight"), section);
    typeInfo->GetUnitAttribute(m_fMaxForceUp, pool->Get("MaxForceUp"), section);
    typeInfo->GetUnitAttribute(m_fMaxForceDown, pool->Get("MaxForceDown"), section);
    typeInfo->GetUnitAttribute(m_fMaxAccelPosRot, pool->Get("MaxAccelPosRot"), section);
    typeInfo->GetUnitAttribute(m_fMaxAccelNegRot, pool->Get("MaxAccelNegRot"), section);
    typeInfo->GetUnitAttribute(m_fRotationalDamping, pool->Get("RotationalDamping"), section);
    typeInfo->GetUnitAttribute(m_fElevateArrivalUp, pool->Get("ElevateArrivalDistUp"), section);
    typeInfo->GetUnitAttribute(m_fElevateArrivalDown, pool->Get("ElevateArrivalDistDown"), section);
    typeInfo->GetUnitAttribute(m_fMaxSpeedUp, pool->Get("MaxSpeedUp"), section);
    typeInfo->GetUnitAttribute(m_fMaxSpeedDown, pool->Get("MaxSpeedDown"), section);
    typeInfo->GetUnitAttribute(m_fCrossSectionalArea_Side, pool->Get("CrossSectionalArea_Side"), section);
    typeInfo->GetUnitAttribute(m_fCrossSectionalArea_Front, pool->Get("CrossSectionalArea_Front"), section);
    typeInfo->GetUnitAttribute(m_fCrossSectionalArea_Top, pool->Get("CrossSectionalArea_Top"), section);
    typeInfo->GetUnitAttribute(m_fDragCoeff_Side, pool->Get("DragCoeff_Side"), section);
    typeInfo->GetUnitAttribute(m_fDragCoeff_Front, pool->Get("DragCoeff_Front"), section);
    typeInfo->GetUnitAttribute(m_fDragCoeff_Top, pool->Get("DragCoeff_Top"), section);
    static_cast<AVisibleUnit*>(m_pUnitProxy->GetUnit())->SetHashing(true);
    return true;
}
