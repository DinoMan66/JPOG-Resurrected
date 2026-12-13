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
    virtual bool IsSerialiseable();
    virtual const AServiceTarget* GetCurrentServiceTarget();
    virtual void CmdRemoveUserControl();
    virtual bool CmdRequestUserControl();
    virtual bool UserHasControl() const;
    virtual bool IsUserControlAllowed() const;
    virtual void AllowUserControl(bool allow);
    virtual bool CmdCrashBalloon();
    virtual AUnit* GetDepot();
protected:
    virtual void GetSceneGraphType(bool& shadowing, int& group);
public:
    virtual void HaveCleanedBuilding(AUnitBuilding* building, float amount);
    virtual void OrdersBroken();
    virtual void CmdLand(const AUnitBuilding& building);
    virtual void CmdGoTo(const Toshi::TVector3& point);
    virtual void CmdIncomingVisitors();

private:
    /* 0x7C */ AUnitProxy* m_pDepotProxy;

public:
    static AUnitOrders* __stdcall StaticGetOrders();
};

#endif
