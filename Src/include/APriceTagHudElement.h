// APriceTagHudElement (SimJP.exe): the price tag shown on the HUD.
#ifndef APRICETAGHUDELEMENT_H
#define APRICETAGHUDELEMENT_H
#include "AHudElement.h"
#include "APlayerInfo.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class APriceTagHudElement : public AWidgetHudElement
{
    TOSHI_DECLARE_CLASS(APriceTagHudElement)

public:
    virtual ~APriceTagHudElement();

public:
    APriceTagHudElement();

protected:
    virtual void Imp_UpdateAesthetics(float deltaTime);
    virtual void Imp_Update(float deltaTime);

public:
    /* 0x1C */ Toshi::TGUIWidget* m_pPriceLabel;            // name: string "PriceTagLabel"
    /* 0x20 */ Toshi::TGUIWidget* m_pDescription;           // name: string "PriceTagDescription"
    /* 0x24 */ float m_unk24;
    /* 0x28 */ Toshi::TListener<APriceTagHudElement, APlayerInfo, APlayerInfo::MoneyPreviewEvent> m_oMoneyPreviewListener;
    Toshi::TListener<APriceTagHudElement, APlayerInfo, APlayerInfo::MoneyPreviewEvent>& GetMoneyPreviewListener();

public:
    virtual void SetHudVisibility(AGUIGameHUD::HUDComponents);

protected:
public:
    static bool __stdcall OnMoneyPreview(APriceTagHudElement* element, APlayerInfo* playerInfo, APlayerInfo::MoneyPreviewEvent* event);
protected:
    void SetPriceTagText(unsigned int price, const Toshi::TLString& description);

public:
    virtual bool Init();
};

#endif
