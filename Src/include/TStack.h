// Toshi::TStack<T, MAX> - fixed-size stack (header-only template). Layout from TScene's render
// matrix stack (TStack<TMatrix44, 20> at TScene+0x50): the index of the top first, then the items.
#ifndef TSTACK_H
#define TSTACK_H

namespace Toshi {

template <class T, int MAX>
class TStack
{
public:
#ifdef TSTACK_STARTS_EMPTY      // PGUITRDisplayContext's constructor sets the index before the items; TScene calls Reset itself
    TStack() : m_iTop(0) {}
#endif
    T& Top() { return m_aItems[m_iTop]; }
    void Reset() { m_iTop = 0; }
    T& PushNull() { return m_aItems[++m_iTop]; }
    void Push(const T& item)
    {
        int top = ++m_iTop;
        if (top < MAX)
            m_aItems[top] = item;
    }
    void Pop()
    {
        int top = m_iTop - 1;
        if (top < 0)
            m_iTop = 0;
        else
            m_iTop = top;
    }

    int m_iTop;             // +0x00
    T   m_aItems[MAX];      // +0x04
};

// The second form of the stack: the count first, then the items from index 0.
// name: guess (TClass::FindCommonBaseClass and TGUIWidget::FindCommonAncestor have it inlined)
template <class T, int MAX>
class TCountedStack
{
public:
    TCountedStack() { m_iCount = 0; }
    bool IsEmpty() const { return m_iCount == 0 ? true : false; }
    void Push(const T& item)
    {
        m_aItems[m_iCount] = item;
        m_iCount++;
    }
    T& Top()
    {
        if (IsEmpty() == true)
            return m_aItems[0];
        return m_aItems[m_iCount - 1];
    }
    T& Pop()
    {
        m_iCount--;
        if (m_iCount < 0)
            m_iCount = 0;
        return m_aItems[m_iCount];
    }
    // The item that is depth places below the top: 1 is the top one.  name: guess (TGUIWidget::WalkUpDownTree)
    T& Peek(int depth)
    {
        if (m_iCount - depth < 0)
            return m_aItems[0];
        return m_aItems[m_iCount - depth];
    }
    int Count() const { return m_iCount; }
    void Clear()
    {
        while (m_iCount != 0)
            Pop();
    }

private:
    int m_iCount;           // +0x00
    T   m_aItems[MAX];      // +0x04
};

} // namespace Toshi
#endif
