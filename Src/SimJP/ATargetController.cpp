// ATargetController: the chooser of targets.
#include "ATargetController.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ATargetController)

bool ATargetController::Deserialise(ASaveData& data)
{
    return true;
}

bool ATargetController::Serialise(ASaveData& data)
{
    return true;
}

ATargetController::~ATargetController()
{
}

ATargetController::ATargetController()
{
}
