// ARopeParticles (SimJP.exe): the particles that draw a rope.
#ifndef AROPEPARTICLES_H
#define AROPEPARTICLES_H

#include "TVector.h"

class ARopeParticles
{
public:
    virtual unsigned int GetMinNumParticles();
    virtual bool IsVisible();
    virtual bool Update(float deltaTime);
    virtual unsigned int GetVertsPerNumParticles(unsigned int count);

protected:
    int NumSections();

private:
    /* 0x04 */ unsigned short m_usNumParticles;
    /* 0x06 */ unsigned char m_unk06[0x5A];
    /* 0x60 */ int m_iNumPoints;
    /* 0x64 */ int m_unk64;
    /* 0x68 */ Toshi::TVector3* m_pPoints;
    /* 0x6C */ float m_fRopeWidth;

public:
    void ResetPoints();

public:
    void SetRopeWidth(float width);
};

#endif
