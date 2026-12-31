// Toshi growable array (reconstructed from the inlined code in TInputDevice).
// Layout (0x10 bytes): +0 grow, +4 count, +8 capacity, +0xC data.
// Iteration idiom seen everywhere:  i = Begin(); i != -1; i = Next(i)
#ifndef TARRAY_H
#define TARRAY_H
#include "TMemory.h"

namespace Toshi {

// Ordering used by TArray::Find/FindSorted: T::Compare by default; a type without one (e.g.
// TManagedPtr<PPropertyBlock> in PPropertyWriter) gets a non-template overload next to its user.
template <class T>
inline int TArrayCompare(const T& a, const T& b) { return a.Compare(b); }

template <class T>
class TArray
{
public:
    TArray() { m_count = 0; m_grow = 4; m_capacity = 0; m_data = 0; }    // store order as in the binary
    explicit TArray(int grow) { m_count = 0; m_grow = grow; m_capacity = 0; m_data = 0; }
    TArray(int grow, int capacity)
    {
        m_count = 0;
        m_grow = grow;
        m_capacity = capacity;
        if (capacity > 0)
            m_data = new T[capacity];
        else
            m_data = 0;
    }
    TArray(const TArray& o) { m_data = 0; *this = o; }
    ~TArray() { if (m_data) delete[] m_data; }

    // (the binary's copy has no return value)
    void operator=(const TArray& o)
    {
        if (m_data) delete[] m_data;
        m_count = o.m_count;
        m_grow = o.m_grow;
        m_capacity = o.m_count;
        m_data = new T[m_capacity];
        for (int i = 0; i < m_count; i++)
            m_data[i] = o.m_data[i];
    }

    // The original iterates with a small iterator OBJECT kept on the stack (index at +0, array
    // pointer at +4); operator++ writes the index back every step.
    class Iterator
    {
    public:
        Iterator() {}
        Iterator(TArray* array, int index) : m_index(index), m_array(array) {}
        // past the end
        Iterator(TArray* array) { m_array = array; m_index = -1; }
        // first element of the array; invalid when it is empty
        Iterator(TArray& array)
        {
            if (array.m_count == 0) {
                m_index = -1;
                m_array = &array;
                return;
            }
            m_index = 0;
            m_array = &array;
        }
        T& operator*() const { return m_array->m_data[m_index]; }
        T* operator->() const { return (m_index < 0) ? 0 : &m_array->m_data[m_index]; }
        Iterator& operator++()
        {
            m_index++;
            if (m_index >= m_array->m_count || m_index == 0)
                m_index = -1;
            return *this;
        }
        Iterator operator++(int) { Iterator old = *this; ++*this; return old; }
        // from the last element of a run that FindSorted has gone past (TLocale::Get)
        Iterator& operator--()
        {
            m_index--;
            if (m_index < -1)
                m_index = -1;
            return *this;
        }
        bool operator!=(const Iterator& o) const { return m_index != o.m_index; }
        bool operator!=(int index) const { return m_index != index; }
        bool IsValid() const { return m_index != -1; }
        int     m_index;
        TArray* m_array;
    };
    // Not the same code as the constructor above: loops that start with Iterator it(array) and loops with Begin() both exist
    // (round 1006: 18 functions need the constructor, 58 need this one).
    Iterator Begin()
    {
        if (m_count == 0)
            return Iterator(this);
        return Iterator(this, 0);
    }
    Iterator Begin() const { return const_cast<TArray*>(this)->Begin(); }
    Iterator End() { return Iterator(this, -1); }
    // the last element, or the invalid iterator.  name: guess (ASafariNetwork::CreateRoad goes backwards from it)
    Iterator Tail()
    {
        if (m_count == 0)
            return Iterator(this);
        return Iterator(this, m_count - 1);
    }
    Iterator End() const { return const_cast<TArray*>(this)->End(); }
    T& operator[](const Iterator& it) { return m_data[it.m_index]; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    int Count() const { return m_count; }

    // Binary search in an array kept sorted with T::Compare. Returns the insert position;
    // on a hit it is just past the run of equal elements and found is set.
    Iterator FindSorted(const T& key, bool& found)
    {
        int lo = 0;
        int hi = m_count - 1;
        found = false;
        while (lo <= hi)
        {
            int mid = (lo + hi) / 2;
            int c = TArrayCompare(key, m_data[mid]);
            if (c < 0)
                hi = mid - 1;
            else if (c > 0)
                lo = mid + 1;
            else
            {
                for (mid++; mid <= hi; mid++)
                {
                    if (TArrayCompare(key, m_data[mid]) != 0)
                        break;
                }
                found = true;
                return Iterator(this, mid);
            }
        }
        return Iterator(this, lo);
    }

    // Opens a gap of n (default-constructed) elements at index.
    // first element equal to key (binary search, then back up over equal neighbours), or End()
    Iterator Find(const T& key)
    {
        int lo = 0;
        int hi = m_count - 1;
        while (lo <= hi)
        {
            int mid = (lo + hi) / 2;
            int c = TArrayCompare(key, m_data[mid]);
            if (c < 0)
                hi = mid - 1;
            else if (c > 0)
                lo = mid + 1;
            else
            {
                for (mid--; mid >= lo; mid--)
                {
                    if (TArrayCompare(key, m_data[mid]) != 0)
                        break;
                }
                return Iterator(this, mid + 1);
            }
        }
        return Iterator(this, -1);
    }

    void InsertAt(int index, int n)
    {
        if (m_count + n > m_capacity)
        {
            int capacity = m_capacity + Max(n, m_grow);
            T* data = new T[capacity];
            if (m_data)
            {
                if (index > 0)
                {
                    for (int i = 0; i < index; i++)
                        data[i] = m_data[i];
                }
                if (m_count - index > 0)
                {
                    for (int i = index; i < m_count; i++)
                        data[i + n] = m_data[i];
                }
                delete[] m_data;
            }
            m_capacity = capacity;
            m_data = data;
            m_count += n;
        }
        else
        {
            if (index < m_count)
            {
                for (int i = m_count - 1; i >= index; i--)
                    m_data[i + n] = m_data[i];
            }
            m_count += n;
        }
    }

    void Clear() { if (m_data) delete[] m_data; m_data = 0; m_capacity = 0; m_count = 0; }

    // The zero case goes through Clear(): with its body written out here the compiler keeps SetCapacity out of line,
    // while the original has it expanded in Add (TGUIFont::AddTexture, the widgets' InitialiseStatic).
    void SetCapacity(int n)
    {
        if (n == 0)
        {
            Clear();
        }
        else
        {
            T* p = new T[n];
            int c = Min(m_count, n);
            for (int i = 0; i < c; i++)
                p[i] = m_data[i];
            m_capacity = n;
            if (m_data) delete[] m_data;
            m_data = p;
        }
    }

    // The slot comes first: the original reads the value again after a possible reallocation
    void Add(const T& value)
    {
        AddEmpty();
        (*this)[m_count - 1] = value;
    }

    // name: guess (AGeomIntersectResult::Reset)
    void SetCount(int n)
    {
        if (m_capacity < n)
            SetCapacity(n);
        m_count = n;
    }

    // name: guess (PGUITRTextureFactory::AllocateTextureID has it inlined): like SetCount, but the array grows by its step
    void Grow(int n)
    {
        if (n > m_capacity)
            SetCapacity(Max(m_capacity + m_grow, n));
        SetCount(n);
    }

    // Appends one (uninitialised) slot and returns it.
    T& AddEmpty()
    {
        if (m_count + 1 > m_capacity)
            SetCapacity(Max(m_capacity + m_grow, m_count + 1));
        m_count++;
        return m_data[m_count - 1];
    }

    // Appends one (uninitialised) slot and returns its address; the index is taken before the count is raised.
    // name: guess (TResourceNameMap::AddItem has this second form of AddEmpty inlined)
    T* AppendSlot()
    {
        if (m_count + 1 > m_capacity)
            SetCapacity(Max(m_capacity + m_grow, m_count + 1));
        return &m_data[m_count++];
    }

    // name: guess (AVisRideComponent::AddVisitor: the index of the new element is computed on its own)
    void Push(const T& value)
    {
        if (m_count + 1 > m_capacity)
            SetCapacity(Max(m_capacity + m_grow, m_count + 1));
        int index = m_count++;
        m_data[index] = value;
    }

    // name: guess (AVisRideComponent::RemoveContainedVisitors)
    void RemoveAll() { m_count = 0; }

    // Deletes the objects that an array of pointers holds, and frees the array.
    void DeleteAll()
    {
        for (int i = 0; i < m_count; i++)
        {
            delete m_data[i];
        }
        if (m_data) delete[] m_data;
        m_data = 0;
        m_capacity = 0;
        m_count = 0;
    }

    // First element equal to value, whatever the order of the elements.  name: guess (AUnitHelicopter::RemovePassenger)
    Iterator FindUnsorted(const T& value)
    {
        for (Iterator it = Begin(); it != Iterator(this); ++it)
        {
            if (*it == value)
                return it;
        }
        return Iterator(this);
    }

    // Removes element index; the elements behind it move down.  name: guess (AVisRideComponent::RemoveVisitor)
    void RemoveAt(int index)
    {
        if (index < m_count - 1)
        {
            for (int i = index; i < m_count - 1; i++)
                (*this)[i] = (*this)[i + 1];
        }
        m_count--;
    }

    // Removes element i by moving the last element into its place.
    void Pop() { if (m_count > 0) m_count--; }
    T& Last() { return m_data[m_count - 1]; }

    void RemoveFast(Iterator& it)
    {
        if (m_count > 1)
            *it = m_data[m_count - 1];
        if (m_count > 0)
            m_count--;
    }
    void RemoveFast(int i)
    {
        int n = m_count;
        if (n > 1) { m_data[i] = m_data[n - 1]; n = m_count; }
        if (n > 0) m_count = n - 1;
    }

    // Removes the element of the iterator, which then stands on the next one or is invalid.
    // name: guess (AInputMap::ClearInputMapping)
    void Remove(Iterator& it)
    {
        Remove(it.m_index);
        if (it.m_index >= 0 && (it.m_index < -1 || it.m_index >= m_count))
        {
            it.m_index = -1;
        }
    }

    // Removes element i and moves the later elements down by one
    void Remove(int i)
    {
        if (i < m_count - 1)
        {
            for (int n = i; n < m_count - 1; n++)
                m_data[n] = m_data[n + 1];
        }
        m_count--;
    }

    int m_grow;        // +0
    int m_count;       // +4
    int m_capacity;    // +8
    T*  m_data;        // +0xC

private:
    static const int& Min(const int& a, const int& b) { return (b < a) ? b : a; }
    static const int& Max(const int& a, const int& b) { return (a < b) ? b : a; }
};

// Non-inline (out-of-class) definitions, experiment: see MATCHING_NOTES #16/#21

} // namespace Toshi
#endif
