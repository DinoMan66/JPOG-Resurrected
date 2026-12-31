// Toshi::TGUIWidgetAction (TGuiInterface.dll): a command a widget can trigger (a button press, a menu entry).
// It carries the command and doodad ids, a label and an enabled flag, and throws an event to its listeners
// when the widget fires it. Only the accessors are written so far.
#ifndef TGUIWIDGETACTION_H
#define TGUIWIDGETACTION_H
#include "TGUIAPI.h"
#include "TFreeList.h"
#include "TLString.h"
#include "TObject.h"
#include "TDList.h"
#include <stddef.h>


namespace Toshi {

class TGUIWidget;


// The first eight bytes are the action's link in its widget's action list (TGUIWidget::GetActionList).
class TGUI_API TGUIWidgetAction : public TDList<TGUIWidgetAction, 0>::TNode
{
public:
    // The bodies below are inline in the original: TGUIWidget::AddAction and OnButtonPress have them expanded
    TGUIWidgetAction(int doodadID, const TLString& label, int commandID, bool enabled)
        : m_oEmitter(this), m_iDoodadID(doodadID), m_oLabel(label), m_iCommandID(commandID), m_bEnabled(enabled)
    {
    }

    struct Event;

    bool IsEnabled() const { return m_bEnabled; }
#ifdef TGUIINTERFACE_EXPORTS
    void SetEnabled(bool enabled);
#else
    // inline here: SimJP writes the member and does not import the function
    void SetEnabled(bool enabled) { m_bEnabled = enabled; }
#endif
    int GetCommandID() const { return m_iCommandID; }
    int GetDoodadID() const { return m_iDoodadID; }
    void Throw(TGUIWidget* widget)
    {
        TGUIWidget* event = widget;
        m_oEmitter.Throw(event);
    }
    void SetLabel(const TLString& label) { m_oLabel = label; }
    TLString GetLabel() const { return m_oLabel; }

    // actions live in their own free list
#ifdef TGUIINTERFACE_EXPORTS
    static TFreeList& GetFreeList();
#else
    static TFreeList& GetFreeList() { return ms_oFreelist; }
#endif
    static void operator delete(void* p) { ms_oFreelist.Delete(p); }
    static void* operator new(size_t size, void* p);
    static void* operator new(size_t size) { return ms_oFreelist.New(size); }
    static void* operator new(size_t size, char* file, int line);

private:
    static TFreeList ms_oFreelist;

    TEmitter<TGUIWidgetAction, TGUIWidget*> m_oEmitter; // +0x08 the event is the widget that fired the action
    int m_iDoodadID;                                    // +0x14
    TLString m_oLabel;                                  // +0x18
    int m_iCommandID;                                   // +0x1C
    bool m_bEnabled;                                    // +0x20
};

} // namespace Toshi
#endif
