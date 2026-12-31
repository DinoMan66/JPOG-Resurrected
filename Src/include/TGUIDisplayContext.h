// Toshi::TGUIDisplayContext (TGuiInterface.dll): abstract drawing interface for the GUI. A renderer
// (PGUITRDisplayContext in PGUIRenderer.dll) implements the pure virtual slots; this class keeps the
// clip rectangle stack and the animation clock and forwards the convenience Draw* calls to them.
// Slots 7-22 are pure virtuals the renderer overrides (PushScale, PopTransform, PushModulateColour, ...,
// DrawLabel); their signatures are not recovered yet, so they stay placeholders.
#ifndef TGUIDISPLAYCONTEXT_H
#define TGUIDISPLAYCONTEXT_H
#include "TGUIAPI.h"
#include "TObject.h"
#include "TGUIAlignment.h"
#include "TGUIColour.h"
#include "TGUIRectangle.h"

namespace Toshi {

class TGUIFormattedText;
class TGUITextureSection;
class TGUIFont;
class TWString;
class TLString;

class TGUI_API TGUIDisplayContext : public TObject
{
public:
    enum { MAX_CLIPS = 32 };

    TGUIDisplayContext();
    virtual ~TGUIDisplayContext();

    virtual TClass& GetClass() const;                                                           // slot 0
    virtual void PushClip(int x, int y, int width, int height);                                 // slot 3
    virtual void PopClip();                                                                     // slot 4
    virtual void PushRotation(float angle);                                                     // slot 6
    virtual void PushRotation(float angle, int centreX, int centreY) = 0;                       // slot 5 (overloads are laid out in reverse declaration order)
    // Slots 7-22: names and signatures from PGUITRDisplayContext's exports, in its vtable's order.
    virtual void PushScale(float scaleX, float scaleY) = 0;                                     // slot 7
    virtual void PopTransform() = 0;                                                            // slot 8
    virtual void PushModulateColour(const TGUIColour& colour) = 0;                              // slot 9
    virtual void PopModulateColour() = 0;                                                       // slot 10
    virtual void PushAdditiveColour(const TGUIColour& colour) = 0;                              // slot 11
    virtual void PopAdditiveColour() = 0;                                                       // slot 12
    virtual void BeginScene() = 0;                                                              // slot 13
    virtual void EndScene() = 0;                                                                // slot 14
    virtual void BeginPostpone() = 0;                                                           // slot 15
    virtual void EndPostpone() = 0;                                                             // slot 16
    virtual void DrawPostpone() = 0;                                                            // slot 17
    virtual void DrawLine(int x1, int y1, int x2, int y2, const TGUIColour& colour) = 0;        // slot 18
    virtual void DrawTexturePie(const TGUITextureSection* section, const TGUIColour& colour,
                                int x, int y, float startAngle, float endAngle) = 0;            // slot 19
    // The three DrawLabel overloads take slots 22, 21, 20 (reverse declaration order).
    virtual void DrawLabel(const TGUIRectangle* rect, const TGUIFont* font, const TGUIColour& colour,
                           const TWString& text, bool wrap) = 0;                                // slot 22
    virtual void DrawLabel(const TGUIRectangle* rect, const TGUIFont* font, const TGUIColour& colour,
                           const TLString& text) = 0;                                           // slot 21
    virtual void DrawLabel(const TGUIRectangle* rect, const TGUIFont* font, const TGUIColour& colour,
                           const TLString& text, const TGUIRectangle* clip) = 0;                // slot 20
    virtual void DrawFormattedText(TGUIFormattedText& text, int x, int y, int width, int height);  // slot 23
    virtual void Imp_DrawTextureSection(const TGUITextureSection* section, const TGUIColour& colour,
                                        int x, int y, int width, int height,
                                        TGUIAlignment horizontal, TGUIAlignment vertical) = 0;   // slot 24
    virtual void Imp_DrawFilledRectangle(int left, int top, int right, int bottom,
                                         const TGUIColour& colour) = 0;                            // slot 25
    virtual void Imp_DrawOutlineRectangle(int left, int top, int right, int bottom,
                                          const TGUIColour& colour) = 0;                           // slot 26

    void DrawOutlineRectangle(const TGUIRectangle& rect, const TGUIColour& colour);
    void DrawOutlineRectangle(int x, int y, int width, int height, const TGUIColour& colour);
    void DrawFilledRectangle(const TGUIRectangle& rect, const TGUIColour& colour);
    void DrawFilledRectangle(int x, int y, int width, int height, const TGUIColour& colour);
    void DrawTextureSection(const TGUITextureSection* section, const TGUIColour& colour,
                            const TGUIRectangle* rect, TGUIAlignment horizontal, TGUIAlignment vertical);
    void DrawTextureSection(const TGUITextureSection* section, const TGUIColour& colour,
                            int x, int y, int width, int height,
                            TGUIAlignment horizontal, TGUIAlignment vertical);

// The components' Paint reads the member directly, and so does every other DLL: only TGuiInterface has the symbol.
#if defined(TGUICOMPONENT_FUNCTIONS_INLINED) || !defined(TGUIINTERFACE_EXPORTS)
    float GetCurrentTime() const { return m_fCurrentTime; }
#else
    float GetCurrentTime() const;
#endif
    void SetCurrentTime(float time);
    void SetTimeOffset(float offset) { m_fCurrentTime = m_fBaseTime + offset; }

    static TClass m_sClass;

protected:
    // name: guess (PGUITRDisplayContext::DrawLine has it inlined)
    const TGUIRectangle& GetCurrentClip() const { return m_aClip[m_iClipDepth]; }

private:
    static TObject* __stdcall CreateObject();
    static TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

    int m_iClipDepth;                       // +0x004 index of the current clip in m_aClip
    TGUIRectangle m_aClip[MAX_CLIPS];       // +0x008
    float m_fBaseTime;                      // +0x208
    float m_fCurrentTime;                   // +0x20C base time plus the offset
};

} // namespace Toshi
#endif
