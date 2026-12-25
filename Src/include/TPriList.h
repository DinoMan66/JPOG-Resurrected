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

    ~TPriList() { RemoveAll(); }
    void Insert(T* object, int priority)
    {
        TGenericPriList::TNode* node = object;
        node->SetPriority(priority);
        TGenericPriList::Insert(node);
    }
};

} // namespace Toshi
#endif
