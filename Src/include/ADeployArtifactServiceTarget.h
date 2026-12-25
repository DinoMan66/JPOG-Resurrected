// ADeployArtifactServiceTarget (SimJP.exe): a job to place an artifact somewhere.
#ifndef ADEPLOYARTIFACTSERVICETARGET_H
#define ADEPLOYARTIFACTSERVICETARGET_H
#include "AServiceTarget.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;
class ADeployArtifactServiceTarget : public AServiceTarget
{
public:
    virtual bool Serialise(ASaveData& data);

    TOSHI_DECLARE_CLASS(ADeployArtifactServiceTarget)

public:
    virtual bool IsUnitTarget() const;
    virtual bool IsMatch(AServiceTarget& target) const;
    virtual bool IsMatch(AUnit* unit) const;
    virtual bool IsValid() const;
    int GetArtifactType();
    Toshi::TVector3& GetTargetPos();

private:
    /* 0x28 */ Toshi::TVector3 m_oTargetPos;
    /* 0x34 */ int m_iArtifactType;

public:
    __declspec(dllexport) ADeployArtifactServiceTarget() {}
    ADeployArtifactServiceTarget(const Toshi::TVector3& position, int artifactType);
    virtual ~ADeployArtifactServiceTarget();

public:
    virtual const Toshi::TVector3 GetTargetPos() const;

public:
    virtual bool Deserialise(ASaveData& data);
};

#endif
