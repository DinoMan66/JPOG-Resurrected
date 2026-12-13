// AAutoLoadingData: settings that are filled in from the property files.
#include "AAutoLoadingData.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AAutoLoadingData)

AAutoLoadingData::LoadType AAutoLoadingData::GetLoadType() const
{
    return static_cast<LoadType>(0);
}

const AParam& AAutoLoadingData::GetParam(int index) const
{
    return m_oParams.GetParam(index);
}

const AParamNamedTypeArray* AAutoLoadingData::GetVariableTypeArray() const
{
    return 0;
}

AParamNamedTypeArray* AAutoLoadingData::GetVariableTypeArray()
{
    return 0;
}

void AAutoLoadingData::Imp_Initialise(const AUnit& unit)
{
}

void AAutoLoadingData::SetParam(int index, const AParam& param)
{
    m_oParams.SetParam(index, param);
}

AParam& AAutoLoadingData::SetParam(int index)
{
    return m_oParams.Param(index);
}

float AAutoLoadingData::GetVariableAsFloat(int index) const
{
    return GetParam(index).GetFloat();
}

void AAutoLoadingData::SetVariable(int index, float value)
{
    m_oParams.SetParam(index, AParam(value));
}

void AAutoLoadingData::SetVariable(int index, int value)
{
    m_oParams.SetParam(index, AParam(value));
}
