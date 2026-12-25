// AAnimParticleLibrary (SimJP.exe): the particle effects that belong to animations, read from an .ini file.
#ifndef AANIMPARTICLELIBRARY_H
#define AANIMPARTICLELIBRARY_H
#include "TCString.h"
#include "TNodeList.h"

class ASplashParticles;

class __declspec(dllexport) AAnimParticleLibrary
{
public:
    // One section of DinoPar.ini: how a kind of particle looks and moves. The members start at 0x18 (the
    // class is aligned to 8 bytes: 0x18 is a 64 bit value).
    class AAnimParticleSetting : public Toshi::TNodeList<AAnimParticleSetting>::TNode
    {
    public:
        AAnimParticleSetting();
        virtual ~AAnimParticleSetting();
        virtual void vf1(ASplashParticles* particles);        // passes the values on to the particles

        /* 0x18 */ __int64 m_unk18;
        /* 0x20 */ Toshi::TCString m_oName;  // names: string (Create reads them from DinoPar.ini)
        /* 0x28 */ int m_iNumParticles;
        /* 0x2C */ int m_unk2C;
        /* 0x30 */ int m_unk30;
        /* 0x34 */ float m_unk34;
        /* 0x38 */ float m_unk38;
        /* 0x3C */ float m_unk3C;
        /* 0x40 */ float m_unk40;
        /* 0x44 */ float m_unk44;
        /* 0x48 */ float m_unk48;
        /* 0x4C */ float m_afStartColour[4];
        /* 0x5C */ float m_afEndColour[4];
        /* 0x6C */ float m_unk6C;
        /* 0x70 */ float m_unk70;
        /* 0x74 */ float m_unk74;
        /* 0x78 */ float m_unk78;
        /* 0x7C */ float m_unk7C;
        /* 0x80 */ float m_unk80;
        /* 0x84 */ float m_unk84;
        /* 0x88 */ bool m_unk88;
        /* 0x89 */ bool m_unk89;
        /* 0x8C */ float m_unk8C;
        /* 0x90 */ float m_unk90;
        /* 0x94 */ float m_unk94;
        /* 0x98 */ unsigned char m_unk98[0x18];
        /* 0xB0 */ int m_unkB0;
        /* 0xB4 */ int m_unkB4;
    };

    AAnimParticleLibrary();
    ~AAnimParticleLibrary();

    bool Create(const Toshi::TCString& fileName);
    AAnimParticleSetting* GetSetting(const Toshi::TCString& name);

private:
    /* 0x00 */ Toshi::TNodeList<AAnimParticleSetting> m_oSettings;
};

#endif
