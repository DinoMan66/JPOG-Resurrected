// APriceTagHudElement (SimJP.exe): the price tag shown on the HUD.
#ifndef APRICETAGHUDELEMENT_H
#define APRICETAGHUDELEMENT_H
#include "APlayerInfo.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class APriceTagHudElement : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(APriceTagHudElement)

protected:
    virtual void Imp_UpdateAesthetics(float deltaTime);
    virtual void Imp_Update(float deltaTime);

public:
    /* 0x04 */ unsigned char m_unk04[0x24];
    /* 0x28 */ Toshi::TListener<APriceTagHudElement, APlayerInfo, APlayerInfo::MoneyPreviewEvent> m_oMoneyPreviewListener;
    Toshi::TListener<APriceTagHudElement, APlayerInfo, APlayerInfo::MoneyPreviewEvent>& GetMoneyPreviewListener();
};

#endif
