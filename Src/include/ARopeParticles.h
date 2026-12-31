// ARopeParticles (SimJP.exe): the particles that draw a rope.
#ifndef AROPEPARTICLES_H
#define AROPEPARTICLES_H

#include "AParticles.h"
#include "TArray.h"

extern const int g_842c40;     // the shift that gives the block of a particle

// The values of every particle in blocks, found by the particle's number.  The original does not name the class.
// name: guess
class ABlockParticles : public AParticles
{
public:
    ABlockParticles();
    virtual ~ABlockParticles();

protected:
    // The first element of a block of the ages is at (index >> shift); the shifts belong to the element types.
    float& GetFirstAge(int index)
    {
        return m_apUnk2C[index >> g_842c40][0];
    }

    /* 0x1C */ Toshi::TArray<Toshi::TVector3*> m_apUnk1C;      // element types: guess (the shifts at 0x842c00, 0x842c40, 0x842c80)
    /* 0x2C */ Toshi::TArray<float*> m_apUnk2C;
    /* 0x3C */ Toshi::TArray<Toshi::TVector3*> m_apUnk3C;
    /* 0x4C */ float m_unk4C;
    /* 0x50 */ float m_unk50;
    /* 0x54 */ float m_unk54;
    /* 0x58 */ int m_unk58;
};

class __declspec(dllexport) ARopeParticles : public ABlockParticles
{
public:
    ARopeParticles();
    virtual ~ARopeParticles();
    virtual void Initialize();
    virtual unsigned int GetMinNumParticles();
    virtual bool IsVisible();
    virtual bool Update(float deltaTime);
    virtual unsigned int GetVertsPerNumParticles(unsigned int count);

protected:
    int NumSections();

private:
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
