// AUnitHelicopterCommon (SimJP.exe): the helicopter behaviour shared by the player helicopters.
#ifndef AUNITHELICOPTERCOMMON_H
#define AUNITHELICOPTERCOMMON_H
#include "AUnitHelicopter.h"

class AAccessorTable;
class AServiceTarget;

extern unsigned char g_8b7810[];

class AUnitHelicopterCommon : public AUnitHelicopter
{
    TOSHI_DECLARE_CLASS(AUnitHelicopterCommon)

public:
    enum ItemType { };

protected:
    virtual bool Imp_IsOrderAllowed_JumpToDinoVetDepot();
    virtual bool Imp_IsOrderAllowed_JumpToRangerDepot();
    virtual bool Imp_ExecuteOrder_FlyControlOrder();
public:
    static AAccessorTable* StaticGetAccessorTable();
    virtual AAccessorTable* GetAccessorTable();
protected:
    bool IsBusy() const;
    void ClearBusyFlag();
    void SetBusyFlag();
public:
    int GetDefaultItemCount(ItemType type) const;
    void SetDefaultItemCount(ItemType type, int count);
    int GetItemCount(ItemType type) const;
    void SetItemCount(ItemType type, int count);
    bool IsMaintenanceNeeded() const;
    virtual const AServiceTarget* GetCurrentServiceTarget();
    virtual void OrdersBroken();
    virtual bool UserHasControl() const;
    void SetDepotNeedsMaintenance(bool needed);
    bool IsMiniGameRefuelingFinished() const;
    bool IsMiniGameRefueling() const;
    virtual bool IsRescuingVisitor();
    virtual void CmdMiniGameDropArtifact(const Toshi::TVector3& point, int artifact);
    virtual void CmdMiniGameRescueUnit(AUnit* unit);
    virtual void CmdMiniGameGotoPosition(const Toshi::TVector3& point);
    virtual void CmdMiniGameGotoUnit(AUnit* unit);
    virtual void CmdRemoveUserControl();
    virtual void ArrivalNotification();
    virtual void CmdIslandArrival(float time);
    bool IsOrderAllowed_Info();
    bool ExecuteOrder_JumpToDinoVetDepot();
    bool ExecuteOrder_JumpToRangerDepot();

private:
    void f4d29a0();
    void f4d49b0();

    /* 0xA4 */ unsigned char m_unkA4[0x6C];
    /* 0x110 */ bool m_unk110;
    /* 0x114 */ const AServiceTarget* m_pServiceTarget;
    /* 0x118 */ unsigned char m_unk118[4];
    /* 0x11C */ int m_iControlState;
    /* 0x120 */ unsigned char m_unk120[4];
    /* 0x124 */ bool m_unk124;
    /* 0x128 */ int m_aiItemCount[7];
    /* 0x144 */ int m_aiDefaultItemCount[7];
    /* 0x160 */ bool m_bBusy;
    /* 0x161 */ unsigned char m_unk161[2];
    /* 0x163 */ bool m_bDepotNeedsMaintenance;
    /* 0x164 */ unsigned char m_unk164[4];
    /* 0x168 */ bool m_bMiniGameRefueling;
    /* 0x169 */ bool m_bMiniGameRefuelingFinished;

public:
    virtual void ClearTask();

protected:
    void UnclaimTask();
};

#endif
