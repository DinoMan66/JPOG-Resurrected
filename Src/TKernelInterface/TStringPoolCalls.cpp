// TStringPool: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#define TOSHI_EXPORT_PSTRING
#include "TKernelMisc.h"
#include "TCString.h"
#include "TPString.h"
#include "TNewDelete.h"

namespace Toshi {

TPCString TCStringPool::Get(int i)
{
    return Get(TCString().Format("%d", i));
}

TPCString TCStringPool::GetOptional(int i)
{
    return GetOptional(TCString().Format("%d", i));
}

TPCString TCStringPool::GetVolatile(int i)
{
    return GetVolatile(TCString().Format("%d", i));
}

bool TCStringPool::IsPresent(int i)
{
    return IsPresent(TCString().Format("%d", i));
}

TPWString TWStringPool::Get(int i)
{
    return Get(TWString().Format(L"%d", i));
}

TPWString TWStringPool::GetVolatile(int i)
{
    return GetVolatile(TWString().Format(L"%d", i));
}

// The pool owns its strings; each one takes itself out of the pool (~TPooledCString)
TCStringPool::~TCStringPool()
{
    for (StringMap::Iterator it = m_oEntries.Begin(); it.IsValid(); ++it) {
        delete it->m_oValue;
    }
}

TWStringPool::~TWStringPool()
{
    for (StringMap::Iterator it = m_oEntries.Begin(); it.IsValid(); ++it) {
        delete it->m_oValue;
    }
}

} // namespace Toshi
