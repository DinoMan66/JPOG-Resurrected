// Obstructions for moving objects (SimJP.exe).
#ifndef AKINEMATICSOBSTRUCTIONS_H
#define AKINEMATICSOBSTRUCTIONS_H
#include "TObject.h"
#include "TVector.h"

class PProperties;
#include "TVector.h"

class ASaveData;
class AActiveUnit;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class AKinematicsObstruction : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AKinematicsObstruction)

public:
    AKinematicsObstruction();
    virtual ~AKinematicsObstruction();
    virtual bool Initialise(const Toshi::TVector3& position, const Toshi::TQuaternion& rotation, const PProperties* properties) = 0;
    virtual void AffectUnit(const Toshi::TVector3& position, Toshi::TVector3& velocity, Toshi::TVector3& facing) = 0;
    virtual float GetEarlyStopRadius(const Toshi::TVector3& position) = 0;
};

class AKinematicsObstructionCircle : public AKinematicsObstruction
{
    TOSHI_DECLARE_CLASS(AKinematicsObstructionCircle)

public:
    AKinematicsObstructionCircle();

private:
    /* 0x04 */ Toshi::TVector3 m_unk04;
    /* 0x10 */ float m_unk10;
    /* 0x14 */ float m_unk14;

public:
    virtual ~AKinematicsObstructionCircle();
    virtual bool Initialise(const Toshi::TVector3& position, const Toshi::TQuaternion& rotation, const PProperties* properties);
    virtual void AffectUnit(const Toshi::TVector3& position, Toshi::TVector3& velocity, Toshi::TVector3& facing);
    virtual float GetEarlyStopRadius(const Toshi::TVector3& position);
};

#endif
