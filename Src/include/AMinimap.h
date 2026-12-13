// AMinimap (SimJP.exe): the small map in the corner of the screen.
#ifndef AMINIMAP_H
#define AMINIMAP_H
#include "TObject.h"

namespace Toshi
{
class TWString;
}

#include "TGUIRectangle.h"

using Toshi::TClass;
using Toshi::TObject;

class AMinimap : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AMinimap)

public:
    virtual void SetSize(int width, int height);
    virtual int GetHeight() const;
    void AddSaveIcon(const Toshi::TWString& name, int x, int y, bool visible);

private:
    /* 0x04 */ unsigned char m_unk04[0x22];
    /* 0x26 */ unsigned short m_usWidth;
    /* 0x28 */ unsigned short m_usHeight;
    /* 0x2A */ unsigned char m_unk2A[0x10];
    /* 0x3A */ unsigned short m_sPosX;
    /* 0x3C */ unsigned short m_sPosY;

public:
    virtual void GetBBox(Toshi::TGUIRectangle& rect) const;
    virtual void SetPosition(int x, int y);
    virtual void GetPosition(int& x, int& y) const;

public:
    virtual int GetWidth() const;
};

#endif
