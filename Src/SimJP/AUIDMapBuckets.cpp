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
    unsigned int index = uid & (NUM_BUCKETS - 1);
    Toshi::TNodeList<AUnitProxy>& bucket = m_aBuckets[index];
    for (Toshi::TNodeList<AUnitProxy>::Iterator it = bucket.Begin(); it != bucket.End(); ++it)
    {
        if (it->m_uiUID == uid)
        {
            return it->GetUnit();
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

// The proxy of the number becomes the unit's; a number without one gets a new proxy
void AUIDMap::Store(AUnit* unit, unsigned int uid, Toshi::TManagedPtr<AUnitProxy>& proxy)
{
    Toshi::TNodeList<AUnitProxy>& bucket = m_aBuckets[uid & (NUM_BUCKETS - 1)];
    Toshi::TNodeList<AUnitProxy>::Iterator it = bucket.Begin();
    for (; it != Toshi::TNodeList<AUnitProxy>::Iterator(bucket.End()); ++it)
    {
        if (it->m_uiUID == uid)
        {
            proxy = it.Get();
            break;
        }
    }
    if (it == Toshi::TNodeList<AUnitProxy>::Iterator(bucket.End()))
    {
        AUnitProxy* newProxy = NewProxy(bucket);
        if (newProxy)
        {
            newProxy->m_pUIDMap = this;
            newProxy->m_uiUID = uid;
        }
        proxy = newProxy;
    }
    if (proxy != 0)
    {
        proxy->m_pUnit = unit;
    }
}
