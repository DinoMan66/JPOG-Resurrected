// ASky (SimJP.exe): the sky dome and its clouds.
#ifndef ASKY_H
#define ASKY_H
#include "TObject.h"
#include "AWeatherManager.h"
#include "TCString.h"
#include "TVector.h"

class ACloudParticles;
class AParticles;
struct IDirect3DTexture8;

using Toshi::TClass;
using Toshi::TObject;

namespace Toshi { class TMesh; }

class ASky : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASky)

public:
    ASky();
    virtual ~ASky();

public:
    void ReadValsFromFile();
    float GetSkyRadius() const;
    __declspec(dllexport) ACloudParticles* GetClouds() { return m_pClouds; }
    const Toshi::TVector3& GetBackTopColour();
    const Toshi::TVector3& GetBackBotColour();
    const Toshi::TVector3& GetFrontTopColour();

private:
    /* 0x04 */ unsigned int m_uiNumMeshes;
    /* 0x08 */ int m_unk08;
    /* 0x0C */ int m_unk0C;
    /* 0x10 */ int m_unk10;
    /* 0x14 */ float m_unk14;
    /* 0x18 */ float m_fSkyRadius;
    /* 0x1C */ int m_unk1C;
    /* 0x20 */ int m_unk20;
    /* 0x24 */ Toshi::TVector3 m_oFrontBotColour;
    /* 0x30 */ Toshi::TVector3 m_oFrontTopColour;
    /* 0x3C */ Toshi::TVector3 m_oBackBotColour;
    /* 0x48 */ Toshi::TVector3 m_oBackTopColour;
    /* 0x54 */ unsigned char m_unk54[0x30];
    /* 0x84 */ Toshi::TMesh** m_ppMeshes;       // name: function DestroyAllMeshes
    /* 0x88 */ IDirect3DTexture8* m_apTextures[5];       // names: function (LoadTextures)
    /* 0x9C */ int m_unk9C;
    /* 0xA0 */ Toshi::TCString m_asTextureNames[5];        // the sky of every weather
    /* 0xC8 */ void* m_pUnkC8;
    /* 0xCC */ unsigned char m_unkCC[8];
    /* 0xD4 */ AParticles* m_pUnkD4;
    /* 0xD8 */ ACloudParticles* m_pClouds;

public:
    const Toshi::TVector3& GetFrontBotColour();

private:
    /* 0xDC */ bool m_unkDC;
    /* 0xDD */ unsigned char m_unkDD[0x3];

public:
    void Render();

public:
    void Destroy();

private:
    void LoadTextures(AWeatherManager::WEATHERTYPE current, AWeatherManager::WEATHERTYPE next);
    void DestroyAllMeshes();

private:
    void CreateStreamingMeshes();

private:
    void CreateStaticMeshes(int count);
    void RenderStreamingMeshes(const Toshi::TVector3&, const Toshi::TVector3&, const Toshi::TVector3&, const Toshi::TVector3&, int, float);
};

#endif
