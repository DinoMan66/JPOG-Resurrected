// ASaveData: reads the version numbers of the classes in the save.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ASaveData.h"
#include "PProperties.h"
#include "TNewDelete.h"
#include "TSystem.h"

bool ASaveData::ReadClassBlock()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    if (IsASCII())
    {
        for (Toshi::TQList<PProperties::PProperty>::Iterator it = m_pClassBlock->Begin(); it != m_pClassBlock->End(); ++it)
        {
            Toshi::TPCString className = Toshi::TSystem::GetCStringPool()->Get(it->GetName().GetName().GetCString().GetString(0));
            m_oClassVersions.Insert(className, it->GetValue()->GetUINT32());
        }
    }
    else
    {
        int count;
        GetValue(0, count);
        Toshi::TCString name;
        if (count > m_oClassVersions.m_capacity)
        {
            m_oClassVersions.SetCapacity(count);
        }
        m_oClassVersions.SetCount(0);
        for (int i = 0; i < count; i++)
        {
            GetValue(0, name);
            unsigned int version;
            GetValue(0, version);
            Toshi::TPCString className = pool->Get(name);
            m_oClassVersions.Insert(className, version);
        }
    }
    return true;
}
