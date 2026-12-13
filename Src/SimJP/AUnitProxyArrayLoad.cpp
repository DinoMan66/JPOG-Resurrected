// AUnitManager: loading arrays of unit references.
#include "AUnitManager.h"
#include "ASaveData.h"

void AUnitManager::DeserialiseUnitProxyArray(ASaveData& data, Toshi::TManagedPtr<AUnitProxy>* proxies, int count)
{
    // Saves before version 2 do not store the number of entries.
    if (data.GetClassVersionMajor(m_sClass) < 2) {
        for (int i = 0; i < count; i++) {
            DeserialiseUnitProxy(data, proxies[i]);
        }
    } else {
        int arrayCount;
        data.GetValue("ArrayCount", arrayCount);
        for (int i = 0; i < count; i++) {
            DeserialiseUnitProxy(data, proxies[i]);
        }
    }
}
