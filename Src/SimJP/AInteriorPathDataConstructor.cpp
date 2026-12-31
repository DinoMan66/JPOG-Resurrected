// AInteriorPathData: the starting values of a path.
#include "AInteriorPath.h"
#include "TNewDelete.h"

AInteriorPathData::AInteriorPathData()
    : m_pAnimation(0), m_iAnimation(-1), m_iBone(-1), m_fUserSpacing(0.3f), m_fQueueSpacing(0.3f), m_usFlags(0), m_ucMaxUsers(0), m_cNumNextPaths(0), m_unk24(-1),
      m_cEndExitIndex(-1), m_cNetworkIndex(0), m_cAnimationIndex(-1), m_cAnimationPathCode(-1), m_cSharedPathIndex(-1), m_iStartExitIndex(-1), m_iPathIndex(0)
{
    for (int i = 0; i < 8; i++)
    {
        m_acNextPaths[i] = -1;
    }
}

AInteriorPathData::~AInteriorPathData()
{
}
