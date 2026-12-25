// AUnitHelicopter: destructor.
#include "AUnitHelicopter.h"
#include "AWeatherManager.h"
#include "TNewDelete.h"
#include "AUnitHelicopterCommon.h"

AUnitHelicopter::~AUnitHelicopter()
{
    DestroyAllPassengers();
}

AUnitHelicopterCommon::~AUnitHelicopterCommon()
{
}
