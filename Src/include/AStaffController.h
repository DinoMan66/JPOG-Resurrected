// AStaffController (SimJP.exe): hires, fires and pays one kind of park staff.
#ifndef ASTAFFCONTROLLER_H
#define ASTAFFCONTROLLER_H
#include "AUnitComponent.h"
#include "AMessagePopupState.h"

class PPropertyValue;

class AAccessorTable;
extern AAccessorTable g_8b72d0;

class ASaveData;

class AStaffController : public AUnitComponent
{
    TOSHI_DECLARE_CLASS(AStaffController)

public:
    virtual ~AStaffController();

public:
    AStaffController();

public:
    // Virtual slots 32 to 37.
    virtual bool CanHireStaff();
    virtual bool CanFireStaff();
protected:
    virtual bool CanJumpToStaff();
    virtual void JumpToStaff();
private:
    virtual void StaffHireAux(int staff);
    virtual void StaffFireAux(int staff, int remaining);

public:
    int GetWagesPerMonth();
    void StaffFire(int staff);
    void StaffFire();
    void StaffHire();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) int GetNumStaff()
    {
        return m_iNumStaff;
    }
    int GetMaxStaff();
    virtual AAccessorTable* GetAccessorTable();
    void JumpToButton(const PPropertyValue& value);
    void CanJumpToButton(bool& visible, bool& enabled);
    void CanFireStaffButton(bool& visible, bool& enabled);
    void CanHireStaffButton(bool& visible, bool& enabled);

protected:
    /* 0x10 */ int m_iMinStaff;
    /* 0x14 */ int m_iMaxStaff;
    /* 0x18 */ int m_iNumStaff;
    /* 0x1C */ float m_fWagePerStaff;
    /* 0x20 */ int m_iLastMonthProfit;
    /* 0x24 */ int m_iNewMonthProfit;
    /* 0x28 */ int m_iTotalProfit;

public:
    void GetTotalCost(PPropertyValue& value);
    void GetNewMonthCost(PPropertyValue& value);
    void GetLastMonthCost(PPropertyValue& value);
    void GetTotalProfit(PPropertyValue& value);
    void GetNewMonthProfit(PPropertyValue& value);
    void GetLastMonthProfit(PPropertyValue& value);
    void GetMaxStaffAc(PPropertyValue& value);
    void GetMinStaffAc(PPropertyValue& value);
    void GetNumStaffAc(PPropertyValue& value);

public:
    void GetMonthlyCost(PPropertyValue& value);

public:
    int GetMinStaff();

public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

private:
    /* 0x2C */ bool m_bFireStaffOnDamage;        // name: string "FireStaffOnDamage"
    /* 0x2D */ unsigned char m_unk2D[3];
    /* 0x30 */ Toshi::TListener<AStaffController, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oFireListener;      // name: caller (FireStaffButton)

public:
    void HireStaffButton(const PPropertyValue&);
    void FireStaffButton(const PPropertyValue&);
public:
    virtual void Initialise(AUnit &, PProperties const *);

public:
    virtual void DebugCreateAllSlaveUnits();

protected:
    virtual void Imp_UpdateControl(float);

protected:
    static bool __stdcall OnFireConfirm(AStaffController*, AMessagePopupState*, AMessagePopupState::ResponseEvent*);
};

#endif
