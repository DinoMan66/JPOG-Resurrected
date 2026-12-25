// AUnitFactoryUnitType (SimJP.exe): what the unit factory knows about one unit type.
#ifndef AUNITFACTORYUNITTYPE_H
#define AUNITFACTORYUNITTYPE_H
#include "TArray.h"
#include "TObject.h"
#include "TPString.h"
#include "TLString.h"
#include "TVector.h"
#include "TNodeList.h"
#include "TSystem.h"

class AGeomTemplate;
class ASteerTraits;
struct ATerrainFootprintObstructionData;
class AUnitStaticData;
class PProperties;
class PPropertyName;
class PPropertyValue;

class AUnitFactoryUnitType : public Toshi::TNodeList<AUnitFactoryUnitType>::TNode
{
    friend class AUnitComponent;
    friend class ADinoInfo;

public:
    friend class AUnitFactory;
    ~AUnitFactoryUnitType();
    bool HaveCalcTerrainFootprintObstructionData(int index);
    void SetTerrainFootprintObstructionData(int index, ATerrainFootprintObstructionData* data);
    ATerrainFootprintObstructionData* GetTerrainFootprintObstructionData(int index);
    const AGeomTemplate& GetCollisionTemplate() const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const PProperties* GetProperties()
    {
        return m_pProperties;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const ASteerTraits* GetSteerTraits() const
    {
        return m_pSteerTraits;
    }
    int GetNumUnitStaticData() const;
    AUnitStaticData* GetUnitStaticData(int index);
    const AUnitStaticData* GetUnitStaticData(int index) const;
    // Inline in the original: AMission::ClearUnitSelections clears the flag without a call.
    __declspec(dllexport) bool BeenSelected()
    {
        return m_bBeenSelected;
    }
    __declspec(dllexport) void SetSelectedFlag()
    {
        m_bBeenSelected = true;
    }
    __declspec(dllexport) void ClearSelectedFlag()
    {
        m_bBeenSelected = false;
    }
    int GetNumUnitsAllowed() const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void DecrUnitCount()
    {
        m_uiNumUnits--;
    }
    void ReassignUnitCountIdentifiers();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void IncrUnitCount()
    {
        m_uiNumUnits++;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) unsigned int GetNumUnits() const
    {
        return m_uiNumUnits;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const Toshi::TClass* GetTClass() const
    {
        return m_pClass;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const Toshi::TLString& GetScreenName() const
    {
        return m_oScreenName;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const Toshi::TPCString& GetTypeName() const
    {
        return m_oTypeName;
    }
    __declspec(dllexport) const char* GetName() const
    {
        return m_oTypeName.GetCString().GetString(0);
    }

    const PPropertyValue* GetUnitAttribute(const Toshi::TPCString& section, const Toshi::TPCString& key);
    __declspec(dllexport) const PPropertyValue* GetUnitAttribute(const char* section, const char* key)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        return GetUnitAttribute(pool->Get(section), pool->Get(key));
    }
    static const PPropertyValue* __stdcall GetUnitAttribute(const Toshi::TPCString& name, const PProperties* properties);
    __declspec(dllexport) static const PPropertyValue* __stdcall GetUnitAttribute(const char* name, const PProperties* properties)
    {
        return GetUnitAttribute(Toshi::TSystem::GetCStringPool()->Get(name), properties);
    }
    bool GetUnitAttribute(int& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    __declspec(dllexport) bool GetUnitAttribute(int& out, const char* section, const char* key)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
    }
    static bool __stdcall GetUnitAttribute(int& out, const Toshi::TPCString& name, const PProperties* properties);
    __declspec(dllexport) static bool __stdcall GetUnitAttribute(int& out, const char* name, const PProperties* properties)
    {
        return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
    }
    bool GetUnitAttribute(unsigned int& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    __declspec(dllexport) bool GetUnitAttribute(unsigned int& out, const char* section, const char* key)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
    }
    static bool __stdcall GetUnitAttribute(unsigned int& out, const Toshi::TPCString& name, const PProperties* properties);
    __declspec(dllexport) static bool __stdcall GetUnitAttribute(unsigned int& out, const char* name, const PProperties* properties)
    {
        return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
    }
    bool GetUnitAttribute(float& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    __declspec(dllexport) bool GetUnitAttribute(float& out, const char* section, const char* key)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
    }
    static bool __stdcall GetUnitAttribute(float& out, const Toshi::TPCString& name, const PProperties* properties);
    __declspec(dllexport) static bool __stdcall GetUnitAttribute(float& out, const char* name, const PProperties* properties)
    {
        return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
    }
    bool GetUnitAttribute(Toshi::TLString& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    __declspec(dllexport) bool GetUnitAttribute(Toshi::TLString& out, const char* section, const char* key)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
    }
    static bool __stdcall GetUnitAttribute(Toshi::TLString& out, const Toshi::TPCString& name, const PProperties* properties);
    __declspec(dllexport) static bool __stdcall GetUnitAttribute(Toshi::TLString& out, const char* name, const PProperties* properties)
    {
        return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
    }
    bool GetUnitAttribute(Toshi::TPCString& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    __declspec(dllexport) bool GetUnitAttribute(Toshi::TPCString& out, const char* section, const char* key)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
    }
    static bool __stdcall GetUnitAttribute(Toshi::TPCString& out, const Toshi::TPCString& name, const PProperties* properties);
    __declspec(dllexport) static bool __stdcall GetUnitAttribute(Toshi::TPCString& out, const char* name, const PProperties* properties)
    {
        return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
    }
    bool GetUnitAttribute(Toshi::TVector2& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    __declspec(dllexport) bool GetUnitAttribute(Toshi::TVector2& out, const char* section, const char* key)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
    }
    static bool __stdcall GetUnitAttribute(Toshi::TVector2& out, const Toshi::TPCString& name, const PProperties* properties);
    __declspec(dllexport) static bool __stdcall GetUnitAttribute(Toshi::TVector2& out, const char* name, const PProperties* properties)
    {
        return GetUnitAttribute(out, Toshi::TSystem::GetCStringPool()->Get(name), properties);
    }
    bool GetUnitAttribute(Toshi::TVector3& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    __declspec(dllexport) bool GetUnitAttribute(Toshi::TVector3& out, const char* section, const char* key)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        return GetUnitAttribute(out, pool->Get(section), pool->Get(key));
    }
    static bool __stdcall GetUnitAttribute(Toshi::TVector3& out, const Toshi::TPCString& name, const PProperties* properties);
    __declspec(dllexport) static bool __stdcall GetUnitAttribute(Toshi::TVector3& out, const char* name, const PProperties* properties)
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
    /* 0x38 */ unsigned char m_unk38[0x10];
    /* 0x48 */ bool m_bBeenSelected;
    /* 0x4C */ AGeomTemplate* m_pCollisionTemplate;
    /* 0x50 */ unsigned char m_unk50[0x10];
    /* 0x60 */ ATerrainFootprintObstructionData* m_apFootprintData[4];
    /* 0x70 */ bool m_abCalcFootprintData[4];

public:
    int AddUnitStaticData(AUnitStaticData*);
};

#endif
