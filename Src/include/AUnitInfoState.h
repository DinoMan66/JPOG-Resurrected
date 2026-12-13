// AUnitInfoState (SimJP.exe): the state that shows unit information.
#ifndef AUNITINFOSTATE_H
#define AUNITINFOSTATE_H
#include "TObject.h"

namespace Toshi
{
class TInputInterface
{
public:
    enum EventType { };
};
}
class AUnitDialog;

using Toshi::TClass;
using Toshi::TObject;

class AUnitInfoState : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitInfoState)

public:
    AUnitDialog* GetActiveDialog();

protected:
    virtual bool ProcessMoreInfo(Toshi::TInputInterface::EventType type);

private:
    /* 0x04 */ unsigned char m_unk04[0x80];
    /* 0x84 */ AUnitDialog* m_pActiveDialog;
};

#endif
