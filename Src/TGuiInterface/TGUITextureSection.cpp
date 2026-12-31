// Z:\Toshi\Source\TGUI - TGUITextureSection. The original file name is not in the binary's strings.
// The default constructor and the destructor are in TGUIConstructors.cpp.
#define TGUIINTERFACE_EXPORTS
#include "TGUITextureSection.h"
#include "TNewDelete.h"

namespace Toshi {

TGUITextureSection* TGUITextureSection::Clone() const
{
    return new TGUITextureSection(*this);
}

TGUITextureSection::TGUITextureSection(const TGUITextureSection& other)
{
    Assign(other);
}

TGUITextureSection& TGUITextureSection::operator=(const TGUITextureSection& other)
{
    Assign(other);
    return *this;
}

void TGUITextureSection::Set(short texture, const TPCString& name, int x, int y, int width, int height, int rotation,
                             bool wrap, bool mirrorX, bool mirrorY)
{
    m_sTexture = texture;
    m_oName = name;
    m_usX = x;
    m_usY = y;
    m_usWidth = width;
    m_usHeight = height;
    m_ucRotation = rotation;
    m_bWrap = wrap;
    m_bMirrorX = mirrorX;
    m_bMirrorY = mirrorY;
}

void TGUITextureSection::Assign(const TGUITextureSection& other)
{
    m_sTexture = other.m_sTexture;
    m_oName = other.GetName();
    m_usX = other.GetX();
    m_usY = other.GetY();
    m_usWidth = other.GetWidth();
    m_usHeight = other.GetHeight();
    m_ucRotation = other.GetRotation();
    m_bWrap = other.GetWrap();
    m_bMirrorX = other.GetMirrorX();
    m_bMirrorY = other.GetMirrorY();
}

TClass TGUITextureSection::m_sClass("TGUITextureSection", &TObject::m_sClass, TGUITextureSection::CreateObject,
                                    TGUITextureSection::CreateObjectInPlace, TGUITextureSection::InitialiseStatic,
                                    TGUITextureSection::DeinitialiseStatic, 0x10000);

TClass& TGUITextureSection::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUITextureSection::DeinitialiseStatic()
{
}

void __stdcall TGUITextureSection::InitialiseStatic()
{
}

TObject* __stdcall TGUITextureSection::CreateObjectInPlace(void* memory)
{
    return new (memory) TGUITextureSection;
}

TObject* __stdcall TGUITextureSection::CreateObject()
{
    return new TGUITextureSection;
}

TGUITextureSection::TGUITextureSection(short texture, const TPCString& name, int x, int y, int width, int height, int rotation,
                                       bool wrap, bool mirrorX, bool mirrorY)
    : m_sTexture(texture), m_oName(name), m_usX(x), m_usY(y), m_usWidth(width), m_usHeight(height), m_ucRotation(rotation),
      m_bWrap(wrap), m_bMirrorX(mirrorX), m_bMirrorY(mirrorY)
{
}

bool TGUITextureSection::operator==(const TGUITextureSection& other)
{
    // Written as one test for all equal: the original falls through to true after the last field.
    if (m_sTexture == other.m_sTexture && m_oName == other.m_oName && m_usX == other.m_usX && m_usY == other.m_usY &&
        m_usWidth == other.m_usWidth && m_usHeight == other.m_usHeight && m_ucRotation == other.m_ucRotation &&
        m_bWrap == other.m_bWrap && m_bMirrorX == other.m_bMirrorX && m_bMirrorY == other.m_bMirrorY) {
        return true;
    }
    return false;
}

} // namespace Toshi
