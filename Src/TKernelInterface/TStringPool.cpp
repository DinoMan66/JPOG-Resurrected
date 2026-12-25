// Z:\Toshi\Source\TKernel\TCStringPool.cpp, TWStringPool.cpp - the pooled string tables (wrappers and constructors).
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include "TKernelMisc.h"
#include "TCString.h"
#include "TPString.h"
#include "TNewDelete.h"

namespace Toshi {

// ---- TCStringPool
TCStringPool::TCStringPool(const char* name, int grow, int capacity) : m_oEntries(grow, capacity)
{
    ReadFile(name);
}

TCStringPool::TCStringPool(int grow, int capacity) : m_oEntries(grow, capacity)
{
}

TPCString TCStringPool::Get(const TCString& s)
{
    return Get(s.GetString(0));
}

TPCString TCStringPool::GetOptional(const TCString& s)
{
    return GetOptional(s.GetString(0));
}

TPCString TCStringPool::GetVolatile(const TCString& s)
{
    return GetVolatile(s.GetString(0));
}

bool TCStringPool::IsPresent(const TCString& s)
{
    return IsPresent(s.GetString(0));
}

void TCStringPool::Dump() const
{
}

// ---- TWStringPool
TWStringPool::TWStringPool() : m_oEntries(0x80, 4000)
{
}

TPWString TWStringPool::Get(const TWString& s)
{
    return Get(s.GetString(0));
}

TPWString TWStringPool::GetVolatile(const TWString& s)
{
    return GetVolatile(s.GetString(0));
}

} // namespace Toshi
