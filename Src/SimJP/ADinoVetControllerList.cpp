// ADinoVetControllerList: the queue of dinosaur vet jobs.
#include "ADinoVetControllerList.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ADinoVetControllerList)

float ADinoVetControllerList::CalculatePriorityModifier(AActualStaffController* controller, AUnit* unit) const
{
    return 1.0f;
}

int ADinoVetControllerList::CalculateBasePriority(const AUnit* unit, AServiceTarget::TargetType type) const
{
    return 100;
}

bool ADinoVetControllerList::Serialise(ASaveData& data)
{
    AActualStaffControllerList::Serialise(data);
    return true;
}

bool ADinoVetControllerList::Deserialise(ASaveData& data)
{
    AActualStaffControllerList::Deserialise(data);
    return true;
}

ADinoVetControllerList::ADinoVetControllerList()
    : AActualStaffControllerList(40, false)
{
}

ADinoVetControllerList::~ADinoVetControllerList()
{
}
