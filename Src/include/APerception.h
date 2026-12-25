// APerception (SimJP.exe): what a unit notices around it; this base version notices nothing.
#ifndef APERCEPTION_H
#define APERCEPTION_H
#include "TObject.h"
#include "TCString.h"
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

    typedef bool (*UnitFilter)(const AUnit& unit, const AUnit& other, const AUnit* best, bool& better);

    // The functions in the order of the exported vtable
    virtual void ForceRefresh();
    virtual float GetDanger(AvailabilityType type, const AUnit& unit, AUnit** other) = 0;
    virtual float GetTerritoryRating(const AUnit& unit) const = 0;
    virtual float GetHighestAvailability(AvailabilityType type, const AUnit& unit) = 0;
    virtual unsigned int GetHighestUnitUID(AvailabilityType type, const AUnit& unit) = 0;
    virtual unsigned int GetHighestUnitUID(AvailabilityType type, const AUnit& unit, UnitFilter filter);
    virtual unsigned int GetHighestUnitUID(const AUnit& unit, UnitFilter filter);
    virtual unsigned int GetHighestUnitUID_PosOffset(AvailabilityType type, const AUnit& unit, const Toshi::TVector3& offset);
    virtual int GetAvailabilityCount(AvailabilityType type);
    virtual bool GetHighestAvailabilityPos(AvailabilityType type, const AUnit& unit, Toshi::TVector3& position);
    virtual bool GetClosestWaterHeight(const AUnit& unit, Toshi::TVector3& position, float range);
    virtual float GetSpeciesCrowding(const AUnit& unit) = 0;
    virtual void AddUnitToPerception(const AUnit& unit, const AUnit& other, bool visible);
    virtual void ExcludeUnitTemporary(const AUnit& unit, const AUnit& other);
    virtual int GetUnitCount(const AUnit& unit, UnitFilter filter);
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    virtual void PrintDebugData();

public:
    APerception();
    virtual ~APerception();

public:
    static const Toshi::TCString m_aAvailabilityNames[];
    static AvailabilityType __stdcall GetAvailabilityTypeFromName(const Toshi::TCString& name);
};

#endif
