// AFloatHudElement (SimJP.exe): a floating element of the heads-up display.
#ifndef AFLOATHUDELEMENT_H
#define AFLOATHUDELEMENT_H
#include "AHudElement.h"
#include "TLString.h"
#include "TArray.h"
#include "TObject.h"
#include "TGUIColour.h"
#include "TNodeList.h"
#include "TVector.h"

namespace Toshi
{
class TGUIFont;
class TGUITextureSection;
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
    /* 0x08 */ Toshi::TGUIColour m_oColour;
    /* 0x0C */ Toshi::TLString m_oText;
    /* 0x10 */ short m_sX;                                     // names: caller (GUIPaintHandler draws the text there)
    /* 0x12 */ short m_sY;
    /* 0x14 */ float m_fDistanceSq;                            // from the camera; the far ones are drawn first
};

// A float that stays in the park for a time
class ATimedFloat : public AFloat, public Toshi::TNodeList<ATimedFloat>::TNode      // name: function (AddTimedFloat)
{
public:
    /* 0x24 */ Toshi::TVector3 m_oPosition;
    /* 0x30 */ float m_fTime;                                  // what is left of it
    /* 0x34 */ float m_fSpeed;                                 // upwards
};

class AFloatHudElement : public AHudElement
{
    TOSHI_DECLARE_CLASS(AFloatHudElement)

public:
    enum { MAX_FLOATS = 64 };

    AFloatHudElement();
    virtual ~AFloatHudElement();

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
    /* 0x014 */ Toshi::TGUIFont* m_pFont;
    /* 0x018 */ AFloat m_aFloats[MAX_FLOATS];                   // the floats of one frame
    /* 0x618 */ Toshi::TArray<AFloat*> m_oSortedFloats;
    /* 0x628 */ int m_iNumFloats;
    /* 0x62C */ Toshi::TNodeList<ATimedFloat> m_oTimedFloats;
    /* 0x63C */ Toshi::TNodeList<ATimedFloat> m_oFreeTimedFloats;
    /* 0x64C */ Toshi::TArray<ATimedFloat*> m_oSortedTimedFloats;
    /* 0x65C */ int m_iNumSortedTimedFloats;
    /* 0x660 */ Toshi::TListener<AFloatHudElement, Toshi::TGUIScreen, Toshi::TGUIScreenPaintEvent> m_oPaintListener;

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
    bool AddTimedFloat(const Toshi::TLString& text, const Toshi::TGUIColour& colour, const Toshi::TVector3& position, float time, float speed);
    void AddFloat(const Toshi::TLString& text, const Toshi::TGUIColour& colour, const Toshi::TVector3& position);
    void AddFloat(Toshi::TGUITextureSection* icon, Toshi::TGUITextureSection* secondIcon, const Toshi::TGUIColour& colour, const Toshi::TVector3& position);

private:
    void SortTimedFloats();
    AFloat* AddFloat(const Toshi::TGUIColour& colour, const Toshi::TVector3& position);
};

#endif
