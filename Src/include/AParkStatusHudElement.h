// AParkStatusHudElement (SimJP.exe): the park status part of the HUD.
#ifndef APARKSTATUSHUDELEMENT_H
#define APARKSTATUSHUDELEMENT_H
#include "AHudElement.h"
#include "AParkManager.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AParkStatusHudElement : public AWidgetHudElement
{
    TOSHI_DECLARE_CLASS(AParkStatusHudElement)

public:
    virtual ~AParkStatusHudElement();

public:
    AParkStatusHudElement();

protected:
    virtual void Imp_UpdateAesthetics(float deltaTime);
    virtual void Imp_Update(float deltaTime);

public:
    /* 0x1C */ Toshi::TGUIWidget* m_pStatusIcon;                    // name: string "StatusIcon"
    /* 0x20 */ Toshi::TGUITextureSection* m_apStateIcons[5];   // name: caller (OnStateChange)
    /* 0x34 */ Toshi::TListener<AParkStatusHudElement, AParkManager, AParkManager::ParkStateEvent> m_oStateChangeListener;
    Toshi::TListener<AParkStatusHudElement, AParkManager, AParkManager::ParkStateEvent>& GetStateChangeListener();

public:
    virtual void SetHudVisibility(AGUIGameHUD::HUDComponents);

public:
    static bool __stdcall OnStateChange(AParkStatusHudElement* element, AParkManager* parkManager, AParkManager::ParkStateEvent* event);

public:
    virtual bool Init();
};

#endif
