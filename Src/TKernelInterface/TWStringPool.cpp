// Z:\Toshi\Source\TKernel\TWStringPool.cpp - pool of reference-counted wide strings (the lookups).
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include "TKernelMisc.h"
#include "TPString.h"

namespace Toshi {

// A volatile string is not registered in the pool (its pooled string has no pool to leave again).
TPWString TWStringPool::GetVolatile(const TWChar* s)
{
    return TPWString(new TPooledWString(s, 0));
}

inline int TWStringPool::Comparator::Compare(const TWChar* const& a, const TWChar* const& b)
{
    return TSystem::StringCompare(a, b, -1);
}

// An empty text has no pooled string
TPWString TWStringPool::Get(const TWChar* s)
{
    if (s == 0 || TSystem::StringLength(s) == 0) {
        return TPWString();
    }
    bool found = false;
    StringMap::Iterator it = m_oEntries.FindSorted(StringMap::Pair(s, 0), found);
    if (found) {
        --it;
        return TPWString(it->m_oValue);
    }
    TPooledWString* pooled = new TPooledWString(s, this);
    StringMap::Pair pair(pooled->m_oString.GetString(0), pooled);
    m_oEntries.InsertAt(it.m_index, 1);
    m_oEntries[it] = pair;
    return TPWString(pooled);
}

// Prints every string of the pool with its number and address
void TWStringPool::Dump() const
{
    StringMap::Iterator it(const_cast<StringMap&>(m_oEntries));
    for (int number = 0; it.IsValid(); ++it) {
        TWString().Format(L"[%4d] 0x%p %s\n", number++, it->m_oValue->m_oString.GetString(0), it->m_oValue->m_oString.GetString(0)).Print();
    }
}

// A string that the pool does not know is an error: the pool is printed
void TWStringPool::Remove(TPooledWString& pooled)
{
    StringMap::Iterator it = m_oEntries.FindKey(pooled.m_oString.GetString(0));
    if (!it.IsValid()) {
        Dump();
    }
    m_oEntries.Remove(it.m_index);
}

} // namespace Toshi
