// TListenerList: any number of listeners of one owner that share a callback (the buttons of a menu).
// PGUIMenuDialog (+0xE4) and PGUIMenuBar (+0xAC) have one; the layout comes from their constructors and
// destructors. No exported function names the class, so its name and its node's name are our own.
#ifndef TLISTENERLIST_H
#define TLISTENERLIST_H
#include "TDList.h"
#include "TObject.h"

namespace Toshi {

template <class Owner, class Caller, class Event>
class TListenerList
{
public:
    typedef bool (__stdcall *Callback)(Owner* owner, Caller* caller, Event* event);

    class Node : public TDList<Node>::TNode
    {
    public:
        Node(TEmitter<Caller, Event>* emitter, Owner* owner, Callback callback) : m_pEmitter(emitter)
        {
            m_oListener.Connect(emitter, owner, callback, 0);
        }
        ~Node() { m_oListener.Disconnect(); }

        /* 0x08 */ TListener<Owner, Caller, Event> m_oListener;
        /* 0x1C */ TEmitter<Caller, Event>* m_pEmitter;
    };

    TListenerList(Owner* owner, Callback callback) : m_pOwner(owner), m_pfnCallback(callback) {}
    ~TListenerList() { Disconnect(); }

    // name: guess (ADinopediaSpeciesListDialog::OnDeactivate has it inlined)
    void Disconnect()
    {
        while (!m_oNodes.IsEmpty())
        {
            Node* node = m_oNodes.Head();
            node->Remove();
            delete node;
        }
    }

    // name: guess (PGUIMenuBar::RecycleButton has it inlined)
    void Connect(TEmitter<Caller, Event>* emitter)
    {
        m_oNodes.InsertTail(new Node(emitter, m_pOwner, m_pfnCallback));
    }

private:
    /* 0x00 */ Owner* m_pOwner;
    /* 0x04 */ Callback m_pfnCallback;
    /* 0x08 */ TDList<Node> m_oNodes;
};

} // namespace Toshi
#endif
