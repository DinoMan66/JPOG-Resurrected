// ADinoVetControllerList (SimJP.exe): the queue of dinosaur vet jobs.
#ifndef ADINOVETCONTROLLERLIST_H
#define ADINOVETCONTROLLERLIST_H
#include "AActualStaffControllerList.h"
#include "TObject.h"
#include "AServiceTarget.h"

class ASaveData;

class AActualStaffController;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class ADinoVetControllerList : public AActualStaffControllerList
{
    TOSHI_DECLARE_CLASS(ADinoVetControllerList)

protected:
    virtual float CalculatePriorityModifier(AActualStaffController* controller, AUnit* unit) const;
    virtual int CalculateBasePriority(const AUnit* unit, AServiceTarget::TargetType type) const;

public:
    virtual bool Serialise(ASaveData&);

public:
    virtual bool Deserialise(ASaveData&);

public:
    ADinoVetControllerList();
    virtual ~ADinoVetControllerList();
};

#endif
