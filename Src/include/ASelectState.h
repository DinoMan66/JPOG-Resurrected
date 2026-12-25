// ASelectState (SimJP.exe): the state in which the player selects units.
#ifndef ASELECTSTATE_H
#define ASELECTSTATE_H
#include "AFollowState.h"
#include "AGUISystem.h"
#include "TObject.h"
#include "AUnitOrder.h"

class AUnitOrder;

using Toshi::TClass;
using Toshi::TObject;

class ASelectState : public AFollowState
{
    TOSHI_DECLARE_CLASS(ASelectState)

public:
    ASelectState(Toshi::TManagedPtr<AUnitProxy> unit);

protected:
    void SetContextButtonOrder(AGUIGameHUD::ContextButton button, AUnit* unit, AUnitOrder::Type type);
    const AUnitOrder* GetContextButtonOrder(AGUIGameHUD::ContextButton button) const;

private:
    void ClearContextButtonOrder(AGUIGameHUD::ContextButton button);
    void TargetNextNearestUnit();

private:
    /* 0x68 */ unsigned char m_unk68[0x4];
    /* 0x6C */ float m_unk6C;
    /* 0x70 */ const AUnitOrder* m_apContextButtonOrders[4];
    /* 0x80 */ bool m_bUnk80;

public:
    virtual void OnRemoval();

public:
    virtual ~ASelectState();

protected:
    void ClearContextButtonOrders();
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();

protected:
    virtual void UpdateSelection();
};

#endif
