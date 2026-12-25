// AJeepsLeftHUDElement (SimJP.exe): the count of remaining jeeps on the HUD.
#ifndef AJEEPSLEFTHUDELEMENT_H
#define AJEEPSLEFTHUDELEMENT_H
#include "AHudElement.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AJeepsLeftHUDElement : public AWidgetHudElement
{
    TOSHI_DECLARE_CLASS(AJeepsLeftHUDElement)

public:
    virtual ~AJeepsLeftHUDElement();

public:
    AJeepsLeftHUDElement();

public:
    void SetMaxJeeps(int count);
    void SetJeepsRemaining(int count);

private:
    
    /* 0x1C */ int m_iJeepsRemaining;
    /* 0x20 */ int m_iMaxJeeps;
    /* 0x24 */ bool m_bDirty;

private:
    /* 0x28 */ Toshi::TGUIWidget* m_apEmptyIcons[5];     // name: string "Empty%d" (Init)
    /* 0x3C */ Toshi::TGUIWidget* m_apJeepIcons[5];      // name: string "Full%d" (Init)

public:
    virtual bool Init();
    virtual void SetHudVisibility(AGUIGameHUD::HUDComponents);

protected:
    virtual void Imp_UpdateAesthetics(float deltaTime);
};

#endif
