// ASaveData: the sections of a text save.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ASaveData.h"
#include "PProperties.h"
#include <stdio.h>
#include "TNewDelete.h"
#include "TSystem.h"

void ASaveData::StartSubSection(const char* name)
{
    if (IsASCII())
    {
        if (m_iMode == 0)
        {
            m_pProperties = CreateSubProperty(m_pProperties, name);
        }
        else
        {
            m_pProperties = GetSubProperty(m_pProperties, name);
        }
    }
}

void ASaveData::StartSubSection(const char* name, unsigned int& index)
{
    if (IsASCII())
    {
        if (m_iMode == 0)
        {
            m_pProperties = CreateSubProperty(m_pProperties, name, index);
        }
        else
        {
            m_pProperties = GetSubProperty(m_pProperties, name, index);
        }
    }
}

void ASaveData::EndSubSection(const char* name)
{
    if (IsASCII())
    {
        if (m_iMode == 0)
        {
            Toshi::TCString label(m_pProperties->GetParentProperties()->GetPropertySet().Tail()->GetName().GetName().GetCString());
        }
        m_pProperties = m_pProperties->GetParentProperties();
        m_itCurValue = m_oOuterSections.Head()->m_itCurValue;
        delete m_oOuterSections.RemoveHead();
        ++m_itCurValue;
    }
}

bool ASaveData::IsLabelValid(const char* name)
{
    if (m_itCurValue == m_pProperties->GetParentProperties()->End() || m_itCurValue == m_pProperties->End())
    {
        return false;
    }
    Toshi::TCString label;
    label = m_itCurValue->GetName().GetString()->GetString(0);
    if (label.Compare(name, -1) != 0)
    {
        return false;
    }
    return true;
}

PProperties* ASaveData::CreateSubProperty(PProperties* properties, const char* name)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    PPropertyValue value;
    PProperties* subProperties = new PProperties(properties);
    value = subProperties;
    properties->PutProperty(pool->Get(name), value);
    OuterSection* section = new OuterSection;
    section->m_itCurValue = m_itCurValue;
    m_oOuterSections.InsertHead(section);
    m_itCurValue = subProperties->Begin();
    return subProperties;
}

PProperties* ASaveData::CreateSubProperty(PProperties* properties, const char* name, unsigned int index)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    PPropertyValue value;
    PProperties* subProperties = new PProperties(properties);
    value = subProperties;
    properties->PutProperty(pool->Get(name), pool->Get(static_cast<int>(index)), value);
    OuterSection* section = new OuterSection;
    section->m_itCurValue = m_itCurValue;
    m_oOuterSections.InsertHead(section);
    m_itCurValue = subProperties->Begin();
    return subProperties;
}

PProperties* ASaveData::GetSubProperty(PProperties* properties, const char* name)
{
    Toshi::TSystem::GetCStringPool();
    TestCurValueLabel(name);
    OuterSection* section = new OuterSection;
    section->m_itCurValue = m_itCurValue;
    m_oOuterSections.InsertHead(section);
    PProperties* subProperties = m_itCurValue->GetValue()->GetProperties();
    m_itCurValue = subProperties->Begin();
    return subProperties;
}

PProperties* ASaveData::GetSubProperty(PProperties* properties, const char* name, unsigned int& index)
{
    Toshi::TSystem::GetCStringPool();
    TestCurValueLabel(name, index);
    OuterSection* section = new OuterSection;
    section->m_itCurValue = m_itCurValue;
    m_oOuterSections.InsertHead(section);
    PProperties* subProperties = m_itCurValue->GetValue()->GetProperties();
    m_itCurValue = subProperties->Begin();
    return subProperties;
}

// The comparison with the expected label is gone from the release build
void ASaveData::TestCurValueLabel(const char* name)
{
    Toshi::TCString label;
    label = m_itCurValue->GetName().GetString()->GetString(0);
}

void ASaveData::TestCurValueLabel(const char* name, unsigned int& index)
{
    Toshi::TPCString subName;
    subName = m_itCurValue->GetName().GetSubName();
    int value;
    if (sscanf(subName->GetString(0), "%d", &value) == 1)
    {
        index = value;
    }
    else
    {
        index = 0;
    }
}

const PPropertyValue* ASaveData::GetCurPropertyValue(const char* name)
{
    if (IsASCII())
    {
        TestCurValueLabel(name);
        PProperties* properties = m_itCurValue->GetValue()->GetProperties();
        const PPropertyValue* value = properties->GetProperty(Toshi::TSystem::GetCStringPool()->Get(name));
        ++m_itCurValue;
        return value;
    }
    return 0;
}

// not exported: write one class of the class block, or count it (called through TClass::RecurseTree)
bool __stdcall f47d970(Toshi::TClass* type, void* userData);
bool __stdcall f47d9e0(Toshi::TClass* type, void* userData);
bool __stdcall f482f30(Toshi::TClass* type, void* userData);

// The name and the version of every class: as properties, or in front of the data of a binary file
bool ASaveData::WriteClassBlock()
{
    if (!m_eFileType)
    {
        Toshi::TObject::m_sClass.RecurseTree(0, 0, f47d970, m_pClassBlock);
    }
    else
    {
        int count = 0;
        Toshi::TObject::m_sClass.RecurseTree(0, 0, f482f30, &count);
        PutValue(0, count);
        Toshi::TObject::m_sClass.RecurseTree(0, 0, f47d9e0, m_pFile);
    }
    return true;
}
