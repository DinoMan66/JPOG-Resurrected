// AFollowState (SimJP.exe): the state in which the camera follows a unit.
#ifndef AFOLLOWSTATE_H
#define AFOLLOWSTATE_H
#include "TManagedPtr.h"
#include "AScrollingState.h"
#include "AUnit.h"

using Toshi::TClass;
using Toshi::TObject;

class AFollowState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(AFollowState)

public:
    virtual void SetSelectedUnit(AUnit* unit);
    virtual AUnit* GetSelectedUnit();

protected:
    virtual void UpdateSelection();

protected:
    /* 0x60 */ unsigned char m_unk60[0x4];
    /* 0x64 */ Toshi::TManagedPtr<AUnitProxy> m_pSelectedUnit;

public:
    virtual void FlushUnitProxy();

public:
    virtual void OnDeactivate();

public:
    virtual void OnRemoval();

public:
    virtual bool OnUpdate(float deltaTime);

public:
    AFollowState(Toshi::TManagedPtr<AUnitProxy> unit);
    virtual ~AFollowState();
public:
    virtual void OnInsertion();

public:
    virtual void OnActivate();
};

#endif
