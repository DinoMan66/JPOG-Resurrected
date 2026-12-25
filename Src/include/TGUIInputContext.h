// Toshi::TGUIInputContext (TGuiInterface.dll): maps input events to GUI actions for one screen. Only SetScreen is written so far.
#ifndef TGUIINPUTCONTEXT_H
#define TGUIINPUTCONTEXT_H
#include "TGUIAPI.h"
#include "TObject.h"
#include "TArray.h"
#include "TMap.h"
#include "TNodeList.h"
#include "TInputInterface.h"

namespace Toshi {

class TGUIScreen;
class TLString;
class TGUIWidget;
class TGUIWidgetAction;

class TGUI_API TGUIInputContext : public TObject
{
public:
    // A command that the context offers, shown by the status display.
    // Not a TObject: its destructor is the first virtual function.
    struct ContextCommandInfo : public TNodeList<ContextCommandInfo>::TNode
    {
        ContextCommandInfo(int command) : m_iCommand(command) {}
        virtual ~ContextCommandInfo();

        /* 0x10 */ int m_iCommand;          // name: caller (RemoveContextCommand)
    };

    virtual TClass& GetClass() const;      // slot 0
    static TClass m_sClass;

private:
    static TObject* __stdcall CreateObject();
    static TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    void SetScreen(TGUIScreen* screen);
    void AddContextCommand(int command);
    void RemoveContextCommand(int command);
    bool IsInput(int doodad, int command);
    int GetNextInputMapping(const TInputInterface::InputEvent* event, TArray< TMap_TPair<int, int, TComparator<int> > >::Iterator& it);
    TArray< TMap_TPair<int, int, TComparator<int> > >::Iterator FindInputMapping(const TInputInterface::InputEvent* event);
    void AddInputMapping(int command, int doodad);
    virtual void UpdateStatusDisplay();
    virtual void FireWidgetAction(TGUIWidget* widget, TGUIWidgetAction* action);

    TGUIInputContext();
    virtual ~TGUIInputContext();

protected:
    virtual void SetContextCommand(ContextCommandInfo& info, int command, const TLString& text) = 0;

protected:
    TGUIScreen* m_pScreen;                                              // +0x04
    TNodeList<ContextCommandInfo> m_oContextCommands;                   // +0x08  name: guess (ContextCommandInfo)
    TMap<int, int, TComparator<int> > m_oInputMap;      // +0x18  name: guess (FindInputMapping)
};

} // namespace Toshi
#endif
