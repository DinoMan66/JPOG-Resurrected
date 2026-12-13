// APerception (SimJP.exe): what a unit notices around it; this base version notices nothing.
#ifndef APERCEPTION_H
#define APERCEPTION_H
#include "TObject.h"
#include "TVector.h"

class AUnit;
class ASaveData;

using Toshi::TClass;
using Toshi::TObject;

class APerception : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(APerception)

public:
    enum AvailabilityType { };

    virtual void ForceRefresh();
    virtual unsigned int GetHighestUnitUID(const AUnit& unit, bool (*filter)(const AUnit&, const AUnit&, const AUnit*, bool&));
    virtual unsigned int GetHighestUnitUID(AvailabilityType type, const AUnit& unit, bool (*filter)(const AUnit&, const AUnit&, const AUnit*, bool&));
    virtual unsigned int GetHighestUnitUID_PosOffset(AvailabilityType type, const AUnit& unit, const Toshi::TVector3& offset);
    virtual int GetAvailabilityCount(AvailabilityType type);
    virtual bool GetHighestAvailabilityPos(AvailabilityType type, const AUnit& unit, Toshi::TVector3& position);
    virtual bool GetClosestWaterHeight(const AUnit& unit, Toshi::TVector3& position, float range);
    virtual void AddUnitToPerception(const AUnit& unit, const AUnit& other, bool visible);
    virtual void ExcludeUnitTemporary(const AUnit& unit, const AUnit& other);
    virtual int GetUnitCount(const AUnit& unit, bool (*filter)(const AUnit&, const AUnit&, const AUnit*, bool&));
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    virtual void PrintDebugData();

public:
    APerception();
    virtual ~APerception();
};

#endif
