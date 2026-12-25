// Toshi::TGUISoundFactory (TGuiInterface.dll): abstract factory that creates the sounds the GUI plays.
// The names of the pure virtual slots 3-5 come from the exported overrides of AGUITempSoundFactory (SimJP.exe).
#ifndef TGUISOUNDFACTORY_H
#define TGUISOUNDFACTORY_H
#include "TGUIAPI.h"
#include "TObject.h"

class PPropertyName;

namespace Toshi {

class TGUI_API TGUISoundFactory : public TObject
{
public:
    TGUISoundFactory();
    virtual ~TGUISoundFactory();

    virtual TClass& GetClass() const;
    virtual short GetSoundID(const PPropertyName& name) = 0;
    virtual short FindSoundID(const PPropertyName& name) = 0;
    virtual PPropertyName GetSoundName(short id) const = 0;

    static TClass m_sClass;

private:
    static TObject* __stdcall CreateObject();
    static TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();
};

} // namespace Toshi
#endif
