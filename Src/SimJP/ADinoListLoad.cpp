// ADinoList: the species of the game, in the order of Data/DinoList.ini.
#include "ADinoList.h"
#include "ADinoInfo.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "TSystem.h"

void ADinoList::LoadDinoList()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    PPropertyReader reader;
    PProperties properties;
    if (reader.Load("Data/DinoList.ini", properties) == false)
    {
        return;
    }
    const PPropertyValue* value = properties.GetProperty(pool->Get("DinoList"));
    const PPropertyValueArray* list;
    if (value == 0 || (list = value->GetArray()) == 0 || list->CanBeTypeArray(PPropertyValue::TYPE_TPCSTRING, -1) == false)
    {
        return;
    }
    int count = list->Count();
    if (count > 40)
    {
        count = 40;
        m_iNumDinoTypes = 40;
    }
    else
    {
        m_iNumDinoTypes = count;
    }
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        m_aDinoInfo[i].LoadData((*list)[i].GetTPCString());
    }
}
