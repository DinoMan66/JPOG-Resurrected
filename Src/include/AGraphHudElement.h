// AGraphHudElement (SimJP.exe): a graph on the HUD.
#ifndef AGRAPHHUDELEMENT_H
#define AGRAPHHUDELEMENT_H
#include "AHudElement.h"
#include "TObject.h"

#include "TGUIRectangle.h"
namespace Toshi { class TGUIScreen; class TGUIScreenPaintEvent; }

using Toshi::TClass;
using Toshi::TObject;

class AGraphHudElement : public AHudElement
{
    TOSHI_DECLARE_CLASS(AGraphHudElement)

public:
    AGraphHudElement();

public:
    virtual void SetSize(int width, int height);
    virtual int GetHeight() const;
    virtual void GetBBox(Toshi::TGUIRectangle& rect) const;

private:
    /* 0x14 */ int m_unk14;
    /* 0x18 */ unsigned char m_unk18[0x10];
    /* 0x28 */ int m_iWidth;
    /* 0x2C */ int m_iHeight;
    /* 0x30 */ bool m_bListening;                // name: caller (OnChangeVisibility)
    /* 0x31 */ unsigned char m_unk31[0x13];
    /* 0x44 */ int m_iPosX;
    /* 0x48 */ int m_iPosY;
    /* 0x4C */ unsigned char m_unk4C[0x10];
    /* 0x5C */ float m_fMinimum;
    /* 0x60 */ float m_fMaximum;

public:
    void SetRange(float minimum, float maximum);
    virtual void SetPosition(int x, int y);
    virtual void GetPosition(int& x, int& y) const;

public:
    virtual int GetWidth() const;

public:
    virtual void SetHudVisibility(AGUIGameHUD::HUDComponents);
    virtual bool Init();

private:
    void CreateTexture();
private:
    static Toshi::TListener<AGraphHudElement, Toshi::TGUIScreen, Toshi::TGUIScreenPaintEvent> sm_oGUIPaintListener;

protected:
    virtual void OnChangeVisibility(bool);

private:
    static bool __stdcall OnGUIPaint(AGraphHudElement *, Toshi::TGUIScreen *, Toshi::TGUIScreenPaintEvent *);
};

#endif
