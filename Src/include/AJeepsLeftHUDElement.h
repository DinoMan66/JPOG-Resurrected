// AJeepsLeftHUDElement (SimJP.exe): the count of remaining jeeps on the HUD.
#ifndef AJEEPSLEFTHUDELEMENT_H
#define AJEEPSLEFTHUDELEMENT_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AJeepsLeftHUDElement : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AJeepsLeftHUDElement)

public:
    void SetMaxJeeps(int count);
    void SetJeepsRemaining(int count);

private:
    /* 0x04 */ unsigned char m_unk04[0x18];
    /* 0x1C */ int m_iJeepsRemaining;
    /* 0x20 */ int m_iMaxJeeps;
    /* 0x24 */ bool m_bDirty;
};

#endif
