// AUnitFactoryUnitType (SimJP.exe): what the unit factory knows about one unit type.
#ifndef AUNITFACTORYUNITTYPE_H
#define AUNITFACTORYUNITTYPE_H
#include "TArray.h"
#include "TObject.h"
#include "TCString.h"
#include "TPString.h"
#include "TLString.h"
#include "TVector.h"
#include "TNodeList.h"
#include "TSystem.h"

class AGeomTemplate;
class APrim;
class ASteerTraits;
struct ATerrainFootprintObstructionData;
class AUnitStaticData;
class PProperties;
class PPropertyName;
class PPropertyValue;

// Two strings that belong together, and a named list of them. Nothing but the destructors is known of the two classes.
class AUnitTypeEntry : public Toshi::TNodeList<AUnitTypeEntry>::TNode              // name: guess (destroyed by 0x9c380)
{
public:
    /* 0x0C */ Toshi::TCString m_unk0C;
    /* 0x14 */ Toshi::TCString m_unk14;
};

class AUnitTypeSection : public Toshi::TNodeList<AUnitTypeSection>::TNode          // name: guess (destroyed by 0x9c300)
{
public:
    /* 0x0C */ Toshi::TCString m_unk0C;
    /* 0x14 */ Toshi::TNodeList<AUnitTypeEntry> m_oEntries;
};

class __declspec(dllexport) AUnitFactoryUnitType : public Toshi::TNodeList<AUnitFactoryUnitType>::TNode
{
    friend class AUnitComponent;
    friend class ADinoInfo;

public:
    friend class AUnitFactory;
    AUnitFactoryUnitType();
    ~AUnitFactoryUnitType();
    bool HaveCalcTerrainFootprintObstructionData(int index);
    void SetTerrainFootprintObstructionData(int index, ATerrainFootprintObstructionData* data);
    ATerrainFootprintObstructionData* GetTerrainFootprintObstructionData(int index);
    const AGeomTemplate& GetCollisionTemplate() const;
    // In-class inline: the original never calls it out of line.
    const PProperties* GetProperties()
    {
        return m_pProperties;
    }
    // In-class inline: the original never calls it out of line.
    const ASteerTraits* GetSteerTraits() const
    {
        return m_pSteerTraits;
    }
    int GetNumUnitStaticData() const;
    AUnitStaticData* GetUnitStaticData(int index);
    const AUnitStaticData* GetUnitStaticData(int index) const;
    // Inline in the original: AMission::ClearUnitSelections clears the flag without a call.
    bool BeenSelected()
    {
        return m_bBeenSelected;
    }
    void SetSelectedFlag()
    {
        m_bBeenSelected = true;
    }
    void ClearSelectedFlag()
    {
        m_bBeenSelected = false;
    }
    int GetNumUnitsAllowed() const;
    // In-class inline: the original never calls it out of line.
    void DecrUnitCount()
    {
        m_uiNumUnits--;
    }
    void ReassignUnitCountIdentifiers();
    // In-class inline: the original never calls it out of line.
    void IncrUnitCount()
    {
        m_uiNumUnits++;
    }
    // In-class inline: the original never calls it out of line.
    unsigned int GetNumUnits() const
    {
        return m_uiNumUnits;
    }
    // In-class inline: the original never calls it out of line.
    const Toshi::TClass* GetTClass() const
    {
        return m_pClass;
    }
    // In-class inline: the original never calls it out of line.
    const Toshi::TLString& GetScreenName() const
    {
        return m_oScreenName;
    }
    // In-class inline: the original never calls it out of line.
    const Toshi::TPCString& GetTypeName() const
    {
        return m_oTypeName;
    }
    const char* GetName() const
    {
        return m_oTypeName.GetCString().GetString(0);
    }

    const PPropertyValue* GetUnitAttribute(const Toshi::TPCString& section, const Toshi::TPCString& key);
    const PPropertyValue* GetUnitAttribute(const char* section, const char* key)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        return GetUnitAttribute(pool->Get(section), pool->Get(key));
    }
    static const PPropertyValue* __stdcall GetUnitAttribute(const Toshi::TPCString& name, const PProperties* properties);
    static const PPropertyValue* __stdcall GetUnitAttribute(const char* name, const PProperties* properties)
    {
        return GetUnitAttribute(Toshi::TSystem::GetCStringPool()->Get(name), properties);
    }
    bool GetUnitAttribute(int& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    bool GetUnitAttribute(int& out, const char* section, const char* key)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
    }
    static bool __stdcall GetUnitAttribute(int& out, const Toshi::TPCString& name, const PProperties* properties);
    static bool __stdcall GetUnitAttribute(int& out, const char* name, const PProperties* properties)
    {
        return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
    }
    bool GetUnitAttribute(unsigned int& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    bool GetUnitAttribute(unsigned int& out, const char* section, const char* key)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
    }
    static bool __stdcall GetUnitAttribute(unsigned int& out, const Toshi::TPCString& name, const PProperties* properties);
    static bool __stdcall GetUnitAttribute(unsigned int& out, const char* name, const PProperties* properties)
    {
        return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
    }
    bool GetUnitAttribute(float& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    bool GetUnitAttribute(float& out, const char* section, const char* key)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
    }
    static bool __stdcall GetUnitAttribute(float& out, const Toshi::TPCString& name, const PProperties* properties);
    static bool __stdcall GetUnitAttribute(float& out, const char* name, const PProperties* properties)
    {
        return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
    }
    bool GetUnitAttribute(Toshi::TLString& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    bool GetUnitAttribute(Toshi::TLString& out, const char* section, const char* key)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
    }
    static bool __stdcall GetUnitAttribute(Toshi::TLString& out, const Toshi::TPCString& name, const PProperties* properties);
    static bool __stdcall GetUnitAttribute(Toshi::TLString& out, const char* name, const PProperties* properties)
    {
        return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
    }
    bool GetUnitAttribute(Toshi::TPCString& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    bool GetUnitAttribute(Toshi::TPCString& out, const char* section, const char* key)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
    }
    static bool __stdcall GetUnitAttribute(Toshi::TPCString& out, const Toshi::TPCString& name, const PProperties* properties);
    static bool __stdcall GetUnitAttribute(Toshi::TPCString& out, const char* name, const PProperties* properties)
    {
        return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
    }
    bool GetUnitAttribute(Toshi::TVector2& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    bool GetUnitAttribute(Toshi::TVector2& out, const char* section, const char* key)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
    }
    static bool __stdcall GetUnitAttribute(Toshi::TVector2& out, const Toshi::TPCString& name, const PProperties* properties);
    static bool __stdcall GetUnitAttribute(Toshi::TVector2& out, const char* name, const PProperties* properties)
    {
        return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
    }
    bool GetUnitAttribute(Toshi::TVector3& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    bool GetUnitAttribute(Toshi::TVector3& out, const char* section, const char* key)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
    }
    static bool __stdcall GetUnitAttribute(Toshi::TVector3& out, const Toshi::TPCString& name, const PProperties* properties);
    static bool __stdcall GetUnitAttribute(Toshi::TVector3& out, const char* name, const PProperties* properties)
    {
        return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
    }
    const PProperties* GetSubSection(const char* name);
    const PProperties* GetSubSection(const char* name, int index);
    const PProperties* GetSubSection(const PPropertyName& name);
    static const PProperties* __stdcall GetSubSection(const char* name, const PProperties* properties);
    static const PProperties* __stdcall GetSubSection(const char* name, int index, const PProperties* properties);
    static const PProperties* __stdcall GetSubSection(const PPropertyName& name, const PProperties* properties);
    int FindUnitStaticDataIndex(const Toshi::TClass* staticDataClass);

    // 0x00: the node in AUnitFactory's list of unit types
    /* 0x0C */ Toshi::TPCString m_oTypeName;
    /* 0x10 */ Toshi::TLString m_oScreenName;
    /* 0x14 */ PProperties* m_pProperties;
    /* 0x18 */ Toshi::TClass* m_pClass;
    /* 0x1C */ unsigned int m_uiNumUnits;
    /* 0x20 */ Toshi::TArray<AUnitStaticData*> m_aUnitStaticData;
    /* 0x30 */ ASteerTraits* m_pSteerTraits;
    /* 0x34 */ int m_iNumUnitsAllowed;
    /* 0x38 */ Toshi::TNodeList<AUnitTypeSection> m_oSections;               // name: guess
    /* 0x48 */ bool m_bBeenSelected;
    /* 0x4C */ AGeomTemplate* m_pCollisionTemplate;
    /* 0x50 */ Toshi::TArray<APrim*> m_aoPrims;                          // the shapes of the collision geometry; name: caller (LoadCollisionGeom)
    /* 0x60 */ ATerrainFootprintObstructionData* m_apFootprintData[4];
    /* 0x70 */ bool m_abCalcFootprintData[4];

public:
    int AddUnitStaticData(AUnitStaticData*);

private:
    AUnitFactoryUnitType(const AUnitFactoryUnitType&);                  // not exported
    AUnitFactoryUnitType& operator=(const AUnitFactoryUnitType&);
};

#endif
