// AHudElement (SimJP.exe): base classes of the elements of the heads-up display. The base classes export none of
// their functions: the class names come from the class name strings, the names of the virtual functions from the
// exported overrides (AFloatHudElement, AGraphHudElement, APopupHudElement), in vtable order.
#ifndef AHUDELEMENT_H
#define AHUDELEMENT_H
#include "TObject.h"
#include "TNodeList.h"
#include "AGUISystem.h"

namespace Toshi
{
class TGUIWidget;
class TGUIRectangle;
}

class AHudElement : public Toshi::TObject, public Toshi::TNodeList<AHudElement>::TNode
{
public:
    AHudElement();
    virtual ~AHudElement();
    virtual Toshi::TClass& GetClass() const;
    static Toshi::TClass m_sClass;

    virtual bool Init();                                                        // 3
    virtual int GetWidth() const;
    virtual int GetHeight() const;
    virtual void GetPosition(int& x, int& y) const;
    virtual void GetBBox(Toshi::TGUIRectangle& rect) const;
    virtual void SetPosition(int x, int y);                                     // 8
    virtual void SetSize(int width, int height);
    virtual void SetVisible(bool visible);                                      // name: guess, from OnChangeVisibility
    virtual void SetEnabled(bool enabled);                                      // name: guess
    virtual void SetHudVisibility(AGUIGameHUD::HUDComponents components);       // 12

    int f5ae8a0() const;                                                        // the height of the screen
    int f5ae8c0() const;                                                        // the width of the screen

protected:
    virtual void Imp_Update(float deltaTime);
    virtual void Imp_UpdateAesthetics(float deltaTime);
    virtual void OnChangeVisibility(bool visible);                              // 15

    /* 0x10 */ bool m_bVisible;     // name: guess
    /* 0x11 */ bool m_bEnabled;     // name: guess
};

// A HUD element that shows one widget
class AWidgetHudElement : public AHudElement
{
public:
    AWidgetHudElement();
    virtual ~AWidgetHudElement();
    virtual Toshi::TClass& GetClass() const;
    static Toshi::TClass m_sClass;

    virtual int GetWidth() const;
    virtual int GetHeight() const;
    virtual void GetPosition(int& x, int& y) const;
    virtual void GetBBox(Toshi::TGUIRectangle& rect) const;
    virtual void SetPosition(int x, int y);
    virtual void SetSize(int width, int height);

protected:
    virtual void OnChangeVisibility(bool visible);

public:
    virtual void vf16(bool visible);        // clears bit 0 of the widget's state unless its argument is true
    Toshi::TGUIWidget* f5ae7f0();
    void f5ae610(const Toshi::TCString& name);      // loads the widget
    void f5ae680(Toshi::TGUIWidget* widget, bool unk);  // takes a widget that exists already

protected:
    /* 0x14 */ bool m_unk14;
    /* 0x18 */ Toshi::TGUIWidget* m_pWidget;
};

// The line of help at the bottom of the screen
class AHelpMessageHudElement : public AWidgetHudElement
{
public:
    static Toshi::TClass m_sClass;

    void f5ae2d0(const Toshi::TLString& message);       // shows the message
};

// The countdown of a mission or mini game
class ATimeLeftHudElement : public AWidgetHudElement
{
public:
    ATimeLeftHudElement();
    void f5b6780(float time);
    void f5b6a50(int unk);                              // sets m_unk1C
    virtual ~ATimeLeftHudElement()
    {
    }
    virtual Toshi::TClass& GetClass() const;
    static Toshi::TClass m_sClass;

    virtual bool Init();
    virtual void SetHudVisibility(AGUIGameHUD::HUDComponents components);

private:
    /* 0x1C */ int m_unk1C;
    /* 0x20 */ Toshi::TGUIWidget* m_pTimeLabel;     // name: guess
    /* 0x24 */ int m_unk24;
};

#endif
