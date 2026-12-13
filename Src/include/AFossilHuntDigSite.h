// AFossilHuntDigSite (SimJP.exe): one dig at a fossil site.
#ifndef AFOSSILHUNTDIGSITE_H
#define AFOSSILHUNTDIGSITE_H
#include "TObject.h"
#include "TPString.h"
#include "TVector.h"

class AFossilHuntGround;
class ASaveData;
namespace Toshi
{
class TGUITextureSection;
}

using Toshi::TClass;
using Toshi::TObject;

class AFossilHuntDigSite : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFossilHuntDigSite)

public:
    enum LocationType { };

    static void StartDeserialisation();
    bool Serialise(ASaveData& data);
    bool IsDiggingEnabled() const;
    bool HaveDug() const;
    LocationType GetLocationType() const;
    float GetCompletionTime() const;
    int GetAllocatedTeams() const;
    int GetMaxTeams() const;
    AFossilHuntGround* GetHuntGround() const;
    int* GetContentRatings();
    Toshi::TGUITextureSection* GetDigTexture() const;

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ Toshi::TPCString m_oName;
    /* 0x14 */ unsigned char m_unk14[4];
    /* 0x18 */ Toshi::TVector2 m_oPosition;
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
    /* 0x54 */ unsigned char m_unk54[4];
    /* 0x58 */ bool m_bDiggingEnabled;

public:
    Toshi::TPCString GetName() const;

public:
    void AssignGold(int amount);
    void AssignContent(int content, int amount);

public:
    bool IsExhausted() const;
};

#endif
