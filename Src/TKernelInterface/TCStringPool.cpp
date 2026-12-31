// Z:\Toshi\Source\TKernel\TCStringPool.cpp - pool of reference-counted C strings (the lookups).
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include "TKernelMisc.h"
#include "TPString.h"

namespace Toshi {

// A volatile string is not registered in the pool (its pooled string has no pool to leave again).
TPCString TCStringPool::GetVolatile(const char* s)
{
    return TPCString(new TPooledCString(s, 0));
}

inline int TCStringPool::Comparator::Compare(const char* const& a, const char* const& b)
{
    return TSystem::StringCompare(a, b, -1);
}

// An empty text has no pooled string
TPCString TCStringPool::Get(const char* s)
{
    if (s == 0 || TSystem::StringLength(s) == 0) {
        return TPCString();
    }
    bool found = false;
    StringMap::Iterator it = m_oEntries.FindSorted(StringMap::Pair(s, 0), found);
    if (found) {
        --it;
        return TPCString(it->m_oValue);
    }
    TPooledCString* pooled = new TPooledCString(s, this);
    StringMap::Pair pair(pooled->m_oString.GetString(0), pooled);
    m_oEntries.InsertAt(it.m_index, 1);
    m_oEntries[it] = pair;
    return TPCString(pooled);
}

// Does not add the text to the pool
TPCString TCStringPool::GetOptional(const char* s)
{
    if (s == 0 || TSystem::StringLength(s) == 0) {
        return TPCString();
    }
    bool found = false;
    StringMap::Iterator it = m_oEntries.FindSorted(StringMap::Pair(s, 0), found);
    if (found) {
        --it;
        return TPCString(it->m_oValue);
    }
    return TPCString();
}

bool TCStringPool::IsPresent(const char* s)
{
    if (s == 0 || TSystem::StringLength(s) == 0) {
        return false;
    }
    bool found = false;
    m_oEntries.FindSorted(StringMap::Pair(s, 0), found);
    return found;
}

void TCStringPool::Remove(TPooledCString& pooled)
{
    StringMap::Iterator it = m_oEntries.FindKey(pooled.m_oString.GetString(0));
    m_oEntries.Remove(it.m_index);
}

} // namespace Toshi
