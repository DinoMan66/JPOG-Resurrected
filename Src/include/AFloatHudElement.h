// AFloatHudElement (SimJP.exe): a floating element of the heads-up display.
#ifndef AFLOATHUDELEMENT_H
#define AFLOATHUDELEMENT_H
#include "AHudElement.h"
#include "TLString.h"

namespace Toshi
{
class TGUIColour;
class TGUITextureSection;
class TVector3;
}
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

// A text or a pair of icons that floats up from a place in the park.
class AFloat
{
public:
    /* 0x00 */ Toshi::TGUITextureSection* m_pIcon;             // names: caller (AddFloat)
    /* 0x04 */ Toshi::TGUITextureSection* m_pSecondIcon;
    /* 0x08 */ int m_unk08;
    /* 0x0C */ Toshi::TLString m_oText;
};

class AFloatHudElement : public AHudElement
{
    TOSHI_DECLARE_CLASS(AFloatHudElement)

public:
    AFloatHudElement();

public:
    virtual void SetSize(int width, int height);
    virtual void SetPosition(int x, int y);

protected:
    virtual void OnChangeVisibility(bool visible);
    virtual void Imp_UpdateAesthetics(float deltaTime);
    virtual void Imp_Update(float deltaTime);

public:
    virtual void GetPosition(int& x, int& y) const;

private:
    /* 0x14 */ int m_unk14;
    /* 0x18 */ unsigned char m_unk18[0x65C]; // not recovered yet

public:
    virtual void SetHudVisibility(AGUIGameHUD::HUDComponents);

private:
    bool GUIPaintHandler(Toshi::TGUIScreen* screen);
    static bool __stdcall OnGUIPaint(AFloatHudElement* element, Toshi::TGUIScreen* screen, Toshi::TGUIScreenPaintEvent* event);

public:
    virtual int GetHeight() const;

public:
    virtual void GetBBox(Toshi::TGUIRectangle& rect) const;

public:
    virtual int GetWidth() const;

public:
    void AddFloat(const Toshi::TLString& text, const Toshi::TGUIColour& colour, const Toshi::TVector3& position);
    void AddFloat(Toshi::TGUITextureSection* icon, Toshi::TGUITextureSection* secondIcon, const Toshi::TGUIColour& colour, const Toshi::TVector3& position);

private:
    AFloat* AddFloat(const Toshi::TGUIColour& colour, const Toshi::TVector3& position);
};

#endif
