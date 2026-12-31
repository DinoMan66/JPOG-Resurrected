// AMinimap (SimJP.exe): the small map in the corner of the screen.
#ifndef AMINIMAP_H
#define AMINIMAP_H
#include "AHudElement.h"
#include "TObject.h"

namespace Toshi
{
class TTextureResource;
class TWString;
}

#include "TGUIRectangle.h"
namespace Toshi { class TGUIScreen; class TGUIScreenPaintEvent; }

using Toshi::TClass;
using Toshi::TObject;

class AMinimap : public AHudElement
{
    TOSHI_DECLARE_CLASS(AMinimap)

public:
    AMinimap();
    virtual ~AMinimap();
    void Refresh(unsigned int startX, unsigned int startZ, unsigned int endX, unsigned int endZ);

public:
    virtual void SetSize(int width, int height);
    virtual int GetHeight() const;
    void AddSaveIcon(const Toshi::TWString& name, int x, int y, bool visible);

private:
    /* 0x14 */ unsigned short* m_pusPixels;     // name: caller (Refresh makes the texture from it)
    /* 0x18 */ Toshi::TTextureResource* m_pTexture;    // name: caller (Refresh)
    /* 0x1C */ int m_unk1C;
    /* 0x20 */ Toshi::TGUITextureSection* m_unk20;
    /* 0x24 */ short m_sTexture;                 // name: caller (~AMinimap)
    /* 0x26 */ unsigned short m_usWidth;
    /* 0x28 */ unsigned short m_usHeight;
    /* 0x2A */ unsigned short m_usShift;           // name: caller (Refresh: the size of a pixel in the terrain)
    /* 0x2C */ bool m_bListening;                // name: caller (OnChangeVisibility)
    /* 0x2D */ unsigned char m_unk2D[0x3];
    /* 0x30 */ Toshi::TGUITextureSection* m_pPositionTexture;    // name: string "minimap_pos" (Init)
    /* 0x34 */ unsigned short m_usWaterColour;       // names: caller (Refresh)
    /* 0x36 */ unsigned short m_usLandColour;
    /* 0x38 */ unsigned short m_usCoastColour;
    /* 0x3A */ unsigned short m_sPosX;
    /* 0x3C */ unsigned short m_sPosY;

public:
    virtual void GetBBox(Toshi::TGUIRectangle& rect) const;
    virtual void SetPosition(int x, int y);
    virtual void GetPosition(int& x, int& y) const;

public:
    virtual int GetWidth() const;

public:
    virtual void SetHudVisibility(AGUIGameHUD::HUDComponents);
private:
    static Toshi::TListener<AMinimap, Toshi::TGUIScreen, Toshi::TGUIScreenPaintEvent> sm_oGUIPaintListener;

protected:
    virtual void OnChangeVisibility(bool);

private:
    static bool __stdcall OnGUIPaint(AMinimap *, Toshi::TGUIScreen *, Toshi::TGUIScreenPaintEvent *);

public:
    virtual bool Init();

private:
    void CreateTexture();
};

#endif
