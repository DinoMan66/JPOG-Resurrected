// ASky (SimJP.exe): the sky dome and its clouds.
#ifndef ASKY_H
#define ASKY_H
#include "TObject.h"
#include "TVector.h"

class ACloudParticles;

using Toshi::TClass;
using Toshi::TObject;

class ASky : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASky)

public:
    void ReadValsFromFile();
    float GetSkyRadius() const;
    ACloudParticles* GetClouds();
    const Toshi::TVector3& GetBackTopColour();
    const Toshi::TVector3& GetBackBotColour();
    const Toshi::TVector3& GetFrontTopColour();

private:
    /* 0x04 */ unsigned char m_unk04[0x14];
    /* 0x18 */ float m_fSkyRadius;
    /* 0x1C */ unsigned char m_unk1C[0x8];
    /* 0x24 */ Toshi::TVector3 m_oFrontBotColour;
    /* 0x30 */ Toshi::TVector3 m_oFrontTopColour;
    /* 0x3C */ Toshi::TVector3 m_oBackBotColour;
    /* 0x48 */ Toshi::TVector3 m_oBackTopColour;
    /* 0x54 */ unsigned char m_unk54[0x84];
    /* 0xD8 */ ACloudParticles* m_pClouds;

public:
    const Toshi::TVector3& GetFrontBotColour();
};

#endif
