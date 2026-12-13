// AUnitManager (SimJP.exe): owns every unit of the park.
#ifndef AUNITMANAGER_H
#define AUNITMANAGER_H
#define TNODELIST_NO_DTOR
#include "TManagedPtr.h"
#include "TArray.h"
#include "AUnitHash.h"
#include "TObject.h"
#include "AUnit.h"
#include "TNodeList.h"
#include "AActionValues.h"

class AUnitProxy;

class AUnit;

class ADiseaseManager;
class AFlockManager;
class AUnitBehaviourMgr;
class AUnitIcons;
class AUnitNNManager;
class AUnitProxyNode;
class ASaveData;

#include "ASaveData.h"

using Toshi::TClass;
using Toshi::TObject;

class AUIDMap : public Toshi::TObject
{
    friend class AUnitProxy;
public:
    void Retrieve(unsigned int uid, Toshi::TManagedPtr<AUnitProxy>& proxy);
    AUnit* f499050(unsigned int uid);
    bool Exists(unsigned int uid);
    void f498f80(unsigned int uid, Toshi::TManagedPtr<AUnitProxy>& proxy);
public:
    /* 0x04 */ class AUnitManager* m_pUnitManager;
    void Create(AUnitManager& manager);
    void Store(AUnit& unit, Toshi::TManagedPtr<AUnitProxy>& proxy);

private:
    void Store(AUnit* unit, unsigned int uid, Toshi::TManagedPtr<AUnitProxy>& proxy);
    const unsigned int HashMap(unsigned int uid);

    TOSHI_DECLARE_CLASS(AUIDMap)

public:
    AUIDMap();

private:
    /* 0x08 */ unsigned char m_unk08[0x8010];

private:
    void DeleteProxy(AUnitProxy&);
};

class AUnitFactoryUnitType;

class AUnitFactory : public Toshi::TObject
{
public:
    /* 0x04 */ Toshi::TNodeList<AUnitFactoryUnitType> m_oUnitList;
    Toshi::TNodeList<AUnitFactoryUnitType>& GetUnitList();
    bool Create(const char* file);

    TOSHI_DECLARE_CLASS(AUnitFactory)

public:
    AUnitFactory();

public:
    __declspec(dllexport) AUnitFactoryUnitType* GetUnitType(const Toshi::TPCString& name)
    {
        AUnitFactoryUnitType* type = FindUnitType(name);
        if (type)
        {
            return type;
        }
        return LoadUnitType(name);
    }
    AUnitFactoryUnitType* FindUnitType(const Toshi::TPCString& name);

private:
    AUnitFactoryUnitType* LoadUnitType(const Toshi::TPCString& name);
};

class AUnitManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitManager)

    friend class AHelipadEntranceComponent;
    friend class AFlock;

private:
    static AUnitManager* ms_pSingleton;

public:
    AProxUnit* VicinityHashCompare(const Toshi::TVector3& position, float radius, unsigned int& index, bool all, unsigned int flags, const bool explicitSearch, bool(__stdcall* filter)(AUnit*));
    void SerialiseUnitProxy(ASaveData& data, Toshi::TManagedPtr<AUnitProxy>& proxy);
    void DeserialiseUnitProxy(ASaveData& data, Toshi::TManagedPtr<AUnitProxy>& proxy);
    void DeserialiseUnitProxyArray(ASaveData& data, Toshi::TManagedPtr<AUnitProxy>* proxies, int count);
    void SerialiseUnitProxyArray(ASaveData& data, Toshi::TManagedPtr<AUnitProxy>* proxies, int count);
    void SerialiseUnitProxyArray(ASaveData& data, Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >& proxies);

public:
    enum UnitSortingListType { };

    class AUnitCreationEvent
    {
    public:
        AUnitCreationEvent(AUnit* unit);
        AUnitCreationEvent& operator=(const AUnitCreationEvent& other);

        AUnit* m_pUnit;
    };

    class AUnitActionEvent
    {
    public:
        AUnitActionEvent(AActionValues::AActionTypes action, const AUnit* unit, const AUnit* target);
        AUnitActionEvent& operator=(const AUnitActionEvent& other);

        AActionValues::AActionTypes m_eAction;
        const AUnit* m_pUnit;
        const AUnit* m_pTarget;
    };

    static AUnitManager* __stdcall GetUnitManager();
    Toshi::TNodeList<AUnit>& GetUnitList();
    AUnitFactory* GetUnitFactory();
    Toshi::TNodeList<AUnitProxyNode>& GetTypeLookupList(UnitSortingListType type);
    Toshi::TNodeList<AUnitProxyNode>& GetFastLookupList(unsigned char type);
    ADiseaseManager* GetDiseaseManager();
    AFlockManager* GetFlockManager();
    AUnitIcons* GetUnitIcons();
    AUnitBehaviourMgr* GetBehaviourManager();
    AUnitNNManager* GetNNetManager();
    AUnit* UnitRetrieveByUID_TempPtr(unsigned int uid);
    const bool UnitExistsByUID(unsigned int uid);
    void UnitRetrieveByUID(unsigned int uid, Toshi::TManagedPtr<AUnitProxy>& proxy);
    void ForceHashUnitRelease(AUnit& unit);
    AProxUnit* UnitHashCompare(AUnit& unit, unsigned int& index, bool all, unsigned int flags, bool(__stdcall* filter)(AUnit*));
    void UnitStoreByUID(AUnit& unit, Toshi::TManagedPtr<AUnitProxy>& proxy);
    unsigned int GetNextFreeUnitUID();
    void PostDeserialiseLinkUnitPtr(AUnit*& unit);
    void DeserialiseUnitPtr(ASaveData& data, AUnit*& unit);
    void SerialiseUnitPtr(ASaveData& data, AUnit* unit);
    void SetFullSimLOD(bool full);
    bool IsFullSimLOD();
    void FastLookupInsert(AUnit& unit, unsigned char type);
    void SetUnitMovementUpdate(bool update);
    void SetUnitAestheticUpdate(bool update);
    void SetUnitControlUpdate(bool update);
    virtual void DeserialiseUID(ASaveData& data);
    virtual void SerialiseUID(ASaveData& data);
private:
    virtual void OnDestroy();
public:

private:
    unsigned int GetUnitUID();
public:
    void DestroyAllUnits();
private:

    static AUnitManager* ms_pUnitManager;

    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ unsigned int m_uiFlags;
    /* 0x28 */ AUnitFactory m_oUnitFactory;
    /* 0x3C */ AUnitHash m_oUnitHash;
    /* 0x40 */ unsigned char m_unk40[0x11004];
    /* 0x11044 */ AUnitNNManager* m_pNNetManager;
    /* 0x11048 */ AUnitBehaviourMgr* m_pBehaviourManager;
    /* 0x1104C */ AFlockManager* m_pFlockManager;
    /* 0x11050 */ ADiseaseManager* m_pDiseaseManager;
    /* 0x11054 */ AUnitIcons* m_pUnitIcons;
    /* 0x11058 */ AUIDMap m_oUIDMap;
    /* 0x19070 */ unsigned int m_uiNextUID;
    /* 0x19074 */ Toshi::TNodeList<AUnit> m_oUnitList;
    /* 0x19084 */ unsigned char m_unk19084[0x1C];
    /* 0x190A0 */ Toshi::TNodeList<AUnitProxyNode> m_aFastLookupLists[26];
    /* 0x19240 */ Toshi::TNodeList<AUnitProxyNode> m_aTypeLookupLists[2];
    /* 0x19260 */ unsigned char m_unk19260[4];
    /* 0x19264 */ bool m_bUnitControlUpdate;
    /* 0x19265 */ bool m_bUnitAestheticUpdate;
    /* 0x19266 */ bool m_bUnitMovementUpdate;

public:
    AUnitFactoryUnitType* GetUnitType(const Toshi::TPCString& name);
    AUnitFactoryUnitType* GetUnitType(const char* name);

public:
    void DestroyUnit(AUnit*);

public:
    class AUnit* CreateUnit(class AUnitFactoryUnitType* type, const Toshi::TVector3& position, const Toshi::TVector3& direction);
    class AUnit* CreateUnit(const Toshi::TPCString& typeName, const Toshi::TVector3& position, const Toshi::TVector3& direction);

public:
    void GetPersistantUnitRef(const AUnit& unit, Toshi::TManagedPtr<AUnitProxy>& proxy);
    void GetPersistantUnitRef(AUnit& unit, Toshi::TManagedPtr<AUnitProxy>& proxy);

public:
    void DestroyStandAloneUnit(AUnit* unit);
};

#endif
