// AMiniRgrAttackState (SimJP.exe): the mini game of attacking from the helicopter.
#ifndef AMINIRGRATTACKSTATE_H
#define AMINIRGRATTACKSTATE_H
#include "AMiniGameState.h"
#include "TObject.h"
#include "TVector.h"

class AUnitHelicopterCommon;

using Toshi::TClass;
using Toshi::TObject;

struct ACameraMoveStatus
{
    /* 0x00 */ unsigned char m_unk00[0xC];
    /* 0x0C */ bool m_bRunning;
};

class AMiniRgrAttackState : public AMiniGameState
{
    TOSHI_DECLARE_CLASS(AMiniRgrAttackState)

protected:
    void SetSedateFlags(unsigned int flags);
    void SetRetireFlags(unsigned int flags);

private:
    /* 0x780 */ unsigned char m_unk780[0x188];
    /* 0x908 */ int m_unk908;
    /* 0x90C */ unsigned char m_unk90C[0x8];
    /* 0x914 */ ACameraMoveStatus* m_pCameraMove;
    /* 0x918 */ unsigned char m_unk918[0xAC];
    /* 0x9C4 */ Toshi::TVector3 m_oTargetPos;
    /* 0x9D0 */ unsigned char m_unk9D0[0x18];
    /* 0x9E8 */ unsigned int m_uiRetireFlags;
    /* 0x9EC */ unsigned int m_uiSedateFlags;

public:
    enum Mode
    {
    };

private:
    static bool IsShootMode(AMiniRgrAttackState::Mode mode);
    static bool IsUtilMode(AMiniRgrAttackState::Mode mode);
    void GetTargetPos(Toshi::TVector3& position);
    bool IsCameraMoveRunning() const;

protected:
    virtual void ClearState_UserDriveVehicle();

public:
    virtual void OnDeactivate();

public:
    AUnitHelicopterCommon* GetCopter() const;
};

#endif
