// AParkStatusHudElement (SimJP.exe): the park status part of the HUD.
#ifndef APARKSTATUSHUDELEMENT_H
#define APARKSTATUSHUDELEMENT_H
#include "AParkManager.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AParkStatusHudElement : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AParkStatusHudElement)

protected:
    virtual void Imp_UpdateAesthetics(float deltaTime);
    virtual void Imp_Update(float deltaTime);

public:
    /* 0x04 */ unsigned char m_unk04[0x30];
    /* 0x34 */ Toshi::TListener<AParkStatusHudElement, AParkManager, AParkManager::ParkStateEvent> m_oStateChangeListener;
    Toshi::TListener<AParkStatusHudElement, AParkManager, AParkManager::ParkStateEvent>& GetStateChangeListener();
};

#endif
