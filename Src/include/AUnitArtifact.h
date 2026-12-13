// AUnitArtifact (SimJP.exe): an object placed in the park to draw dinosaurs or visitors.
#ifndef AUNITARTIFACT_H
#define AUNITARTIFACT_H
#include "ADynamics.h"
#include "TObject.h"

class ASaveData;

namespace Toshi
{
class TVector3;
}

using Toshi::TClass;
using Toshi::TObject;

class AUnitArtifact : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitArtifact)

public:
    virtual bool IsAtRest();
    virtual bool IsSerialiseable();

private:
    /* 0x04 */ unsigned char m_unk04[0x78];
    /* 0x7C */ ADynamics m_oDynamics;

public:
    virtual Toshi::TClass& GetSteerClass() const;

public:
    virtual void SetVelocity(Toshi::TVector3 const&);

public:
    virtual bool Serialise(ASaveData&);

public:
    virtual bool Deserialise(ASaveData&);
};

#endif
