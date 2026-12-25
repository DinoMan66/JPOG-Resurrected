// AActualStaffController (SimJP.exe): the controller of one kind of staff.
#ifndef AACTUALSTAFFCONTROLLER_H
#define AACTUALSTAFFCONTROLLER_H
#include "AStaffController.h"
#include "TObject.h"
#include "AUnit.h"
#include "TManagedPtr.h"

class AActualStaffControllerList;
class AUnitStaff;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;

class AActualStaffController : public AStaffController
{
    TOSHI_DECLARE_CLASS(AActualStaffController)

public:
    virtual ~AActualStaffController();

public:
    AActualStaffController();



public:
    virtual bool CanFireStaff();

public:
    virtual bool CanHireStaff();

public:
    bool StaffRequestTask(AUnit& unit);
    AUnitStaff* GetStaff(int index);
    bool StaffFireRef(AUnitStaff* staff);

private:
    /* 0x44 */ AActualStaffControllerList* m_pList;
    /* 0x48 */ Toshi::TManagedPtr<AUnitProxy>* m_aoStaff;
    /* 0x4C */ int m_iStaffType;
    /* 0x50 */ unsigned char m_unk50;

public:
    virtual bool Serialise(ASaveData& data);
public:
    virtual void Initialise(AUnit &, PProperties const *);

public:
    virtual void OnPostCreate();

public:
    virtual bool Deserialise(ASaveData &);

protected:
    virtual void Imp_UpdateControl(float);

protected:
    virtual bool CanJumpToStaff();

protected:
    virtual void JumpToStaff();

private:
    virtual void StaffHireAux(int);

private:
    virtual void StaffFireAux(int, int);

    // virtual functions in the original vtable order
public:
    virtual float GetPriorityModifier(AUnit* unit);
    virtual bool HaveSeparatePriorities();

public:
    void StaffDestroyed(AUnitStaff*);
};

#endif
