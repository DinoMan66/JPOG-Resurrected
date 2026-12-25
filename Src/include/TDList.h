// Toshi::TGenericDList / TDList<T> (TKernelInterface.dll): circular doubly linked list of nodes that do not know
// their list. Declarations for the modules that import the kernel; TKernelInterface itself uses TGenericLists.h.
#ifndef TDLIST_H
#define TDLIST_H
#include "TMemory.h"

namespace Toshi {

class TGenericDList
{
public:
    class TNode
    {
    protected:
        TNode()
        {
            m_pNext = this;
            m_pPrev = this;
        }
        TNode* Next() const { return m_pNext; }
        void Remove()
        {
            m_pPrev->m_pNext = m_pNext;
            m_pNext->m_pPrev = m_pPrev;
            m_pNext = this;
            m_pPrev = this;
        }
        void InsertAfter(TNode* node)
        {
            m_pPrev = node;
            m_pNext = node->m_pNext;
            node->m_pNext = this;
            m_pNext->m_pPrev = this;
        }
        void InsertBefore(TNode* node)
        {
            m_pNext = node;
            m_pPrev = node->m_pPrev;
            node->m_pPrev = this;
            m_pPrev->m_pNext = this;
        }

        friend class TGenericDList;

        /* 0x00 */ TNode* m_pNext;
        /* 0x04 */ TNode* m_pPrev;
    };

protected:
    TGenericDList() {}
    ~TGenericDList() { RemoveAll(); }
    TOSHI_API void RemoveAll();
    void InsertHead(TNode* node) { node->InsertAfter(&m_oRoot); }
    void InsertTail(TNode* node) { node->InsertBefore(&m_oRoot); }
    bool IsEmpty() const { return m_oRoot.m_pNext == &m_oRoot; }
    TNode* Head() const { return m_oRoot.m_pNext; }
    TNode* Begin() const { return m_oRoot.m_pNext; }
    const TNode* End() const { return &m_oRoot; }

    /* 0x00 */ TNode m_oRoot;
};

// The second template argument is 0 in every exported name; its meaning is not known.
template <class T, int Unknown = 0>
class TDList : public TGenericDList
{
public:
    class TNode : public TGenericDList::TNode
    {
    public:
        void Remove() { TGenericDList::TNode::Remove(); }
        T* Next() const { return static_cast<T*>(TGenericDList::TNode::Next()); }

        friend class TDList;
    };

    void InsertHead(T* node) { TGenericDList::InsertHead(node); }
    void InsertTail(T* node) { TGenericDList::InsertTail(node); }
    bool IsEmpty() const { return TGenericDList::IsEmpty(); }
    T* Head() const { return static_cast<T*>(TGenericDList::Head()); }
    T* Begin() const { return static_cast<T*>(TGenericDList::Begin()); }
    const T* End() const { return static_cast<const T*>(TGenericDList::End()); }
};

} // namespace Toshi
#endif
