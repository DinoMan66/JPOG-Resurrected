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
    // overloads: the compiler lays these out in reverse, so the one for a unit is slot 9 as in the original
    virtual int CalculateBasePriority(const AServiceTarget* target) const;
    virtual int CalculateBasePriority(const AUnit* unit, AServiceTarget::TargetType type) const;

public:
    virtual bool Serialise(ASaveData&);

public:
    virtual bool Deserialise(ASaveData&);

public:
    ADinoVetControllerList();
    virtual ~ADinoVetControllerList();
protected:
    virtual bool AssignStaffTask(AUnit &, AServiceTarget *);

protected:
    virtual AUnit * CreateNewStaffAux(AActualStaffController *);
};

#endif
