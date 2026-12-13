// AActualStaffControllerList (SimJP.exe): the controllers of one kind of staff.
#ifndef AACTUALSTAFFCONTROLLERLIST_H
#define AACTUALSTAFFCONTROLLERLIST_H
#include "TObject.h"

class AServiceTarget;

class ASaveData;
class AUnit;

class AActualStaffController;

using Toshi::TClass;
using Toshi::TObject;

class AActualStaffControllerList : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AActualStaffControllerList)

public:
    int NumTargetsRemaining() const;
    int f4e8b40();
    int GetTotalNumStaff();
    bool StaffRequestTask(AUnit& unit, int staffType);
    AActualStaffController* GetController(int index);
    int GetMaxControllers();
    int GetNumControllers();
    virtual void Create();
    virtual void StaffRemoved();
    virtual void StaffAdded();

private:
    /* 0x04 */ AActualStaffController** m_apControllers;
public:
    /* 0x08 */ int m_iNumControllers; // read directly by other classes

private:
    /* 0x0C */ int m_iMaxControllers;
    /* 0x10 */ unsigned char m_unk10[0x10];
    /* 0x20 */ int m_iTargetsRemaining;

public:
    /* 0x24 */ int m_iTotalNumStaff; // read directly by other classes

public:
    void RemoveController(int index);

public:
    virtual bool Serialise(ASaveData&);

public:
    virtual bool Deserialise(ASaveData&);

public:
    AServiceTarget const* FindServiceTarget(AServiceTarget*);

protected:
    bool ServiceTargetExists(AServiceTarget*);

public:
    AActualStaffControllerList(int maxControllers, bool cleaners);
    virtual ~AActualStaffControllerList();

public:
    void RemoveServiceTarget(AUnit* unit);
};

#endif
