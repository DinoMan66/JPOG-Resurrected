// AActualStaffControllerList (SimJP.exe): the controllers of one kind of staff.
#ifndef AACTUALSTAFFCONTROLLERLIST_H
#define AACTUALSTAFFCONTROLLERLIST_H
#include "AActualStaffController.h"
#include "TObject.h"

class AServiceTarget;

class ASaveData;
class AUnit;

class AActualStaffController;
class AUnitStaff;

using Toshi::TClass;
using Toshi::TObject;

#include "AServiceTarget.h"

class AActualStaffControllerList : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AActualStaffControllerList)

public:
    int NumTargetsRemaining() const;
    int GetTotalNumStaff();
    bool StaffRequestTask(AUnit& unit, int staffType);
    // In-class inline: AActualStaffController::StaffHireAux reads the array directly.
#ifdef ASTAFFCONTROLLERLIST_GETCONTROLLER_NOT_INLINED       // the original calls it in CreateNewStaff
    AActualStaffController* GetController(int index);
#else
    __declspec(dllexport) AActualStaffController* GetController(int index)
    {
        return m_apControllers[index];
    }
#endif
    int GetMaxControllers();
    int GetNumControllers();

    // virtual functions in the original vtable order
    virtual void Create();
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    virtual void StaffAdded();
    virtual void StaffRemoved();

protected:
    // overloads: the compiler lays these out in reverse, so the one for a target is slot 8 as in the original
    virtual int CalculateBasePriority(const AUnit* unit, AServiceTarget::TargetType type) const = 0;
    virtual int CalculateBasePriority(const AServiceTarget* target) const = 0;
    virtual float CalculatePriorityModifier(AActualStaffController* controller, AUnit* unit) const = 0;
    virtual bool AssignStaffTask(AUnit& unit, AServiceTarget* target) = 0;
    friend class AActualStaffController;
    virtual AUnit* CreateNewStaffAux(AActualStaffController* controller) = 0;

protected:
    /* 0x04 */ AActualStaffController** m_apControllers;
public:
    /* 0x08 */ int m_iNumControllers; // read directly by other classes

protected:
    /* 0x0C */ int m_iMaxControllers;
    /* 0x10 */ bool m_bCleaners;    // name: guess (the constructor's second parameter); gates the priority modifiers
    /* 0x14 */ Toshi::TNodeList<AServiceTarget> m_oServiceTargets;   // its count (+0x20) is NumTargetsRemaining

public:
    /* 0x24 */ int m_iTotalNumStaff; // read directly by other classes

public:
    void RemoveController(int index);

public:
    AServiceTarget const* FindServiceTarget(AServiceTarget*);

protected:
    bool ServiceTargetExists(AServiceTarget*);

public:
    AActualStaffControllerList(int maxControllers, bool cleaners);
    virtual ~AActualStaffControllerList();

public:
    void RemoveServiceTarget(AUnit* unit);
    int GetSerialisationReference(AServiceTarget* target);
    AServiceTarget* DeserialiseLinkReference(int reference);
    int NumUnclaimedTargets() const;
    void AddServiceTarget(AServiceTarget* target);
    void UpdateAllServiceTargetPriorityModifiers();

private:
    void SetServiceTargetPriorityModifiers(AServiceTarget* target);

public:
    const AServiceTarget* FindServiceTarget(AUnit* unit);
    void UnclaimServiceTarget(AUnit* unit);
    AServiceTarget* UpdateServiceTarget(AUnit* unit, AServiceTarget::TargetType type);
    int AddController(AActualStaffController* controller);
    // In-class inline: nothing calls it.
    AUnit* CreateNewStaff(int index);
    void RemoveServiceTarget(const AServiceTarget* target);
    void RemoveServiceTarget(AServiceTarget* target);
    bool OperateOnStaff(bool (__stdcall *function)(AUnitStaff* staff));

private:
    AServiceTarget* AddServiceTarget(AUnit* unit, AServiceTarget::TargetType type);

private:
    void ServiceTargetRemoved(AServiceTarget *);
};

inline __declspec(dllexport) bool AActualStaffController::StaffRequestTask(AUnit& unit)
{
    return m_pList->StaffRequestTask(unit, m_iStaffType);
}

#endif
