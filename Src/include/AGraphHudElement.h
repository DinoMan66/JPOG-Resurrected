// AGraphHudElement (SimJP.exe): a graph on the HUD.
#ifndef AGRAPHHUDELEMENT_H
#define AGRAPHHUDELEMENT_H
#include "TObject.h"

#include "TGUIRectangle.h"

using Toshi::TClass;
using Toshi::TObject;

class AGraphHudElement : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGraphHudElement)

public:
    virtual void SetSize(int width, int height);
    virtual int GetHeight() const;
    virtual void GetBBox(Toshi::TGUIRectangle& rect) const;

private:
    /* 0x04 */ unsigned char m_unk04[0x24];
    /* 0x28 */ int m_iWidth;
    /* 0x2C */ int m_iHeight;
    /* 0x30 */ unsigned char m_unk30[0x14];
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
};

#endif
