// ASafariPath: one route of the safari rides.
#include "AWallManager.h"
#include "ASafariPath.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASafariPath)

bool ASafariPath::IsLast() const
{
    return m_iCurrent == m_iCount;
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
