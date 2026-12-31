// AUnitArtifact (SimJP.exe): an object placed in the park to draw dinosaurs or visitors.
#ifndef AUNITARTIFACT_H
#define AUNITARTIFACT_H
#include "ADynamics.h"
#include "TObject.h"
#include "AActiveUnit.h"

class ASaveData;

namespace Toshi
{
class TVector3;
}

using Toshi::TClass;
using Toshi::TObject;

class ASplashParticles;

class AUnitArtifact : public AVisibleUnit
{
    TOSHI_DECLARE_CLASS(AUnitArtifact)

public:
    virtual ~AUnitArtifact();

public:
    AUnitArtifact();

public:
    virtual bool IsAtRest();
    virtual bool IsSerialiseable();

private:

    /* 0x7C */ ADynamics m_oDynamics;

public:
    virtual Toshi::TClass& GetSteerClass() const;

public:
    virtual void SetVelocity(Toshi::TVector3 const&);

public:
    virtual bool Serialise(ASaveData&);

public:
    virtual bool Deserialise(ASaveData&);

private:
    /* 0xE8 */ float m_fDinoCheckTime;                  // name: caller (CheckForNearbyDinos)
    /* 0xEC */ ASplashParticles* m_pParticles;
public:
    virtual void InitialiseUnit(Toshi::TVector3 const &, Toshi::TVector3 const &);

public:
    virtual bool OnCreate();

protected:
    virtual void Imp_UpdateAesthetics(float);

public:
    virtual void EmitLureGas();

public:
    void RefreshObject();
};

#endif
