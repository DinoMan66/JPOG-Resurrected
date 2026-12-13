// AMiniSafariState (SimJP.exe): the safari mini game.
#ifndef AMINISAFARISTATE_H
#define AMINISAFARISTATE_H
#include "AMiniGameState.h"
#include "TObject.h"

class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class AMiniSafariState : public AMiniGameState
{
    TOSHI_DECLARE_CLASS(AMiniSafariState)

protected:
    virtual bool IsValidTarget(AUnit* unit) const;

private:
    bool IsFlagged(const unsigned short& flag);
    void SetFlag(const unsigned short& flag, bool enable);

private:
    /* 0x780 */ unsigned char m_unk780[0x18];
    /* 0x798 */ unsigned short m_usFlags;

public:
    virtual void OnDeactivate();

private:
    virtual void ClearState_TakePhoto();
    virtual void ClearState_UserDriveVehicle();
    void f554e70();
};

#endif
