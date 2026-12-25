// AMiniGameController: destruction.
#include "AMission.h"
#include "ARegisteredClasses.h"
#include "TNewDelete.h"

AMiniGameController::~AMiniGameController()
{
    m_oMiniGameListener.Disconnect();
}

void AMiniGameController::RemoveList(const int& id)
{
    MiniGameParamListNode* node = FindNodeByID(id);
    if (node)
    {
        delete m_oParamLists.Remove(node);
    }
}
