// The HUD messages that pop up (SimJP.exe).
#ifndef APOPUPHUDCLASSES_H
#define APOPUPHUDCLASSES_H
#include "AParkInfo.h"
#include "ASoundManager.h"
#include "AHudElement.h"
#include "TObject.h"

namespace Toshi
{
class TGUIWidgetPaintEvent;
}

class ASaveData;
class AActiveUnit;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class APopupHudElement : public AWidgetHudElement
{
    TOSHI_DECLARE_CLASS(APopupHudElement)

public:
    APopupHudElement();
    APopupHudElement(const char* widgetName, ASound::SFXID sound);
    virtual ~APopupHudElement();
    virtual bool Init();
    virtual void SetHudVisibility(AGUIGameHUD::HUDComponents components);
    virtual void Trigger() = 0;
    virtual void ForceStopTrigger();

protected:
    virtual void Imp_Update(float deltaTime);
    virtual void OnTrigger(float duration);
    virtual void OnEndTrigger();

    bool SetDefaultPopupFace(const Toshi::TPCString& section);
    bool SetDefaultPopupLabel(int label);

    /* 0x1C */ const char* m_szWidgetName;      // name: guess (Init loads the widget with it)
    /* 0x20 */ int m_iSound;                    // name: caller (OnTrigger); -1 for none
    /* 0x24 */ float m_fTimeLeft;               // name: caller (Imp_Update)
};

class ADinoRampageHudElement : public APopupHudElement
{
    TOSHI_DECLARE_CLASS(ADinoRampageHudElement)

public:
    ADinoRampageHudElement();
    virtual ~ADinoRampageHudElement();
    virtual bool Init();
    virtual void Trigger();
};

class AFatalityHudElement : public APopupHudElement
{
    TOSHI_DECLARE_CLASS(AFatalityHudElement)

public:
    virtual void Trigger();

protected:
    void AddFatalityData(int deaths, int moneyCost);

public:
    virtual bool Init();

private:
    /* 0x28 */ Toshi::TGUIWidget* m_pMoneyLabel;         // names: string ("Money", "Count")
    /* 0x2C */ Toshi::TGUIWidget* m_pCountLabel;
    /* 0x30 */ int m_iMoneyCost;            // names: caller (AddFatalityData shows them in the two labels)
    /* 0x34 */ int m_iDeaths;
    /* 0x38 */ Toshi::TListener<AFatalityHudElement, AParkInfo, AParkInfo::HumanFatalityEvent> m_oFatalityListener;

public:
    AFatalityHudElement();
    virtual ~AFatalityHudElement();
    Toshi::TListener<AFatalityHudElement, AParkInfo, AParkInfo::HumanFatalityEvent>& GetFatalityListener();

private:
public:
    static bool __stdcall OnHumanFatality(AFatalityHudElement* element, AParkInfo* parkInfo, AParkInfo::HumanFatalityEvent* event);
private:

protected:
    virtual void OnEndTrigger();
};

class AFenceBreakHudElement : public APopupHudElement
{
    TOSHI_DECLARE_CLASS(AFenceBreakHudElement)

public:
    AFenceBreakHudElement();

private:
    

public:
    virtual ~AFenceBreakHudElement();
    virtual bool Init();
    virtual void Trigger();
};

class ATornadoHudElement : public APopupHudElement
{
    TOSHI_DECLARE_CLASS(ATornadoHudElement)

public:
    ATornadoHudElement();
    virtual ~ATornadoHudElement();
    virtual bool Init();
    virtual void Trigger();
};

class __declspec(dllexport) AWeatherHudElement : public AWidgetHudElement
{
    TOSHI_DECLARE_CLASS(AWeatherHudElement)

public:
    virtual ~AWeatherHudElement();

public:
    AWeatherHudElement();

private:
    /* 0x1C */ int m_unk1C;
    /* 0x20 */ int m_aiUnk20[5];
    /* 0x34 */ Toshi::TGUIWidget* m_pForecast;             // name: string "Forecast"
    /* 0x38 */ Toshi::TListener<AWeatherHudElement, Toshi::TGUIWidget, Toshi::TGUIWidgetPaintEvent> m_oPaintListener;

protected:
    static bool __stdcall OnPaint(AWeatherHudElement* element, Toshi::TGUIWidget* widget, Toshi::TGUIWidgetPaintEvent* event);

public:
    virtual void SetHudVisibility(AGUIGameHUD::HUDComponents components);

public:
    virtual bool Init();
};

#endif
