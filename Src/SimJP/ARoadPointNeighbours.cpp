// ARoadPoint: counting the roads that meet here.
#include "ARoadPoint.h"

// One bit of the connection mask per neighbouring road point.
int ARoadPoint::GetNumRoadNeighbours()
{
    int count = 0;
    for (int i = 0; i < 8; i++)
    {
        if (m_ucConnections & (1 << i))
            count++;
    }
    return count;
}
