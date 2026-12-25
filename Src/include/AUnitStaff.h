// AUnitStaff (SimJP.exe): the base of the staff units (rangers, helicopters, jeeps).
#ifndef AUNITSTAFF_H
#define AUNITSTAFF_H
#include "AActiveUnit.h"

class AUnitOrders;

class AServiceTarget;
class AUnitBuilding;

class ASaveData;
class AUnitStaff : public AVisibleUnit
{
public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

    TOSHI_DECLARE_CLASS(AUnitStaff)

public:
    AUnitStaff();
    virtual ~AUnitStaff();

public:
    virtual bool IsSerialiseable();
protected:
    virtual void GetSceneGraphType(bool& shadowing, int& group);

private:
    /* 0x7C */ Toshi::TManagedPtr<AUnitProxy> m_oDepotProxy;

public:
    __declspec(dllexport) static AUnitOrders* __stdcall StaticGetOrders()
    {
        return AUnit::StaticGetOrders();
    }
public:
    virtual void OnDestroy();

    // virtual functions in the original vtable order
public:
    virtual void CmdIncomingVisitors();
    virtual void CmdGoTo(const Toshi::TVector3& point);
    virtual void CmdLand(const AUnitBuilding& building);
    virtual bool CmdCrashBalloon();
    virtual void AllowUserControl(bool allow);
    virtual bool IsUserControlAllowed() const;
    virtual bool UserHasControl() const;
    virtual bool CmdRequestUserControl();
    virtual void CmdRemoveUserControl();
    virtual void SetDepot(AUnit *);
    virtual AUnit* GetDepot();
    virtual const AServiceTarget* GetCurrentServiceTarget();
    virtual void OrdersBroken();
    virtual void FireStaff();
    virtual void StaffFiredByDepot();
    virtual void HaveCleanedBuilding(AUnitBuilding* building, float amount);

public:
    void JumpToDepot();
};

#endif
