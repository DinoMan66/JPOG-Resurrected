// ARoadNetwork: the types of the bin and the bench beside a road.
#include "ARoadNetwork.h"
#include "ARoadAddonType.h"
#include "ARandVector.h"

int ARoadNetwork::GetBinRoadAddonIndex()
{
    static int s_iIndex = GetRoadAddonTypeIndexForModel("bin");
    return s_iIndex;
}

int ARoadNetwork::GetBenchRoadAddonIndex()
{
    static int s_iIndex = GetRoadAddonTypeIndexForModel("bench");
    return s_iIndex;
}

int ARoadNetwork::GetRandomRoadAddonTypeIndexForStyle(ARoadAddonType::PositionStyle style)
{
    int count = m_apAddonTypes.Count();
    ARandVector<int> choice(count);
    for (int i = 0; i < count; i++)
    {
        int weight = 0;
        if (style == m_apAddonTypes[i]->GetPositionStyle())
        {
            weight = m_apAddonTypes[i]->GetAutoWeight();
        }
        choice.Add(weight);
    }
    if (choice.GetTotal() == 0)
    {
        return -1;
    }
    return choice.f4c93f0();
}
