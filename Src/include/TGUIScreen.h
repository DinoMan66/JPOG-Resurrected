// Z:\Toshi\Source\TGUI\TGUIScreen.h - only what the widget code needs so far.
#ifndef TGUISCREEN_H
#define TGUISCREEN_H

#include "TGUIAPI.h"
#include "TGUIWindow.h"

class PGUITRViewportHandler;

namespace Toshi {

class TGUIInputContext;
class TGUIFocusChangeEvent;
class TGUIRolloverEvent;
class TGUIScreenPaintEvent;
class TGUIAudioContext;
class TGUIDisplayContext;
class TGUITextureSection;

// Receives the input events of a screen.
class TGUIInputManager
{
public:
    virtual bool DoButtonPress(TInputInterface::InputEvent* event, int doodad) = 0;
    virtual bool DoButtonRepeat(TInputInterface::InputEvent* event, int doodad) = 0;
    virtual bool DoButtonRelease(TInputInterface::InputEvent* event, int doodad) = 0;
    virtual bool DoAxisMove(TInputInterface::InputEvent* event, int doodad) = 0;
    virtual bool DoPointerMove(TInputInterface::InputEvent* event, int doodad) = 0;
    virtual void DoRolloverUpdate() = 0;
};

// The screens of an interface are kept in a list: the constructor points the list node's links at the
// screen itself (+0x94 / +0x98), not at its TGUIInputManager part, so the node is a base of its own.
class TGUI_API TGUIScreen : public TGUIWidget, public TGUIInputManager, public TNodeList<TGUIScreen>::TNode
{
public:
    bool UpdatePointerPosition(TInputInterface::InputEvent* event, int doodad);
    TGUIScreen();
protected:
    TGUIScreen(const TGUIScreen& other);
public:
    virtual ~TGUIScreen();
    virtual bool DoButtonPress(TInputInterface::InputEvent* event, int doodad);
    virtual bool DoButtonRepeat(TInputInterface::InputEvent* event, int doodad);
    virtual bool DoButtonRelease(TInputInterface::InputEvent* event, int doodad);
    virtual bool DoAxisMove(TInputInterface::InputEvent* event, int doodad);
    virtual bool DoPointerMove(TInputInterface::InputEvent* event, int doodad);
    virtual void DoRolloverUpdate();
    virtual TClass& GetClass() const;      // slot 0

private:
    static TObject* __stdcall CreateObject();
    static TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    static TClass m_sClass;

    virtual bool Deserialise(const PProperties* properties);    // slot 3
    virtual void SetInterface(TGUIInterface* gui);              // slot 9
    virtual bool Serialise(PProperties* properties);            // slot 4
    virtual TGUIWidget* AllowsFocus(TGUIWidget* from);          // slot 17
    virtual void NotifyDescendantAddition(TGUIWidget* descendant);                  // slot 18
    virtual bool OnButtonRelease(TInputInterface::InputEvent* event, int doodad);   // slot 26
    virtual void Pack();                                        // slot 33
    virtual void Layout(short width, short height);             // slot 34 (pure in TGUIWidget, not declared there yet)

    TEmitter<TGUIScreen, TGUIFocusChangeEvent>* GetFocusChangeEmitter() { return &m_oFocusChangeEmitter; }
    TEmitter<TGUIScreen, TGUIRolloverEvent>* GetRolloverEmitter() { return &m_oRolloverEmitter; }
    TEmitter<TGUIScreen, TGUIScreenPaintEvent>* GetPaintEmitter() { return &m_oPaintEmitter; }

    void ReleaseFocus(TGUIWidget* widget);
    bool MoveFocus(NeighbourDirection direction);
    bool RefreshPointerPosition(TGUIWidget* widget, int localX, int localY);
    void ChangeWidgetFocus(TGUIWidget* widget, bool force);

    int GetPointerPositionX() const { return m_iPointerX; }
    int GetPointerPositionY() const { return m_iPointerY; }
    void GetPointerPosition(int& x, int& y) const
    {
        x = m_iPointerX;
        y = m_iPointerY;
    }
    // In-class inline: AGUISystem::SetupGUIMenus writes the member in place
    void SetPointerSpeed(float speed) { m_fPointerSpeed = speed; }
    bool IsPointerVisible() const;
    void GrabFocus(TGUIWidget* widget);
    void SetPointerVisible(bool visible) { m_bPointerVisible = visible; }
    TGUIWindow* GetFocusedWindow() const { return m_pFocusedWindow; }
    TGUIWidget* GetFocusedWidget() const { return m_pFocusedWidget; }
    TGUIInputContext* GetInputContext() const { return m_pInputContext; }
    void SetInputContext(TGUIInputContext* context);
    TGUIAudioContext* GetAudioContext() const { return m_pAudioContext; }
#ifdef TGUIINTERFACE_EXPORTS
    void SetAudioContext(TGUIAudioContext* context);
#else
    // inline here: SimJP writes the member and does not import the function
    void SetAudioContext(TGUIAudioContext* context) { m_pAudioContext = context; }
#endif
    TGUIDisplayContext* GetDisplayContext() const { return m_pDisplayContext; }
#ifdef TGUIINTERFACE_EXPORTS
    void SetDisplayContext(TGUIDisplayContext* context);
#else
    void SetDisplayContext(TGUIDisplayContext* context) { m_pDisplayContext = context; }
#endif
    TGUIInputManager* GetInputManager() { return m_apInputManagers[m_iInputManagerIndex]; }
#ifdef TGUIINTERFACE_EXPORTS
    void PushInputManager(TGUIInputManager* manager);
#else
    // inline here: PGUIMenuTree::InvokeMenu has it inlined
    void PushInputManager(TGUIInputManager* manager)
    {
        m_iInputManagerIndex++;
        if (m_iInputManagerIndex < 8) {
            m_apInputManagers[m_iInputManagerIndex] = manager;
        }
    }
#endif
    // inline: PGUIMenuTree::CancelMenu has it inlined
    void PopInputManager(TGUIInputManager* manager)
    {
        int top = m_iInputManagerIndex - 1;
        if (top < 0) {
            m_iInputManagerIndex = 0;
        } else {
            m_iInputManagerIndex = top;
        }
    }
    TGUIWidget* GetFocusGrabWidget() const;
    // inline in the original: PGUIMenuTree::DoButtonPress has it expanded
    TGUIWidget* GetWidgetUnderPointer()
    {
        if (!m_unk110) {
            GetInputManager()->DoRolloverUpdate();
        }
        return m_pWidgetUnderPointer;
    }
    void InvalidateWidgetUnderPointer();
    void AllowRolloverUpdate(bool allow);
    virtual TGUIScreen* Clone() const;                          // slot 13
    bool IsPaintContinued();
    void NotifyDescendantCanFocus(TGUIWidget* widget);
    void NotifyFocusGained();
    void NotifyFocusLost();
    void GrabPointer(TGUIWidget* widget);
    void ReleasePointer(TGUIWidget* widget);
    void ContinuePaint();
    void RestartPaint();
    void SetPointerAccel(int accel, int unused, int limit);
    void SetPointerImage(TGUITextureSection* image, int hotspotX, int hotspotY);

    TGUIWidget* GetPaintWidget() const { return m_unk134; }     // name: caller (PGUITRViewportHandler::OnRenderEvent)
    static const TGUIWidgetInfo* GetStaticWidgetInfo();

protected:
    friend class ::PGUITRViewportHandler;       // PGUITRViewportHandler::OnRenderEvent paints the screen

    void Paint(TGUIWidget* from);
    static TGUIWidgetInfo* ms_widget_info;
    virtual const TArray<TGUIPropertySpec*>* GetPropertyInfoSet() const;       // slot 11
    virtual const TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;   // slot 12
    static void __stdcall pointer_out_callback(TGUIWidget* widget);
    static void __stdcall pointer_in_callback(TGUIWidget* widget);

private:
    static TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static TArray<TGUIPropertySpec*>* ms_oPropertySet;

    TEmitter<TGUIScreen, TGUIFocusChangeEvent> m_oFocusChangeEmitter;  // +0x9C
    TEmitter<TGUIScreen, TGUIRolloverEvent> m_oRolloverEmitter;        // +0xA8
    TEmitter<TGUIScreen, TGUIScreenPaintEvent> m_oPaintEmitter;        // +0xB4
    TGUIDisplayContext* m_pDisplayContext;      // +0xC0
    TGUIAudioContext* m_pAudioContext;          // +0xC4
    TGUIInputContext* m_pInputContext;          // +0xC8
    int m_iInputManagerIndex;                   // +0xCC top of the input manager stack
    TGUIInputManager* m_apInputManagers[8];     // +0xD0
    TGUIWindow* m_pFocusedWindow;               // +0xF0
    TGUIWidget* m_pFocusedWidget;               // +0xF4
    TGUIWidget* m_pPointerGrabWidget;           // +0xF8 set by GrabPointer
    TArray<TGUIWidget*> m_oFocusGrabWidgets;    // +0xFC the last one is the current grabber
    TGUIWidget* m_pWidgetUnderPointer;          // +0x10C at first the screen itself. name: export GetWidgetUnderPointer (high)
    bool m_unk110;                              // +0x110 true after construction
    bool m_unk111;                              // +0x111 true after construction
    unsigned char m_unk112[2];                  // +0x112
    int m_iPointerX;                            // +0x114
    int m_iPointerY;                            // +0x118
    float m_fPointerSpeed;                      // +0x11C
    short m_sNavigateSound;        // +0x120 name: string (SetInterface)
    short m_sNavigateFailSound;    // +0x122 name: string (SetInterface)
    TGUITextureSection* m_pPointerImage;        // +0x124
    int m_unk128;                               // +0x128
    int m_unk12C;                               // +0x12C
    bool m_bPointerVisible;                     // +0x130
    unsigned char m_unk131[3];                  // +0x131
    TGUIWidget* m_unk134;                       // +0x134 widget the interrupted paint continues from
    int m_unk138;                               // +0x138
    int m_unk13C;                               // +0x13C
    int m_unk140;                               // +0x140

public:
    bool SetPointerPosition(int, int);

protected:
    void ApplyPointerAccel(int&, int&);

public:
    bool NotifyInputEvent(TInputInterface::InputEvent*);

public:
    virtual bool OnButtonPress(TInputInterface::InputEvent*, int);

public:
    virtual bool OnButtonRepeat(TInputInterface::InputEvent*, int);

public:
    void NotifyDescendantCantFocus(TGUIWidget*);

public:
    virtual void NotifyDescendantRemoval(TGUIWidget*);

public:
    virtual void NotifyDescendantRemoved(TGUIWidget*, TGUIWidget*);
};

} // namespace Toshi

#endif
