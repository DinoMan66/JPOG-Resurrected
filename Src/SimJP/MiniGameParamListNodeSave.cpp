// MiniGameParamListNode: saving and loading.
#include "ARegisteredClasses.h"
#include "ASaveData.h"
#include "TNewDelete.h"

bool MiniGameParamListNode::Serialise(ASaveData& data)
{
    data.PutValue("ListID", m_iListID);
    data.PutValue("ParamArrayLength", m_iParamArrayLength);
    Toshi::TArray<AParams>::Iterator param = m_aoParams.Begin();
    Toshi::TArray<AParams>::Iterator result = m_aoResults.Begin();
    for (; param != m_aoParams.End(); ++param, ++result)
    {
        data.PutObject(*param.operator->());
        data.PutObject(*result.operator->());
    }
    return true;
}

bool MiniGameParamListNode::Deserialise(ASaveData& data)
{
    data.GetValue("ListID", m_iListID);
    data.GetValue("ParamArrayLength", m_iParamArrayLength);
    m_aoParams.Clear();
    m_aoResults.Clear();
    AParams param;
    AParams result;
    for (int i = 0; i < m_iParamArrayLength; i++)
    {
        data.GetObject(param);
        data.GetObject(result);
        m_aoParams.Add(param);
        m_aoResults.Add(result);
    }
    return true;
}