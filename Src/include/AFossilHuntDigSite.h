// AFossilHuntDigSite (SimJP.exe): one dig at a fossil site.
#ifndef AFOSSILHUNTDIGSITE_H
#define AFOSSILHUNTDIGSITE_H
#include "TObject.h"
#include "AFossilHuntRegion.h"
#include "TPString.h"
#include "TVector.h"

class AFossilHuntGround;
class AFossilHuntManager;
class PProperties;
class ASaveData;
namespace Toshi
{
class TGUITextureSection;
}

using Toshi::TClass;
using Toshi::TObject;

class AFossilHuntDigSite : public AFossilHuntRegion
{
    TOSHI_DECLARE_CLASS(AFossilHuntDigSite)

public:
    enum LocationType { };

    AFossilHuntDigSite(AFossilHuntGround* ground);
    virtual ~AFossilHuntDigSite();
    bool Load(const Toshi::TPCString& name, PProperties* properties, AFossilHuntManager* manager);

    static const char* sm_aLocationNames[];
    static const int sm_aLocationStrings[];

    static void StartDeserialisation();
    bool Serialise(ASaveData& data);
    __declspec(dllexport) bool IsDiggingEnabled() const
    {
        return m_bDiggingEnabled;
    }
    __declspec(dllexport) bool HaveDug() const
    {
        return m_bHaveDug;
    }
    __declspec(dllexport) LocationType GetLocationType() const
    {
        return m_eLocationType;
    }
    __declspec(dllexport) float GetCompletionTime() const
    {
        return m_fCompletionTime;
    }
    __declspec(dllexport) int GetAllocatedTeams() const
    {
        return m_iAllocatedTeams;
    }
    __declspec(dllexport) int GetMaxTeams() const
    {
        return m_iMaxTeams;
    }
    __declspec(dllexport) AFossilHuntGround* GetHuntGround() const
    {
        return m_pHuntGround;
    }
    __declspec(dllexport) int* GetContentRatings()
    {
        return m_aiContentRatings;
    }
    float GetQuality() const;
    __declspec(dllexport) Toshi::TGUITextureSection* GetDigTexture() const
    {
        return m_pDigTexture;
    }

public:
    void ResetDig();

private:
    /* 0x20 */ Toshi::TPCString m_oTextureName;
    /* 0x24 */ Toshi::TGUITextureSection* m_pDigTexture;
    /* 0x28 */ AFossilHuntGround* m_pHuntGround;
    /* 0x2C */ int* m_aiContentRatings;
    /* 0x30 */ int m_iNumContents;
    /* 0x34 */ int m_iMaxTeams;
    /* 0x38 */ int m_iAllocatedTeams;
    /* 0x3C */ bool m_bHaveDug;
    /* 0x40 */ float m_fSiteCost;
    /* 0x44 */ float m_fDigStartTime;
    /* 0x48 */ float m_fCompletionTime;
    /* 0x4C */ float m_fDigProgress;
    /* 0x50 */ LocationType m_eLocationType;
    /* 0x54 */ int m_unk54;
    /* 0x58 */ bool m_bDiggingEnabled;

public:
    __declspec(dllexport) Toshi::TPCString GetName() const
    {
        return m_oName;
    }

public:
    void AssignGold(int amount);
    void AssignContent(int content, int amount);

public:
    bool IsExhausted() const;

public:
    void SetDiggingEnabled(bool);

public:
    float GetCurrentProgress() const;
    void SetAllocatedTeams(int);

public:
    void EndAssignContent();

public:
    void StartAssignContent(int);
};

#endif
