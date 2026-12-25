// AUnitManager: owns every unit of the park and finds them by type and by unique id.
#include "AUnitManager.h"
#include "AUnitFactoryUnitType.h"
#include "TNewDelete.h"
#include "TSystem.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitManager)

AUnitManager::AUnitCreationEvent& AUnitManager::AUnitCreationEvent::operator=(const AUnitCreationEvent& other)
{
    m_pUnit = other.m_pUnit;
    return *this;
}

AUnitManager::AUnitActionEvent& AUnitManager::AUnitActionEvent::operator=(const AUnitActionEvent& other)
{
    m_eAction = other.m_eAction;
    m_pUnit = other.m_pUnit;
    m_pTarget = other.m_pTarget;
    return *this;
}

unsigned int AUnitManager::GetUnitUID()
{
    return m_uiNextUID++;
}

unsigned int AUnitManager::GetNextFreeUnitUID()
{
    return m_uiNextUID;
}

Toshi::TNodeList<AUnitProxyNode>& AUnitManager::GetFastLookupList(unsigned char type)
{
    return m_aFastLookupLists[type];
}


const bool AUnitManager::UnitExistsByUID(unsigned int uid)
{
    return m_oUIDMap.Exists(uid);
}

void AUnitManager::UnitStoreByUID(AUnit& unit, Toshi::TManagedPtr<AUnitProxy>& proxy)
{
    m_oUIDMap.Store(unit, proxy);
}

void AUnitManager::PostDeserialiseLinkUnitPtr(AUnit*& unit)
{
    if (unit == 0)
    {
        unit = 0;
    }
    else
    {
        unit = m_oUIDMap.RetrieveTempPtr(reinterpret_cast<unsigned int>(unit));
    }
}

void AUnitManager::DeserialiseUnitPtr(ASaveData& data, AUnit*& unit)
{
    unsigned int uid;
    data.GetValue("UnitPtr", uid);
    unit = reinterpret_cast<AUnit*>(uid);
}

void AUnitManager::SerialiseUnitPtr(ASaveData& data, AUnit* unit)
{
    unsigned int uid = unit == 0 ? 0 : unit->GetUID();
    data.PutValue("UnitPtr", uid);
}

void AUnitManager::SetFullSimLOD(bool full)
{
    if (full != true)
    {
        m_uiFlags &= ~1;
    }
    else
    {
        m_uiFlags |= 1;
    }
}

bool AUnitManager::IsFullSimLOD()
{
    if ((m_uiFlags & 1) != 0)
    {
        return true;
    }
    return false;
}

void AUnitManager::FastLookupInsert(AUnit& unit, unsigned char type)
{
}

void AUnitManager::SetUnitMovementUpdate(bool update)
{
    m_bUnitMovementUpdate = update;
}

void AUnitManager::SetUnitAestheticUpdate(bool update)
{
    m_bUnitAestheticUpdate = update;
}

void AUnitManager::SetUnitControlUpdate(bool update)
{
    m_bUnitControlUpdate = update;
}

void AUnitManager::DeserialiseUID(ASaveData& data)
{
    data.GetValue("CurrentUID", m_uiNextUID);
}

void AUnitManager::SerialiseUID(ASaveData& data)
{
    data.PutValue("CurrentUID", m_uiNextUID);
}

void AUnitManager::OnDestroy()
{
    DestroyAllUnits();
}

void AUnitManager::ForceHashUnitRelease(AUnit& unit)
{
    m_oUnitHash.UnitRelease(unit);
}

AProxUnit* AUnitManager::UnitHashCompare(AUnit& unit, unsigned int& index, bool all, unsigned int flags, bool(__stdcall* filter)(AUnit*))
{
    return m_oUnitHash.UnitHashCompare(unit, index, all, flags, filter);
}

AUnit* AUnitManager::CreateUnit(AUnitFactoryUnitType* type, const Toshi::TVector3& position, const Toshi::TVector3& direction)
{
    return CreateUnit(type->m_oTypeName, position, direction);
}

AUnitFactory::AUnitFactory()
{
}

// the units whose models are loaded ahead of time
void AUnitManager::PreloadUnits()
{
    PreloadUnit("bpaleo");
    PreloadUnit("balebig");
    PreloadUnit("cow");
}

void AUnitManager::OnDeactivate()
{
    TTask::OnDeactivate();
}
