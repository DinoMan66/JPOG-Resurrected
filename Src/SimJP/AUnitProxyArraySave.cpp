// AUnitManager: saving arrays of unit references.
#include "AUnitManager.h"
#include "ASaveData.h"

void AUnitManager::SerialiseUnitProxyArray(ASaveData& data, Toshi::TManagedPtr<AUnitProxy>* proxies, int count)
{
    data.PutValue("ArrayCount", count);
    for (int i = 0; i < count; i++) {
        SerialiseUnitProxy(data, proxies[i]);
    }
}

void AUnitManager::SerialiseUnitProxyArray(ASaveData& data, Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >& proxies)
{
    int count = proxies.Count();
    data.PutValue("ArrayCount", count);
    for (int i = 0; i < proxies.Count(); i++) {
        SerialiseUnitProxy(data, proxies[i]);
    }
}
