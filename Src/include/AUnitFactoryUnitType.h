// AUnitFactoryUnitType (SimJP.exe): what the unit factory knows about one unit type.
#ifndef AUNITFACTORYUNITTYPE_H
#define AUNITFACTORYUNITTYPE_H
#include "TObject.h"
#include "TPString.h"
#include "TLString.h"
#include "TVector.h"

class AGeomTemplate;
class ASteerTraits;
struct ATerrainFootprintObstructionData;
class AUnitStaticData;
class PProperties;
class PPropertyName;
class PPropertyValue;

class AUnitFactoryUnitType
{
    friend class AUnitComponent;
    friend class ADinoInfo;

public:
    bool HaveCalcTerrainFootprintObstructionData(int index);
    void SetTerrainFootprintObstructionData(int index, ATerrainFootprintObstructionData* data);
    ATerrainFootprintObstructionData* GetTerrainFootprintObstructionData(int index);
    const AGeomTemplate& GetCollisionTemplate() const;
    const PProperties* GetProperties();
    const ASteerTraits* GetSteerTraits() const;
    int GetNumUnitStaticData() const;
    AUnitStaticData* GetUnitStaticData(int index);
    const AUnitStaticData* GetUnitStaticData(int index) const;
    bool BeenSelected();
    void SetSelectedFlag();
    void ClearSelectedFlag();
    int GetNumUnitsAllowed() const;
    void DecrUnitCount();
    void IncrUnitCount();
    unsigned int GetNumUnits() const;
    const Toshi::TClass* GetTClass() const;
    const Toshi::TLString& GetScreenName() const;
    const Toshi::TPCString& GetTypeName() const;
    const char* GetName() const;

    const PPropertyValue* GetUnitAttribute(const Toshi::TPCString& section, const Toshi::TPCString& key);
    const PPropertyValue* GetUnitAttribute(const char* section, const char* key);
    static const PPropertyValue* __stdcall GetUnitAttribute(const Toshi::TPCString& name, const PProperties* properties);
    static const PPropertyValue* __stdcall GetUnitAttribute(const char* name, const PProperties* properties);
    bool GetUnitAttribute(int& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    bool GetUnitAttribute(int& out, const char* section, const char* key);
    static bool __stdcall GetUnitAttribute(int& out, const Toshi::TPCString& name, const PProperties* properties);
    static bool __stdcall GetUnitAttribute(int& out, const char* name, const PProperties* properties);
    bool GetUnitAttribute(unsigned int& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    bool GetUnitAttribute(unsigned int& out, const char* section, const char* key);
    static bool __stdcall GetUnitAttribute(unsigned int& out, const Toshi::TPCString& name, const PProperties* properties);
    static bool __stdcall GetUnitAttribute(unsigned int& out, const char* name, const PProperties* properties);
    bool GetUnitAttribute(float& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    bool GetUnitAttribute(float& out, const char* section, const char* key);
    static bool __stdcall GetUnitAttribute(float& out, const Toshi::TPCString& name, const PProperties* properties);
    static bool __stdcall GetUnitAttribute(float& out, const char* name, const PProperties* properties);
    bool GetUnitAttribute(Toshi::TLString& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    bool GetUnitAttribute(Toshi::TLString& out, const char* section, const char* key);
    static bool __stdcall GetUnitAttribute(Toshi::TLString& out, const Toshi::TPCString& name, const PProperties* properties);
    static bool __stdcall GetUnitAttribute(Toshi::TLString& out, const char* name, const PProperties* properties);
    bool GetUnitAttribute(Toshi::TPCString& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    bool GetUnitAttribute(Toshi::TPCString& out, const char* section, const char* key);
    static bool __stdcall GetUnitAttribute(Toshi::TPCString& out, const Toshi::TPCString& name, const PProperties* properties);
    static bool __stdcall GetUnitAttribute(Toshi::TPCString& out, const char* name, const PProperties* properties);
    bool GetUnitAttribute(Toshi::TVector2& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    bool GetUnitAttribute(Toshi::TVector2& out, const char* section, const char* key);
    static bool __stdcall GetUnitAttribute(Toshi::TVector2& out, const Toshi::TPCString& name, const PProperties* properties);
    static bool __stdcall GetUnitAttribute(Toshi::TVector2& out, const char* name, const PProperties* properties);
    bool GetUnitAttribute(Toshi::TVector3& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    bool GetUnitAttribute(Toshi::TVector3& out, const char* section, const char* key);
    static bool __stdcall GetUnitAttribute(Toshi::TVector3& out, const Toshi::TPCString& name, const PProperties* properties);
    static bool __stdcall GetUnitAttribute(Toshi::TVector3& out, const char* name, const PProperties* properties);
    const PProperties* GetSubSection(const char* name);
    const PProperties* GetSubSection(const char* name, int index);
    const PProperties* GetSubSection(const PPropertyName& name);
    static const PProperties* __stdcall GetSubSection(const char* name, const PProperties* properties);
    static const PProperties* __stdcall GetSubSection(const char* name, int index, const PProperties* properties);
    static const PProperties* __stdcall GetSubSection(const PPropertyName& name, const PProperties* properties);
    int FindUnitStaticDataIndex(const Toshi::TClass* staticDataClass);

    /* 0x00 */ unsigned char m_unk00[0xC];
    /* 0x0C */ Toshi::TPCString m_oTypeName;
    /* 0x10 */ Toshi::TLString m_oScreenName;
    /* 0x14 */ PProperties* m_pProperties;
    /* 0x18 */ Toshi::TClass* m_pClass;
    /* 0x1C */ unsigned int m_uiNumUnits;
    /* 0x20 */ unsigned char m_unk20[4];
    /* 0x24 */ int m_iNumUnitStaticData;
    /* 0x28 */ unsigned char m_unk28[4];
    /* 0x2C */ AUnitStaticData** m_apUnitStaticData;
    /* 0x30 */ ASteerTraits* m_pSteerTraits;
    /* 0x34 */ int m_iNumUnitsAllowed;
    /* 0x38 */ unsigned char m_unk38[0x10];
    /* 0x48 */ bool m_bBeenSelected;
    /* 0x4C */ AGeomTemplate* m_pCollisionTemplate;
    /* 0x50 */ unsigned char m_unk50[0x10];
    /* 0x60 */ ATerrainFootprintObstructionData* m_apFootprintData[4];
    /* 0x70 */ bool m_abCalcFootprintData[4];
};

#endif
