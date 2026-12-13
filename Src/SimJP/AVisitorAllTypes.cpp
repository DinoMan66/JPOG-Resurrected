// AVisitorAllTypes
#include "AVisitorInterface.h"
#include "TNewDelete.h"

unsigned char AVisitorAllTypes::GetNumTypes()
{
    return m_iNumTypes;
}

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
    return *m_ppTypeInfo[type];
}

Toshi::TObject* __stdcall AVisitorAllTypes::CreateObjectInPlace(void* memory)
{
    return new (memory) AVisitorAllTypes;
}

Toshi::TObject* __stdcall AVisitorAllTypes::CreateObject()
{
    return new AVisitorAllTypes;
}

void AVisitorAllTypes::CreateIfNeeded()
{
    if (!m_iNumTypes)
        Create();
}

const AExperienceModifiers* AVisitorAllTypes::GetExperienceModifiersForType(int type)
{
    return m_aExperienceModifiers + m_ppTypeInfo[(unsigned char)type]->m_eExperienceType;
}
