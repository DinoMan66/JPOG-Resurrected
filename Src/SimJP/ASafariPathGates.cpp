// ASafariPath: where a gate can go.
#include "ASafariPath.h"
#include "AParkManager.h"
#include "AWallManager.h"
#include "AWallUnitNode.h"

bool ASafariPath::CanPlaceGate(AWallUnitNode* post)
{
    int count = 0;
    int last = -1;
    for (int i = 0; i < 8; i++)
    {
        int exit = post->GetExits() & (1 << i);
        if (exit)
        {
            count++;
        }
        if (exit)
        {
            last = i;
        }
    }
    if (count == 1)
    {
        return false;
    }
    if (count > 2)
    {
        return false;
    }
    if (count == 2 && !(post->GetExits() & (1 << ((last + 4) % 8))))
    {
        return false;
    }
    return !AParkManager::GetWallManager()->GetAddonConnectedToPost(post);
}
