// ARopeParticles (SimJP.exe): the particles that draw a rope.
#ifndef AROPEPARTICLES_H
#define AROPEPARTICLES_H

#include "AParticles.h"
#include "TArray.h"

class ARopeParticles : public AParticles
{
public:
    virtual ~ARopeParticles();
    virtual unsigned int GetMinNumParticles();
    virtual bool IsVisible();
    virtual bool Update(float deltaTime);
    virtual unsigned int GetVertsPerNumParticles(unsigned int count);

protected:
    int NumSections();

private:
    /* 0x1C */ int m_unk1C;
    /* 0x20 */ int m_unk20;
    /* 0x24 */ int m_unk24;
    /* 0x28 */ int m_unk28;
    /* 0x2C */ int m_unk2C;
    /* 0x30 */ int m_unk30;
    /* 0x34 */ int m_unk34;
    /* 0x38 */ int m_unk38;
    /* 0x3C */ int m_unk3C;
    /* 0x40 */ int m_unk40;
    /* 0x44 */ int m_unk44;
    /* 0x48 */ int m_unk48;
    /* 0x4C */ int m_unk4C;
    /* 0x50 */ int m_unk50;
    /* 0x54 */ int m_unk54;
    /* 0x58 */ int m_unk58;
    /* 0x5C */ Toshi::TArray<Toshi::TVector3> m_aPoints;
    /* 0x6C */ float m_fRopeWidth;

public:
    void ResetPoints();

public:
    void SetRopeWidth(float width);

public:
    virtual void Deinitialize();

public:
    void AddPoint(const Toshi::TVector3&);
};

#endif
