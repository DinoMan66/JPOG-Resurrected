// Toshi::TPriList<T> - doubly linked list in the order of the nodes' priorities (header-only, on TKernelInterface's TGenericPriList).
#ifndef TPRILIST_H
#define TPRILIST_H
#include "TDList.h"
#include "TMemory.h"

namespace Toshi {

class TGenericPriList : public TGenericDList
{
public:
    class TNode : public TGenericDList::TNode
    {
    public:
        TNode() : m_iPriority(0) {}
        int GetPriority() const { return m_iPriority; }
        void SetPriority(int priority) { m_iPriority = priority; }

    private:
        /* 0x08 */ int m_iPriority;
    };

protected:
    TOSHI_API void Insert(TNode* node);
};

template <class T>
class TPriList : public TGenericPriList
{
public:
    class TNode : public TGenericPriList::TNode
    {
    public:
        void Remove() { TGenericDList::TNode::Remove(); }
    };

    TPriList();
    ~TPriList();
    void Insert(T* object, int priority)
    {
        TGenericPriList::TNode* node = object;
        node->SetPriority(priority);
        TGenericPriList::Insert(node);
    }
};

// The base class removes the nodes. ARendererRenderObjects.cpp calls both functions out of line and defines
// TOSHI_PRILIST_NOT_INLINED before the includes.
#ifdef TOSHI_PRILIST_NOT_INLINED
#define TPRILIST_INLINE
#else
#define TPRILIST_INLINE inline
#endif
template <class T>
TPRILIST_INLINE TPriList<T>::TPriList()
{
}
template <class T>
TPRILIST_INLINE TPriList<T>::~TPriList()
{
}

} // namespace Toshi
#endif
