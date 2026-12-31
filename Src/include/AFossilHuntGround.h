// AFossilHuntGround (SimJP.exe): a place where fossils can be dug up.
#ifndef AFOSSILHUNTGROUND_H
#define AFOSSILHUNTGROUND_H
#include "AFossilHuntRegion.h"
#include "TObject.h"
#include "TVector.h"
#include "TNodeList.h"
#include "TLString.h"
#include "TPString.h"
#include "ADinoInfo.h"
#include "TArray.h"

class AFossilHuntManager;

namespace Toshi
{
class TGUITextureSection;
}

using Toshi::TClass;
using Toshi::TObject;

class PProperties;
class AFossilHuntGround : public AFossilHuntRegion
{
    friend class AFossilHuntWorldMap;
    TOSHI_DECLARE_CLASS(AFossilHuntGround)

public:
    AFossilHuntGround();

public:
    ~AFossilHuntGround();
    bool Load(const Toshi::TPCString& name, PProperties* properties, AFossilHuntManager* manager);
    void AssignOptionalDinosaur(int index);
    void AssignDinosaursToDigSites();
    static void StartDeserialisation();
    __declspec(dllexport) bool IsLinkedToGroundSet() const
    {
        return m_bLinkedToGroundSet;
    }
    __declspec(dllexport) int GetUnlockCost() const
    {
        return m_iUnlockCost;
    }
    __declspec(dllexport) bool IsUnlocked() const { return m_bUnlocked; }
    __declspec(dllexport) bool IsEnabled() const { return m_bEnabled; }
    bool OnUpdate(float deltaTime);
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);
    void SetDiggingEnabled(bool enabled);
    __declspec(dllexport) Toshi::TNodeList<AFossilHuntRegion>& GetDigSites()
    {
        return m_oDigSites;
    }
    __declspec(dllexport) Toshi::TArray<int>& GetOptionalDinos()
    {
        return m_aOptionalDinos;
    }
    __declspec(dllexport) Toshi::TArray<int>& GetChosenDinos()
    {
        return m_aChosenDinos;
    }
    __declspec(dllexport) Toshi::TLString GetDescription() const
    {
        return m_oDescription;
    }
    __declspec(dllexport) const Toshi::TVector2& GetPosition() const
    {
        return m_oPosition;
    }
    __declspec(dllexport) ADinoConstants::Location GetLocation() const
    {
        return m_eLocation;
    }
    __declspec(dllexport) ADinoConstants::Period GetPeriod() const
    {
        return m_ePeriod;
    }
    __declspec(dllexport) Toshi::TPCString GetName() const
    {
        return m_oName;
    }
    __declspec(dllexport) Toshi::TGUITextureSection* GetBackground() const
    {
        return m_pBackground;
    }
private:
    void UndoUnlockGround();
public:
    void DisableGround();
    bool CanEnter() const;
    int GetTotalAllocatedTeams() const;
    void UnlockGround();

private:
    bool LoadDinoList(const Toshi::TPCString& name, Toshi::TArray<int>& dinosaurs, PProperties* properties);

    /* 0x20 */ Toshi::TPCString m_oTextureName;  // name: string "TextureName"
    /* 0x24 */ Toshi::TGUITextureSection* m_pBackground;
    /* 0x28 */ ADinoConstants::Period m_ePeriod;
    /* 0x2C */ ADinoConstants::Location m_eLocation;
    /* 0x30 */ Toshi::TLString m_oDescription;
    /* 0x34 */ Toshi::TArray<int> m_aChosenDinos;
    /* 0x44 */ Toshi::TArray<int> m_aOptionalDinos;
    /* 0x54 */ Toshi::TArray<int> m_unk54;
    /* 0x64 */ Toshi::TNodeList<AFossilHuntRegion> m_oDigSites;
    /* 0x74 */ bool m_bEnabled;
    /* 0x75 */ bool m_bUnlocked;
    /* 0x76 */ bool m_bLinkedToGroundSet;
    /* 0x78 */ int m_unk78;
    /* 0x7C */ int m_iUnlockCost;

private:
    /* 0x80 */ int m_iMaterialLibary;            // name: string "MaterialLibary"
    /* 0x84 */ Toshi::TPCString m_unk84;

public:
    bool IsExhausted() const;
};

#endif
