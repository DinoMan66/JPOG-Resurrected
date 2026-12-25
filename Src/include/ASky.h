// ASky (SimJP.exe): the sky dome and its clouds.
#ifndef ASKY_H
#define ASKY_H
#include "TObject.h"
#include "TVector.h"

class ACloudParticles;

using Toshi::TClass;
using Toshi::TObject;

namespace Toshi { class TMesh; }

class ASky : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASky)

public:
    ASky();

public:
    void ReadValsFromFile();
    float GetSkyRadius() const;
    ACloudParticles* GetClouds();
    const Toshi::TVector3& GetBackTopColour();
    const Toshi::TVector3& GetBackBotColour();
    const Toshi::TVector3& GetFrontTopColour();

private:
    /* 0x04 */ unsigned int m_uiNumMeshes;
    /* 0x08 */ unsigned char m_unk08[0x10];
    /* 0x18 */ float m_fSkyRadius;
    /* 0x1C */ unsigned char m_unk1C[0x8];
    /* 0x24 */ Toshi::TVector3 m_oFrontBotColour;
    /* 0x30 */ Toshi::TVector3 m_oFrontTopColour;
    /* 0x3C */ Toshi::TVector3 m_oBackBotColour;
    /* 0x48 */ Toshi::TVector3 m_oBackTopColour;
    /* 0x54 */ unsigned char m_unk54[0x30];
    /* 0x84 */ Toshi::TMesh** m_ppMeshes;       // name: function DestroyAllMeshes
    /* 0x88 */ unsigned char m_unk88[0x50];
    /* 0xD8 */ ACloudParticles* m_pClouds;

public:
    const Toshi::TVector3& GetFrontBotColour();

private:
    /* 0xDC */ unsigned char m_unkDC[0x4]; // not recovered yet

public:
    void Render();

public:
    void Destroy();

private:
    void DestroyAllMeshes();

private:
    void CreateStreamingMeshes();

private:
    void RenderStreamingMeshes(const Toshi::TVector3&, const Toshi::TVector3&, const Toshi::TVector3&, const Toshi::TVector3&, int, float);
};

#endif
