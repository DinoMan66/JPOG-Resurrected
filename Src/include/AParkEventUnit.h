// AParkEventUnit (SimJP.exe): a park event about one unit.
#ifndef APARKEVENTUNIT_H
#define APARKEVENTUNIT_H
#include "TObject.h"
#include "TManagedPtr.h"
#include "AUnit.h"
#include "AParkEventLocation.h"

using Toshi::TClass;
using Toshi::TObject;

class AParkEventUnit : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AParkEventUnit)

public:
    const Toshi::TManagedPtr<AUnitProxy>& GetUnit() const;
    virtual bool CanDoAction(AParkEvent::ActionType& type);

private:
    /* 0x04 */ unsigned char m_unk04[0x24];
    /* 0x28 */ AParkEvent::ActionType m_eActionType;
    /* 0x2C */ unsigned char m_unk2C[0x4];
    /* 0x30 */ Toshi::TManagedPtr<AUnitProxy> m_oUnit;
};

#endif
