// AVisitorAllTypes
#include "AVisitorInterface.h"
#include "TNewDelete.h"


void __stdcall AVisitorAllTypes::DeinitialiseStatic()
{
}

void __stdcall AVisitorAllTypes::InitialiseStatic()
{
}

Toshi::TClass& AVisitorAllTypes::GetClass() const
{
    return m_sClass;
}

AAttachmentObjectTypeData* AVisitorAllTypes::GetAttachmentTypeData(int index)
{
    return m_apAttachmentTypeData[index];
}

AVisitorTypeInfo& AVisitorAllTypes::GetTypeInfo(unsigned char type)
{
    return *m_apTypeInfo.m_data[type];
}

Toshi::TObject* __stdcall AVisitorAllTypes::CreateObjectInPlace(void* memory)
{
    return new (memory) AVisitorAllTypes;
}

Toshi::TObject* __stdcall AVisitorAllTypes::CreateObject()
{
    return new AVisitorAllTypes;
}

const AExperienceModifiers* AVisitorAllTypes::GetExperienceModifiersForType(int type)
{
    return &m_aExperienceModifiers[GetTypeInfo(type).m_eExperienceType];
}

// The index of the visitor type with the experience type and flags, or -1
int AVisitorAllTypes::FindType(int experienceType, unsigned int flags)
{
    int found = -1;
    for (int i = 0; i < GetNumTypes(); i++)
    {
        AVisitorTypeInfo* info = m_apTypeInfo.m_data[static_cast<unsigned char>(i)];
        if (info->m_eExperienceType == experienceType && info->m_ucFlags == flags)
        {
            found = i;
            break;
        }
    }
    return found;
}
