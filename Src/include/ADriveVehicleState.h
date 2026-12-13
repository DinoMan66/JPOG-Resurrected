// ADriveVehicleState (SimJP.exe): the state of driving a vehicle yourself.
#ifndef ADRIVEVEHICLESTATE_H
#define ADRIVEVEHICLESTATE_H
#include "AFollowState.h"
#include "TObject.h"

class AUnitStaff;

using Toshi::TClass;
using Toshi::TObject;

class ADriveVehicleState : public AFollowState
{
    TOSHI_DECLARE_CLASS(ADriveVehicleState)

protected:
    AUnitStaff* GetVehicle();

private:
    /* 0x68 */ unsigned char m_unk68[0x4];
    /* 0x6C */ AUnitStaff* m_pVehicle;

public:
    virtual void OnDeactivate();

public:
    virtual bool OnUpdate(float deltaTime);

public:
    virtual ~ADriveVehicleState();
};

#endif
