// ADemolishState: a query that calls another one out of line.
#include "AStateClasses.h"
#include "TNewDelete.h"

bool ADemolishState::HasSelectedWallAddon()
{
    return GetSelectedWallAddon() != 0;
}

bool ADemolishState::HasValidSelectedWall()
{
    for (int i = 0; i < m_iNumSelectedWalls; i++)
    {
        if (m_apSelectedWalls[i])
        {
            return true;
        }
    }
    return false;
}
