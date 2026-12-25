// AAutoLoadingData: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AAutoLoadingData.h"
#include "AParamNamedTypeArray.h"
#include "TNewDelete.h"

float AAutoLoadingData::GetVariableAsFloat(int index) const
{
    return GetParam(index).GetFloat();
}

int AAutoLoadingData::GetVariableAsInt(int index) const
{
    const AParam& param = GetParam(index);
    if (param.GetType() == 3)
    {
        return static_cast<int>(param.GetFloat());
    }
    return param.GetInt32();
}

void AAutoLoadingData::Initialise(const AUnit& unit)
{
    if (!m_bUnk04)
    {
        LoadType loadType = GetLoadType();
        AParamNamedTypeArray* types = GetVariableTypeArray();
        if (types)
        {
            int count = types->m_apRealTypes.m_count;
            m_oParams.SetNumParams(count);
            for (int i = 0; i < count; i++)
            {
                AParam& param = m_oParams.Param(types->m_apRealTypes.m_data[i]->GetIndex());
                SetVariable(param, *types->m_apRealTypes.m_data[i], unit, loadType);
            }
        }
        Imp_Initialise(unit);
        m_bUnk04 = true;
    }
}
