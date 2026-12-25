// AMiniGameController: the parameter lists.
#include "AMission.h"
#include "ARegisteredClasses.h"
#include "TNewDelete.h"

AMiniGameController::AMiniGameController()
    : m_iDefaultParamList(-1)
    , m_oEventEmitter(this)
{
}

void AMiniGameController::ClearAllParams()
{
    m_oParamLists.DeleteAll();
    m_iDefaultParamList = -1;
}

MiniGameParamListNode* AMiniGameController::FindNodeByID(const int& id)
{
    if (m_oParamLists.IsEmpty())
    {
        return 0;
    }
    for (Toshi::TNodeList<MiniGameParamListNode>::Iterator it = m_oParamLists.Begin(); it != m_oParamLists.End(); ++it)
    {
        if (it->m_iListID == id)
        {
            return it.Get();
        }
    }
    return 0;
}

void AMiniGameController::AddList(const int& id)
{
    MiniGameParamListNode* node = new MiniGameParamListNode;
    node->m_iListID = id;
    m_oParamLists.InsertTail(node);
}

void AMiniGameController::AddParam(const int& list, const AParams& params, const AParams& result)
{
    MiniGameParamListNode* node = FindNodeByID(list);
    if (!node)
    {
        AddList(list);
        node = FindNodeByID(list);
    }
    node->m_aoParams.Add(params);
    node->m_aoResults.Add(result);
    node->m_iParamArrayLength++;
}

// Replaces the result of parameters that have the same name as the new ones, or adds them.
void AMiniGameController::SetParam(const int& list, const AParams& params, const AParams& result)
{
    MiniGameParamListNode* node = FindNodeByID(list);
    if (!node)
    {
        AddList(list);
        node = FindNodeByID(list);
    }
    Toshi::TCString name(params.GetParam(0).GetString());
    bool found = false;
    for (int i = 0; i < node->m_aoParams.Count(); i++)
    {
        if (name.CompareNoCase(node->m_aoParams[i].GetParam(0).GetString(), -1) == 0)
        {
            found = true;
            node->m_aoParams[i] = params;
            node->m_aoResults[i] = result;
            break;
        }
    }
    if (!found)
    {
        node->m_aoParams.Add(params);
        node->m_aoResults.Add(result);
        node->m_iParamArrayLength++;
    }
}
