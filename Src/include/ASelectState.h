// ASelectState (SimJP.exe): the state in which the player selects units.
#ifndef ASELECTSTATE_H
#define ASELECTSTATE_H
#include "AFollowState.h"
#include "AGUISystem.h"
#include "TObject.h"

class AUnitOrder;

using Toshi::TClass;
using Toshi::TObject;

class ASelectState : public AFollowState
{
    TOSHI_DECLARE_CLASS(ASelectState)

protected:
    const AUnitOrder* GetContextButtonOrder(AGUIGameHUD::ContextButton button) const;

private:
    void ClearContextButtonOrder(AGUIGameHUD::ContextButton button);
    void TargetNextNearestUnit();

private:
    /* 0x68 */ unsigned char m_unk68[0x8];
    /* 0x70 */ const AUnitOrder* m_apContextButtonOrders[8];

public:
    virtual void OnRemoval();

public:
    virtual ~ASelectState();

protected:
    void ClearContextButtonOrders();
};

#endif
