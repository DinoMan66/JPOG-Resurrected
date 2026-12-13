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
    virtual bool HaveSeparatePriorities();

public:
    virtual float GetPriorityModifier(AUnit* unit);

public:
    virtual bool CanFireStaff();

public:
    virtual bool CanHireStaff();

public:
    bool StaffRequestTask(AUnit& unit);
    AUnitStaff* GetStaff(int index);

private:
    /* 0x2C */ unsigned char m_unk2C[0x18];
    /* 0x44 */ AActualStaffControllerList* m_pList;
    /* 0x48 */ Toshi::TManagedPtr<AUnitProxy>* m_aoStaff;
    /* 0x4C */ int m_iStaffType;
    /* 0x50 */ bool m_unk50;

public:
    virtual bool Serialise(ASaveData& data);
};

#endif
