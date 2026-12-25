// ACommonBuildingComponent (SimJP.exe): money, cleanliness and visitors of a park building.
#ifndef ACOMMONBUILDINGCOMPONENT_H
#define ACOMMONBUILDINGCOMPONENT_H
#include "AUnitComponent.h"

#include "APlayerInfo.h"

#include "ACommonBuildingData.h"
#include "TVector.h"

class PPropertyValue;
class ASeparateAnimation;

class ASaveData;
class ANamedAnimation;

class ACommonBuildingComponent : public AUnitComponent
{
private:
    static const ANamedAnimation sm_oStaffCleanAnim;
    static const ANamedAnimation sm_oStaffCowerAnim;
public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

public:
    ACommonBuildingComponent();

private:
    TOSHI_DECLARE_CLASS(ACommonBuildingComponent)
    friend class AUnitBuildingDialog;

public:
    float GetHealthRatio() const;
    __declspec(dllexport) int GetMaxHealth() const
    {
        return static_cast<const ACommonBuildingData*>(GetUnitStaticData())->m_iMaxHealth;
    }
    __declspec(dllexport) int GetHealth() const
    {
        return m_iHealth;
    }
    __declspec(dllexport) bool IsDinosaurInside() const
    {
        return m_ucDinosaursInside != 0;
    }
    virtual int GetCapacity() const;
    virtual int GetPopulation() const;
    const ACommonBuildingData* GetCommonData() const;
    ACommonBuildingData* GetCommonData();
    bool IsCleanNowRequested() const;
    float GetCleanPriority() const;
    float GetCleanliness() const;
private:
    void DinosaurExited();
public:
    int GetLastMonthCost();
    int GetQuarterThroughput();
    int GetQuarterProfit();
    virtual AAccessorTable* GetAccessorTable();
    void AddSatChange(float change);
    bool IsLockedScaredVisitors();
    void HaveExpense(int amount, APlayerInfo::MoneyType type);
    void HaveIncome(int amount, APlayerInfo::MoneyType type);

protected:
    virtual const Toshi::TClass* GetStaticDataClass();

private:

    static AAccessorTable ms_oAccessorTable;

    /* 0x10 */ int m_iLastMonthProfit;
    /* 0x14 */ int m_iNewMonthProfit;
    /* 0x18 */ int m_iQuarterProfit;
    /* 0x1C */ int m_iTotalProfit;
    /* 0x20 */ int m_iLastMonthThroughput;
    /* 0x24 */ int m_iNewMonthThroughput;
    /* 0x28 */ int m_iQuarterThroughput;
    /* 0x2C */ int m_iTotalThroughput;
    /* 0x30 */ float m_fCleanliness;
    /* 0x34 */ float m_fAvIncSat;
    /* 0x38 */ int m_iPopulation;
    /* 0x3C */ int m_iHealth;
    /* 0x40 */ float m_fCleanPriority;
    /* 0x44 */ unsigned char m_uiFlags;
    /* 0x45 */ unsigned char m_ucDinosaursInside;
    /* 0x46 */ unsigned char m_unk46[2];
    /* 0x48 */ float m_fCowerTime;

public:
    void GetHealth(PPropertyValue& value);
    void GetCapacity(PPropertyValue& value);
    void GetPopulation(PPropertyValue& value);
    void GetAvIncSat(PPropertyValue& value);
    void GetCleanNowRequest(PPropertyValue& value);
    void GetCleanPriority(PPropertyValue& value);
    void GetCleanliness(PPropertyValue& value);
    void GetTotalThroughput(PPropertyValue& value);
    void GetNewMonthThroughput(PPropertyValue& value);
    void GetLastMonthThroughput(PPropertyValue& value);
    void GetTotalProfit(PPropertyValue& value);
    void GetNewMonthProfit(PPropertyValue& value);
    void GetLastMonthProfit(PPropertyValue& value);

public:
    void CleanBuilding();

public:
    virtual ~ACommonBuildingComponent();
    virtual void Initialise(AUnit& unit, const PProperties* properties);
    void SetCleanNowRequest(bool request);
    void SetCleanPriority(float priority);
    bool CanHaveScaredVisitors();
    bool CanHaveNormalVisitors();
    void LockScaredVisitors();
    void SetHealth(int health);
    void ChangeHealth(int change);
    ASeparateAnimation* GetStaffAnim();
    void StaffAnimPlayNormal(bool loop);
    void StaffAnimPlayCower(bool loop);
    void StaffAnimStopNormal();
    void StaffAnimStopCower();
    void StaffAnimSetAutoBlend(bool blend);
public:
    virtual int GetPathCodeForName(Toshi::TPCString const &);

public:
    virtual bool IsPathExitUnlocked(AUnit const &, int);

public:
    virtual float GetPathExitDelay(AUnit const &, int);

public:
    virtual void UnitExitedPath(AUnit &, int);

public:
    virtual void UnitEnqueuedPath(AUnit &, int);

public:
    virtual void UnitDequeuedPath(AUnit &, int);

protected:
    virtual void Imp_UpdateControl(float);

public:
    void ObtainProfitFromVisitor(int, int, AVisitorInterface &);

public:
    void AddDirtiness(float);

public:
    void HaveIncomeAndExpense(int, int, APlayerInfo::MoneyType, APlayerInfo::MoneyType);

public:
    void UnitEnteredBuilding(AUnit &);
    void UnitExitedBuilding(AUnit& unit);

public:
    void HaveIncomeAndExpenseAtPosition(int income, int expense, const Toshi::TVector3& position, APlayerInfo::MoneyType incomeType, APlayerInfo::MoneyType expenseType);

private:
    void DinosaurEntered();

public:
    void SetToFullHealth();
};

#endif
