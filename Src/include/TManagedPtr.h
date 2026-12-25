// Toshi::TManagedPtr<T> - intrusive reference-counting pointer (header-only template).
// T must have an int m_iRefCount and a Delete() that is called when the count drops to 0
// (PProperties: count at +4, Delete is TObject's virtual slot 1;
//  PPropertyValueArray: count at +0, Delete is inline "delete this").
#ifndef TMANAGEDPTR_H
#define TMANAGEDPTR_H

namespace Toshi {

// The reference count of PProperties / PPropertyBlock lives in a small second base
// class (its constructor stores 0 BEFORE the vtable pointer, exactly like the originals - round 18).
class TRefCountBase
{
public:
    TRefCountBase() { m_iRefCount = 0; }

    // Returns the new count. A call, because the originals read the pointer again before Delete (round 958).
    int DecRefCount() { return --m_iRefCount; }     // name: guess

    int m_iRefCount;
};

template <class T>
class TManagedPtr
{
public:
    TManagedPtr() { m_pObject = 0; }
    TManagedPtr(T* p)
    {
        if (p)
        {
            m_pObject = p;
            if (m_pObject) m_pObject->m_iRefCount++;
        }
        else
            m_pObject = 0;
    }
    TManagedPtr(const TManagedPtr& o)
    {
        m_pObject = 0;
        operator=(o);
    }
    ~TManagedPtr()
    {
        if (m_pObject) Release();
    }
    TManagedPtr& operator=(T* p)
    {
        if (m_pObject != p)
        {
            if (m_pObject && m_pObject->DecRefCount() == 0)
                m_pObject->Delete();
            m_pObject = p;
            if (m_pObject) m_pObject->m_iRefCount++;
        }
        return *this;
    }
    TManagedPtr& operator=(const TManagedPtr& o)
    {
        // Get(): the original loads the source pointer before its own one
        if (m_pObject != o.Get())
        {
            if (m_pObject && m_pObject->DecRefCount() == 0)
                m_pObject->Delete();
            m_pObject = o.Get();
            if (m_pObject) m_pObject->m_iRefCount++;
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    operator T*() const { return m_pObject; }
    T* Get() const { return m_pObject; }
    bool IsValid() const { return m_pObject != 0; }     // name: guess

private:
    void Release()
    {
        if (m_pObject && m_pObject->DecRefCount() == 0)
            m_pObject->Delete();
        m_pObject = 0;
    }
    T* m_pObject;
};

} // namespace Toshi
#endif
