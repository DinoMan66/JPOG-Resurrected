// AUnitManager (SimJP.exe): owns every unit of the park.
#ifndef AUNITMANAGER_H
#define AUNITMANAGER_H
#define TNODELIST_NO_DTOR
#include "TManagedPtr.h"
#include "TArray.h"
#include "AUnitHash.h"
#include "TObject.h"
#include "TSystem.h"
#include "TTask.h"
#include "AUnit.h"
#include "TNodeList.h"
#include "TNodeWrapper.h"
#include "AActionValues.h"
#include "THashMap.h"

class AUnitProxy;

class AUnit;

class ADiseaseManager;
class AFlockManager;
class AUnitBehaviourMgr;
class AUnitIcons;
class AUnitNNManager;
class ASaveData;

#include "ASaveData.h"

using Toshi::TClass;
using Toshi::TObject;

// One entry of the unit manager's lookup lists: a counted reference to a unit.
class ARoadSegment;
class ATerritoryDecalUpdate;
class AUnitTerritory;

class AUnitProxyNode : public Toshi::TNodeList<AUnitProxyNode>::TNode
{
public:
    AUnitProxyNode() {}
    AUnitProxyNode(const Toshi::TManagedPtr<AUnitProxy>& proxy) : m_oProxy(proxy) {}
    AUnitProxy* GetProxy()                                      // name: guess
    {
        return m_oProxy.Get() == 0 ? 0 : m_oProxy.Get();
    }
    AUnit* GetUnit()                                            // name: guess
    {
        return AUnit::GetUnitFromProxy(m_oProxy);
    }

    /* 0x0C */ Toshi::TManagedPtr<AUnitProxy> m_oProxy;         // name: guess
};

class AUIDMap : public Toshi::TObject
{
    friend class AUnitProxy;
public:
    void Retrieve(unsigned int uid, Toshi::TManagedPtr<AUnitProxy>& proxy);
    AUnit* RetrieveTempPtr(unsigned int uid);
    const bool Exists(unsigned int uid);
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

    virtual ~AUIDMap();

private:
    enum { NUM_BUCKETS = 0x800 };

    AUnitProxy* NewProxy(Toshi::TNodeList<AUnitProxy>& list);

    /* 0x08 */ Toshi::TNodeList<AUnitProxy> m_aBuckets[NUM_BUCKETS];
    /* 0x8008 */ Toshi::TNodeList<AUnitProxy> m_oFreeProxies;       // name: caller (DeleteProxy keeps the proxies here)

private:
    void DeleteProxy(AUnitProxy&);
};

class AUnitFactoryUnitType;

class AUnitFactory : public Toshi::TObject
{
public:
    /* 0x04 */ Toshi::TNodeList<AUnitFactoryUnitType> m_oUnitList;
    __declspec(dllexport) Toshi::TNodeList<AUnitFactoryUnitType>& GetUnitList()
    {
        return m_oUnitList;
    }
    bool Create(const char* file);

    TOSHI_DECLARE_CLASS(AUnitFactory)

public:
    virtual ~AUnitFactory();

public:
    AUnitFactory();

public:
    __declspec(dllexport) AUnitFactoryUnitType* GetUnitType(const Toshi::TPCString& name)
    {
        AUnitFactoryUnitType* type = FindUnitType(name);
        if (!type)
        {
            type = LoadUnitType(name);
        }
        return type;
    }

private:
    AUnitFactoryUnitType* LoadUnitType(const Toshi::TPCString& name);
    void LoadUnitSteerTraits(AUnitFactoryUnitType& type);
    void LoadCollisionGeom(AUnitFactoryUnitType& type);

private:
    AUnitFactoryUnitType* FindUnitType(const Toshi::TPCString& name);

public:
    __declspec(dllexport) AUnit* CreateUnit(const Toshi::TPCString& name)
    {
        AUnitFactoryUnitType* type = GetUnitType(name);
        return type == 0 ? 0 : CreateUnit(*type);
    }
    AUnit * CreateUnit(AUnitFactoryUnitType &);
    void DestroyUnit(AUnit *);

public:
    void ReloadIniFiles();
};

class AUnitManager : public Toshi::TTask
{
    friend class AUnitVaccinationOrderPopup;
    TOSHI_DECLARE_CLASS(AUnitManager)

public:
    AUnitManager();
    virtual ~AUnitManager();

    friend class AHelipadEntranceComponent;
    friend class AResearchManager;
    friend class AFlock;
    friend class AResearchDiseaseFoundRequirement;
    friend class ABuildingSteer;
    friend class AUnitBuilding;

private:
    static AUnitManager* ms_pSingleton;

public:
    AProxUnit* VicinityHashCompare(const Toshi::TVector3& position, float radius, unsigned int& index, bool all, unsigned int flags, const bool explicitSearch, bool(__stdcall* filter)(AUnit*));
    AUnit* FindClosestUnitOfType(const AUnitFactoryUnitType* type, const Toshi::TVector3& position) const;
    void SerialiseUnitProxy(ASaveData& data, Toshi::TManagedPtr<AUnitProxy>& proxy);
    void DeserialiseUnitProxy(ASaveData& data, Toshi::TManagedPtr<AUnitProxy>& proxy);
    void DeserialiseUnitProxyArray(ASaveData& data, Toshi::TManagedPtr<AUnitProxy>* proxies, int count);
    void SerialiseUnitProxyArray(ASaveData& data, Toshi::TManagedPtr<AUnitProxy>* proxies, int count);
    void SerialiseUnitProxyArray(ASaveData& data, Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >& proxies);

public:
    enum UnitSortingListType
    {
        UNITLIST_DINOSAURS = 0,     // names: guess, from the classes of the units found in each list
        UNITLIST_VISITORS = 1
    };

    class AUnitCreationEvent
    {
    public:
        __declspec(dllexport) AUnitCreationEvent(AUnit* unit)
        {
            m_pUnit = unit;
        }
        // In-class inline: the original never calls it out of line.
        __declspec(dllexport) AUnitCreationEvent(const AUnitCreationEvent& other) : m_pUnit(other.m_pUnit)
        {
        }
        AUnitCreationEvent& operator=(const AUnitCreationEvent& other);

        AUnit* m_pUnit;
    };

    class AUnitActionEvent
    {
    public:
        // In-class inline: the original never calls it out of line.
        __declspec(dllexport) AUnitActionEvent(AActionValues::AActionTypes action, const AUnit* unit, const AUnit* target)
        {
            m_eAction = action;
            m_pUnit = unit;
            m_pTarget = target;
        }
        AUnitActionEvent& operator=(const AUnitActionEvent& other);

        AActionValues::AActionTypes m_eAction;
        const AUnit* m_pUnit;
        const AUnit* m_pTarget;
    };

    // inline export: AUnit::UnitExitPark reads the singleton directly
    __declspec(dllexport) static AUnitManager* __stdcall GetUnitManager()
    {
        return ms_pSingleton;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) Toshi::TNodeList<AUnit>& GetUnitList()
    {
        return m_oUnitList;
    }
    __declspec(dllexport) AUnitFactory* GetUnitFactory()
    {
        return &m_oUnitFactory;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) Toshi::TNodeList<AUnitProxyNode>& GetTypeLookupList(UnitSortingListType type)
    {
        return m_aTypeLookupLists[type];
    }
    Toshi::TNodeList<AUnitProxyNode>& GetFastLookupList(unsigned char type);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) ADiseaseManager* GetDiseaseManager()
    {
        return m_pDiseaseManager;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AFlockManager* GetFlockManager()
    {
        return m_pFlockManager;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AUnitIcons* GetUnitIcons()
    {
        return m_pUnitIcons;
    }
    // Inline in the original: AUnitBehaviour::SetLookFSM reads the pointer without a call.
    __declspec(dllexport) AUnitBehaviourMgr* GetBehaviourManager()
    {
        return m_pBehaviourManager;
    }
    __declspec(dllexport) AUnitNNManager* GetNNetManager()
    {
        return m_pNNetManager;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AUnit* UnitRetrieveByUID_TempPtr(unsigned int uid)
    {
        return m_oUIDMap.RetrieveTempPtr(uid);
    }
    const bool UnitExistsByUID(unsigned int uid);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void UnitRetrieveByUID(unsigned int uid, Toshi::TManagedPtr<AUnitProxy>& proxy)
    {
        m_oUIDMap.Retrieve(uid, proxy);
    }
    void ForceHashUnitRelease(AUnit& unit);
    void ForceHashUnit(AUnit& unit);
    bool BeenCreated(const Toshi::TPCString& typeName) const;
    void SerialiseTest();
    void UpdateTerritoryDecals(float deltaTime);
    void DeserialiseUnitProxyArray(ASaveData& data, Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >& proxies);
    AProxUnit* UnitHashCompare(AUnit& unit, unsigned int& index, bool all, unsigned int flags, bool(__stdcall* filter)(AUnit*));
    void UnitStoreByUID(AUnit& unit, Toshi::TManagedPtr<AUnitProxy>& proxy);
    unsigned int GetNextFreeUnitUID();
    void PostDeserialiseLinkUnitPtr(AUnit*& unit);
    // The same for a pointer to a class derived from AUnit. Inline helper: in ABuildingSteer::PostDeserialiseLink the
    // pointer is stored in both branches and read again afterwards. name: guess
    template <class T>
    void PostDeserialiseLinkUnitPtr(T*& derivedUnit)
    {
        AUnit* unit = derivedUnit;
        PostDeserialiseLinkUnitPtr(unit);
        if (unit)
        {
            derivedUnit = static_cast<T*>(unit);
        }
        else
        {
            derivedUnit = 0;
        }
    }
    void DeserialiseUnitPtr(ASaveData& data, AUnit*& unit);
    void SerialiseUnitPtr(ASaveData& data, AUnit* unit);
    void SetFullSimLOD(bool full);
    bool IsFullSimLOD();
    void FastLookupInsert(AUnit& unit, unsigned char type);
    void SetUnitMovementUpdate(bool update);
    void SetUnitAestheticUpdate(bool update);
    void SetUnitControlUpdate(bool update);
    // TTask's virtual functions
    virtual bool OnCreate();
    virtual void OnActivate();
    virtual void OnDeactivate();
    // its own virtual functions, slots 13 to 16 in the original order
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    virtual void SerialiseUID(ASaveData& data);
    virtual void DeserialiseUID(ASaveData& data);
protected:
    virtual bool OnUpdate(float deltaTime);
private:
    virtual void OnDestroy();
public:

private:
    unsigned int GetUnitUID();
    void PreloadUnit(const char* name);
    void PreloadUnits();
public:
    void DestroyAllUnits();
private:


    /* 0x24 */ unsigned int m_uiFlags;
    /* 0x28 */ AUnitFactory m_oUnitFactory;
    /* 0x3C */ AUnitHash m_oUnitHash;
    /* 0x11044 */ AUnitNNManager* m_pNNetManager;
    /* 0x11048 */ AUnitBehaviourMgr* m_pBehaviourManager;
    /* 0x1104C */ AFlockManager* m_pFlockManager;
    /* 0x11050 */ ADiseaseManager* m_pDiseaseManager;
    /* 0x11054 */ AUnitIcons* m_pUnitIcons;
    /* 0x11058 */ AUIDMap m_oUIDMap;
    /* 0x19070 */ unsigned int m_uiNextUID;
    /* 0x19074 */ Toshi::TNodeList<AUnit> m_oUnitList;
    /* 0x19084 */ Toshi::TNodeList<ATerritoryDecalUpdate> m_oTerritoryDecalUpdates;
    /* 0x19094 */ THashMap<bool> m_oBeenCreated;            // name: caller (BeenCreated)
    /* 0x190A0 */ Toshi::TNodeList<AUnitProxyNode> m_aFastLookupLists[26];
    /* 0x19240 */ Toshi::TNodeList<AUnitProxyNode> m_aTypeLookupLists[2];
    /* 0x19260 */ Toshi::TManagedPtr<AUnitProxy> m_unk19260;
    /* 0x19264 */ bool m_bUnitControlUpdate;
    /* 0x19265 */ bool m_bUnitAestheticUpdate;
    /* 0x19266 */ bool m_bUnitMovementUpdate;

public:
    // In-class inline: the original never calls them out of line.
    __declspec(dllexport) AUnitFactoryUnitType* GetUnitType(const Toshi::TPCString& name)
    {
        return m_oUnitFactory.GetUnitType(name);
    }
    __declspec(dllexport) AUnitFactoryUnitType* GetUnitType(const char* name)
    {
        return m_oUnitFactory.GetUnitType(Toshi::TSystem::GetCStringPool()->Get(name));
    }

public:
    void DestroyUnit(AUnit*);

public:
    class AUnit* CreateUnit(class AUnitFactoryUnitType* type, const Toshi::TVector3& position, const Toshi::TVector3& direction);
    class AUnit* CreateUnit(const char* typeName, const Toshi::TVector3& position, const Toshi::TVector3& direction);
    class AUnit* CreateUnit(const Toshi::TPCString& typeName, const Toshi::TVector3& position, const Toshi::TVector3& direction);

public:
    void GetPersistantUnitRef(const AUnit& unit, Toshi::TManagedPtr<AUnitProxy>& proxy);
    void GetPersistantUnitRef(AUnit& unit, Toshi::TManagedPtr<AUnitProxy>& proxy);

public:
    void DestroyStandAloneUnit(AUnit* unit);

    // name: guess (AEnclosureAnalyser's constructor connects its listener to it)
    Toshi::TEmitter<AUnitManager, AUnitActionEvent>& GetUnitActionEmitter()
    {
        return m_oUnitActionEmitter;
    }

private:
    /* 0x19267 */ unsigned char m_unk19267;
    /* 0x19268 */ Toshi::TEmitter<AUnitManager, AUnitActionEvent> m_oUnitActionEmitter;     // name: guess
    /* 0x19274 */ Toshi::TEmitter<AUnitManager, AUnitCreationEvent> m_oUnitCreationEmitter;     // name: guess

public:
    void FastLookupRemove(AUnit& unit, unsigned char type);
    void ThrowActionEvent(AActionValues::AActionTypes action, const AUnit* unit, const AUnit* target);

private:
    void AttemptFastLookupRemove(AUnit &);
    void RemoveTypeLookup(AUnit &);

public:
    void SetAllUnitTimeStamps(unsigned int);
    AUnit * CreateStandAloneUnit(char const *);
    void RemoveTerritoryDecalUpdate(AUnitTerritory &);
    void SetTerritoryDecalUpdate(AUnitTerritory &, float);
    unsigned int GetNumUnits(char const *);
    void SetAllUnitLOD(AUnit::AUnitLOD);
    void FindUnitsInBuilding(AUnit const &, Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> > &);
    void FindUnitsOnRoadSegment(ARoadSegment const &, Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> > &);
    AUnit * FindUnitOfType(AUnitFactoryUnitType const *, Toshi::TNodeList<AUnit>::Iterator &);
    void ForceRemoveDyingUnits();
    void SerialiseUnitProxyList(ASaveData &, Toshi::TNodeList<AUnitProxyNode> &);
    void DeserialiseUnitProxyList(ASaveData &, Toshi::TNodeList<AUnitProxyNode> &);

private:
    void AttemptFastLookupInsert(AUnit &);
    AUnit* CreateNonInitUnit(const Toshi::TPCString& typeName);
    void InsertTypeLookup(AUnit &);
};

#endif
