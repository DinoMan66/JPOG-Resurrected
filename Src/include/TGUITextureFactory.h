// Toshi::TGUITextureFactory (TGuiInterface.dll): abstract factory that creates the textures the GUI draws with.
// The 9 pure virtual slots (vtable slots 3-11) have no recovered name or signature yet;
// the renderer's implementation overrides them.
#ifndef TGUITEXTUREFACTORY_H
#define TGUITEXTUREFACTORY_H
#include "TGUIAPI.h"
#include "TObject.h"
#include "TPString.h"

namespace Toshi {

class TGUI_API TGUITextureFactory : public TObject
{
public:
    enum TextureFlag { };

    TGUITextureFactory();
    virtual ~TGUITextureFactory();

    virtual TClass& GetClass() const;
    // Slot names and signatures from the overrides in PGUIRenderer.dll's PGUITRTextureFactory
    virtual short GetTextureID(const TPCString& name) = 0;     // looked up by TGUIInterface::FindTexture
    virtual short FindTextureID(const TPCString& name) = 0;     // signature from PGUITRTextureFactory's export
    virtual const TPCString& GetTextureName(short id) const = 0;
    virtual short GetTextureWidth(short id) const = 0;
    virtual short GetTextureHeight(short id) const = 0;
    virtual bool GetTextureFlag(short id, TextureFlag flag) const = 0;
    virtual void SetTextureFlag(short id, TextureFlag flag, bool enable) = 0;
    virtual short GetFirstTextureID() const = 0;
    virtual short GetNextTextureID(short id) const = 0;

    static TClass m_sClass;

private:
    static TObject* __stdcall CreateObject();
    static TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();
};

} // namespace Toshi
#endif
