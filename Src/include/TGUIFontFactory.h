// Toshi::TGUIFontFactory (TGuiInterface.dll): abstract factory that creates the fonts the GUI draws text with.
// The 3 pure virtual slots (vtable slots 3-5) have no recovered name or signature yet;
// the renderer's implementation overrides them.
#ifndef TGUIFONTFACTORY_H
#define TGUIFONTFACTORY_H
#include "TGUIAPI.h"
#include "TObject.h"

namespace Toshi {

class TPCString;

class TGUI_API TGUIFontFactory : public TObject
{
public:
    TGUIFontFactory();
    virtual ~TGUIFontFactory();

    virtual TClass& GetClass() const;
    // Slots 3-5: names and signatures from PGUITRFontFactory's exports.
    virtual int GetFontID(const TPCString& name) = 0;               // slot 3
    virtual int FindFontID(const TPCString& name) = 0;              // slot 4
    virtual const TPCString& GetFontName(int id) const = 0;         // slot 5

    static TClass m_sClass;

private:
    static TObject* __stdcall CreateObject();
    static TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();
};

} // namespace Toshi
#endif
