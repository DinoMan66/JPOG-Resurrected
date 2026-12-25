// Toshi::TGUIActionMap (TGuiInterface.dll): maps input doodads to GUI action bits and holds a label for
// each of the 32 actions. A TGUIInterface keeps one at +0x84 (GetActionMap); CreateObject allocates 0x94 bytes.
#ifndef TGUIACTIONMAP_H
#define TGUIACTIONMAP_H
#include "TGUIAPI.h"
#include "TArray.h"
#include "TLString.h"
#include "TObject.h"
#include "TMap.h"

namespace Toshi {

class TGUI_API TGUIActionMap : public TObject
{
public:
    TGUIActionMap();
    virtual ~TGUIActionMap();
    virtual TClass& GetClass() const;

    static TClass m_sClass;

    void Create();
    void AddActionMapping(int doodad, unsigned int action);
    unsigned int TranslateDoodadToAction(int doodad);
    TLString GetActionLabel(unsigned int action);

private:
    static TObject* __stdcall CreateObject();
    static TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

    TMap<int, unsigned int, TComparator<int> > m_oMappings;     // +0x04 the actions of each doodad
    TLString m_aLabels[32];         // +0x14 one per action bit
};

} // namespace Toshi
#endif
