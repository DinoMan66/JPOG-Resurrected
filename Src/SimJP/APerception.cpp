// APerception: what a unit notices around it; this base version notices nothing.
#include "APerception.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(APerception)

void APerception::ForceRefresh()
{
}

unsigned int APerception::GetHighestUnitUID(const AUnit& unit, bool (*filter)(const AUnit&, const AUnit&, const AUnit*, bool&))
{
    return 0;
}

unsigned int APerception::GetHighestUnitUID(AvailabilityType type, const AUnit& unit, bool (*filter)(const AUnit&, const AUnit&, const AUnit*, bool&))
{
    return 0;
}

unsigned int APerception::GetHighestUnitUID_PosOffset(AvailabilityType type, const AUnit& unit, const Toshi::TVector3& offset)
{
    return 0;
}

int APerception::GetAvailabilityCount(AvailabilityType type)
{
    return 0;
}

bool APerception::GetHighestAvailabilityPos(AvailabilityType type, const AUnit& unit, Toshi::TVector3& position)
{
    return false;
}

bool APerception::GetClosestWaterHeight(const AUnit& unit, Toshi::TVector3& position, float range)
{
    return false;
}

void APerception::AddUnitToPerception(const AUnit& unit, const AUnit& other, bool visible)
{
}

void APerception::ExcludeUnitTemporary(const AUnit& unit, const AUnit& other)
{
}

int APerception::GetUnitCount(const AUnit& unit, bool (*filter)(const AUnit&, const AUnit&, const AUnit*, bool&))
{
    return 0;
}

bool APerception::Serialise(ASaveData& data)
{
    return true;
}

bool APerception::Deserialise(ASaveData& data)
{
    return true;
}

void APerception::PrintDebugData()
{
}

APerception::APerception()
{
}

APerception::~APerception()
{
}

APerception::AvailabilityType __stdcall APerception::GetAvailabilityTypeFromName(const Toshi::TCString& name)
{
    int type;
    for (type = 0; type < 11; type++)
    {
        if (m_aAvailabilityNames[type] == name)
        {
            break;
        }
    }
    return static_cast<AvailabilityType>(type);
}
