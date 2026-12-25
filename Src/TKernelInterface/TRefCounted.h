// Toshi::TRefCounted: a reference count without a vtable. TTask and TScheduler have it as their second base class.
// The kernel exports every member; the owner parameter is not used.
#ifndef TREFCOUNTED_H
#define TREFCOUNTED_H

namespace Toshi {

class __declspec(dllexport) TRefCounted
{
public:
    TRefCounted() { m_iRefCount = 0; }
    ~TRefCounted() {}
    int IncRefCount(void* owner) { return ++m_iRefCount; }
    int DecRefCount(void* owner) { return --m_iRefCount; }
    int GetRefCount() const { return m_iRefCount; }

private:
    template <class T> friend class TRef;

    TRefCounted(const TRefCounted& other) { m_iRefCount = 0; }
    TRefCounted& operator=(const TRefCounted& other) { return *this; }

    int m_iRefCount;                    // +0x00
};

} // namespace Toshi
#endif
