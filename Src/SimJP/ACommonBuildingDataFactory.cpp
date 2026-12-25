// ACommonBuildingData (SimJP.exe): creation through the class registry.
#include "ACommonBuildingData.h"
#include "TNewDelete.h"

TObject* __stdcall ACommonBuildingData::CreateObjectInPlace(void* p)
{
    return new (p) ACommonBuildingData;
}

TObject* __stdcall ACommonBuildingData::CreateObject()
{
    return new ACommonBuildingData;
}

TClass& ACommonBuildingData::GetClass() const
{
    return m_sClass;
}
