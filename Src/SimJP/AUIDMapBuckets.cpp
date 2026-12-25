// AUIDMap: the proxies of the units, in buckets by the low bits of their ids.
#include "TNodeList.h"      // before AUnitManager.h: here the lists have their destructor
#include "AUnitManager.h"
#include "AUnit.h"
#include "TMemory.h"
#include "TNewDelete.h"

AUIDMap::AUIDMap()
{
}

AUIDMap::~AUIDMap()
{
}

void AUIDMap::Retrieve(unsigned int uid, Toshi::TManagedPtr<AUnitProxy>& proxy)
{
    unsigned int index = uid & (NUM_BUCKETS - 1);
    Toshi::TNodeList<AUnitProxy>& bucket = m_aBuckets[index];
    for (Toshi::TNodeList<AUnitProxy>::Iterator it = bucket.Begin(); it != Toshi::TNodeList<AUnitProxy>::Iterator(bucket.End()); ++it)
    {
        if (it->m_uiUID == uid)
        {
            proxy = it.Get();
            return;
        }
    }
    Store(0, uid, proxy);
}

const bool AUIDMap::Exists(unsigned int uid)
{
    unsigned int index = uid & (NUM_BUCKETS - 1);
    Toshi::TNodeList<AUnitProxy>& bucket = m_aBuckets[index];
    for (Toshi::TNodeList<AUnitProxy>::Iterator it = bucket.Begin(); it != bucket.End(); ++it)
    {
        if (it->m_uiUID == uid)
        {
            if (it->m_pUnit != 0)
            {
                return true;
            }
            return false;
        }
    }
    return false;
}

AUnit* AUIDMap::RetrieveTempPtr(unsigned int uid)
{
    Toshi::TNodeList<AUnitProxy>& bucket = m_aBuckets[uid & (NUM_BUCKETS - 1)];
    for (Toshi::TNodeList<AUnitProxy>::Iterator it = bucket.Begin(); it != bucket.End(); ++it)
    {
        if (it->m_uiUID == uid)
        {
            return it->m_pUnit;
        }
    }
    return 0;
}

AUnitProxy* AUIDMap::NewProxy(Toshi::TNodeList<AUnitProxy>& list)
{
    AUnitProxy* proxy = m_oFreeProxies.RemoveHead();
    if (!proxy)
    {
        proxy = new AUnitProxy;
    }
    if (proxy)
    {
        list.InsertTail(proxy);
    }
    return proxy;
}

void AUIDMap::DeleteProxy(AUnitProxy& proxy)
{
    proxy.GetList()->Remove(&proxy);
    m_oFreeProxies.InsertHead(&proxy);
}
