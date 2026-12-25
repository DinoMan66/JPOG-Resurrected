// ADinoVetControllerList: the queue of dinosaur vet jobs.
#include "ADinoVetControllerList.h"
#include "AActualStaffController.h"
#include "AUnitManager.h"
#include "AServiceTarget.h"
#include "AUnitHelicopterCommon.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinoVetControllerList)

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

bool ADinoVetControllerList::AssignStaffTask(AUnit& unit, AServiceTarget* target)
{
    return static_cast<AUnitHelicopterCommon&>(unit).AssignTask(target);
}

AUnit* ADinoVetControllerList::CreateNewStaffAux(AActualStaffController* controller)
{
    AUnitHelicopterCommon* helicopter = static_cast<AUnitHelicopterCommon*>(
        AUnitManager::GetUnitManager()->CreateUnit("vetcopt", Toshi::TVector3::VEC_ZERO, Toshi::TVector3::VEC_POSX));
    helicopter->SetDepot(controller->GetOwner());
    helicopter->AssignTask(0);
    return helicopter;
}
