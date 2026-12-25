// ASafariPath: one route of the safari rides.
#include "AWallManager.h"
#include "ASafariPath.h"
#include "TNewDelete.h"
#include "AParkManager.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASafariPath)

bool ASafariPath::IsLast() const
{
    return m_oCurrent == m_oPath.Head();
}

void ASafariPath::GateList_Reset()
{
    m_pCurrentGate = m_oGates.Begin();
}

const Toshi::TVector2& ASafariPath::GetGatePosition()
{
    return m_oGatePosition;
}

const Toshi::TVector2& ASafariPath::GetGateExitPosition()
{
    return m_oGateExitPosition;
}

bool ASafariPath::MustCreateGate()
{
    return m_bMustCreateGate;
}

int ASafariPath::GetLengthInUIBlocks()
{
    return m_iLengthInUIBlocks;
}

unsigned int ASafariPath::GetLastKnownDirection()
{
    return m_uiLastKnownDirection;
}

bool ASafariPath::DirectionIsNonDiagonal(const int& direction)
{
    if (direction == 1 || direction == 3 || direction == 7 || direction == 5)
        return false;
    return true;
}

bool ASafariPath::GateList_IsEmpty()
{
    if (!m_oGates.IsEmpty())
        return false;
    return true;
}

Toshi::TVector2 ASafariPath::GateList_GetCurrent()
{
    return m_pCurrentGate->m_oPosition;
}

bool ASafariPath::GateList_Pop()
{
    if (m_pCurrentGate)
        m_pCurrentGate = m_pCurrentGate->Next();
    return m_pCurrentGate == m_oGates.End();
}

AWallUnitNode* ASafariPath::GetWall(unsigned int x, unsigned int y)
{
    return g_8500a8->GetWall(x, y, (eWallDirEnum)0, true);
}

// Directions 0-7 go round the compass: a path may only turn to a neighbouring direction.
bool ASafariPath::ValidateDirection(unsigned int from, unsigned int to)
{
    if (from > 7 || from == to)
    {
        return true;
    }
    if (from == 7)
    {
        if (to == 0 || to == 6)
        {
            return true;
        }
        return false;
    }
    if (from == 0)
    {
        if (to == 7 || to == 1)
        {
            return true;
        }
        return false;
    }
    if (to == from + 1 || to == from - 1)
    {
        return true;
    }
    return false;
}

// Is the fence at this node of the path on the side that the path runs along?
bool ASafariPath::MoveToFenceValid(ASafariPathNode* node, const int& direction, const int& index)
{
    if (!DirectionIsNonDiagonal(node->m_aiDirections[index]))
    {
        return false;
    }
    if (node->m_aiDirections[index] != GetDirectionPerpendicularToFence(node->m_aoNextPositions[index], node->m_aoNextPositions[index] - node->m_oPosition))
    {
        return false;
    }
    if (node->m_aiDirections[index] != direction)
    {
        return false;
    }
    return true;
}
