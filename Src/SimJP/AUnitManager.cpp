// AUnitManager: owns every unit of the park and finds them by type and by unique id.
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "TNewDelete.h"
#include "TSystem.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitManager)

AUnitManager::AUnitCreationEvent::AUnitCreationEvent(AUnit* unit)
{
    m_pUnit = unit;
}

AUnitManager::AUnitCreationEvent& AUnitManager::AUnitCreationEvent::operator=(const AUnitCreationEvent& other)
{
    m_pUnit = other.m_pUnit;
    return *this;
}

AUnitManager::AUnitActionEvent::AUnitActionEvent(AActionValues::AActionTypes action, const AUnit* unit, const AUnit* target)
{
    m_eAction = action;
    m_pUnit = unit;
    m_pTarget = target;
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

Toshi::TNodeList<AUnit>& AUnitManager::GetUnitList()
{
    return m_oUnitList;
}

AUnitManager* __stdcall AUnitManager::GetUnitManager()
{
    return ms_pUnitManager;
}

AUnitFactory* AUnitManager::GetUnitFactory()
{
    return &m_oUnitFactory;
}

Toshi::TNodeList<AUnitProxyNode>& AUnitManager::GetTypeLookupList(UnitSortingListType type)
{
    return m_aTypeLookupLists[type];
}

Toshi::TNodeList<AUnitProxyNode>& AUnitManager::GetFastLookupList(unsigned char type)
{
    return m_aFastLookupLists[type];
}

ADiseaseManager* AUnitManager::GetDiseaseManager()
{
    return m_pDiseaseManager;
}

AFlockManager* AUnitManager::GetFlockManager()
{
    return m_pFlockManager;
}

AUnitIcons* AUnitManager::GetUnitIcons()
{
    return m_pUnitIcons;
}

AUnitBehaviourMgr* AUnitManager::GetBehaviourManager()
{
    return m_pBehaviourManager;
}

AUnitNNManager* AUnitManager::GetNNetManager()
{
    return m_pNNetManager;
}

AUnit* AUnitManager::UnitRetrieveByUID_TempPtr(unsigned int uid)
{
    return m_oUIDMap.f499050(uid);
}

const bool AUnitManager::UnitExistsByUID(unsigned int uid)
{
    return m_oUIDMap.Exists(uid);
}

void AUnitManager::UnitRetrieveByUID(unsigned int uid, Toshi::TManagedPtr<AUnitProxy>& proxy)
{
    m_oUIDMap.f498f80(uid, proxy);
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
        unit = m_oUIDMap.f499050(reinterpret_cast<unsigned int>(unit));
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
    unsigned int uid = unit != 0 ? unit->GetUID() : 0;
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

AUnitFactoryUnitType* AUnitManager::GetUnitType(const Toshi::TPCString& name)
{
    return m_oUnitFactory.GetUnitType(name);
}

AUnitFactoryUnitType* AUnitManager::GetUnitType(const char* name)
{
    return m_oUnitFactory.GetUnitType(Toshi::TSystem::GetCStringPool()->Get(name));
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
