// Toshi::TGUIColour - 32-bit colour, four bytes in the order alpha, red, green, blue (TGuiInterface.dll).
// The copy constructor is the compiler-generated one.
#ifndef TGUICOLOUR_H
#define TGUICOLOUR_H
#include "TGUIAPI.h"

namespace Toshi {

class TGUI_API TGUIColour
{
public:
    // tag types that select how a packed 32-bit value is laid out
    enum FormatARGB { FORMAT_ARGB };
    enum FormatABGR { FORMAT_ABGR };

    // Opaque white. Inline: nothing calls the exported copy, every user builds it in place.
    TGUIColour()
    {
        m_ucAlpha = 255;
        m_ucRed = 255;
        m_ucGreen = 255;
        m_ucBlue = 255;
    }
    TGUIColour(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
    {
        m_ucAlpha = alpha;
        m_ucRed = red;
        m_ucGreen = green;
        m_ucBlue = blue;
    }
#ifdef TGUIINTERFACE_EXPORTS
    TGUIColour(float red, float green, float blue, float alpha);            // components in 0..1
#else   // no other module imports it: SimJP has it inline (AUnitSelection::SetSelectionColour)
    TGUIColour(float red, float green, float blue, float alpha)
    {
        m_ucAlpha = static_cast<unsigned char>(255.0f * alpha);
        m_ucRed = static_cast<unsigned char>(255.0f * red);
        m_ucGreen = static_cast<unsigned char>(255.0f * green);
        m_ucBlue = static_cast<unsigned char>(255.0f * blue);
    }
#endif
    TGUIColour(unsigned int argb, FormatARGB format);
    TGUIColour(unsigned int abgr, FormatABGR format);
#ifdef TGUICOLOUR_IMPLICIT_COPY    // SimJP copies the four bytes inline
    TGUIColour(const TGUIColour& other)
    {
        m_ucAlpha = other.m_ucAlpha;
        m_ucRed = other.m_ucRed;
        m_ucGreen = other.m_ucGreen;
        m_ucBlue = other.m_ucBlue;
    }
#else
    TGUIColour(const TGUIColour& other);
#endif

    TGUIColour& operator=(const TGUIColour& other)
    {
        m_ucRed = other.m_ucRed;
        m_ucGreen = other.m_ucGreen;
        m_ucBlue = other.m_ucBlue;
        m_ucAlpha = other.m_ucAlpha;
        return *this;
    }
    bool operator==(const TGUIColour& other);
#ifdef TGUICOLOUR_COMPARE_INLINED   // TGUIElement::Serialise has both of them inlined
    bool operator!=(const TGUIColour& other)
    {
        return *(const unsigned int*)this != *(const unsigned int*)&other;
    }
    unsigned int GetARGB() const
    {
        return (m_ucAlpha << 24) | (m_ucRed << 16) | (m_ucGreen << 8) | m_ucBlue;
    }
#else
    bool operator!=(const TGUIColour& other);
    unsigned int GetARGB() const;
#endif
#ifdef TGUICOLOUR_MODULATE_INLINED  // TGUIElement::Paint has it inlined
    TGUIColour& operator*=(const TGUIColour& other)
    {
        m_ucAlpha = (other.m_ucAlpha * m_ucAlpha) >> 8;
        m_ucRed = (other.m_ucRed * m_ucRed) >> 8;
        m_ucGreen = (other.m_ucGreen * m_ucGreen) >> 8;
        m_ucBlue = (other.m_ucBlue * m_ucBlue) >> 8;
        return *this;
    }
#else
    TGUIColour& operator*=(const TGUIColour& other);                        // channel-wise modulate
#endif

    void SetAlpha(float alpha);
    void SetAlpha(unsigned char alpha) { m_ucAlpha = alpha; }      // name: guess (inlined in the components' Paint)
    void SetARGB(unsigned int argb)         // name: guess (TGUIElement::Deserialise has it inlined)
    {
        Set(argb >> 24, argb >> 16, argb >> 8, argb);
    }
    void Set(unsigned char alpha, unsigned char red, unsigned char green, unsigned char blue)     // name: guess
    {
        m_ucRed = red;
        m_ucGreen = green;
        m_ucBlue = blue;
        m_ucAlpha = alpha;
    }
    unsigned int GetABGR() const;
    unsigned int GetPlatformColour() const;
    void Get(float& alpha, float& red, float& green, float& blue) const;    // components in 0..1

    void SetRed(unsigned char red) { m_ucRed = red; }                       // names: guess (the constructor of APlayerInfo)
    void SetGreen(unsigned char green) { m_ucGreen = green; }
    void SetBlue(unsigned char blue) { m_ucBlue = blue; }

    // names: guess (PGUITRDisplayContext::PushModulateColour has them inlined)
    unsigned char GetAlpha() const { return m_ucAlpha; }
    unsigned char GetRed() const { return m_ucRed; }
    unsigned char GetGreen() const { return m_ucGreen; }
    unsigned char GetBlue() const { return m_ucBlue; }

private:
    unsigned char m_ucAlpha;    // +0x00
    unsigned char m_ucRed;      // +0x01
    unsigned char m_ucGreen;    // +0x02
    unsigned char m_ucBlue;     // +0x03
};

} // namespace Toshi
#endif
