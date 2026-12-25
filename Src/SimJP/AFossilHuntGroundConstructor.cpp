// AFossilHuntGround: constructor and destructor, apart from the class factories in AFossilHuntGround.cpp.
#include "AFossilHuntGround.h"
#include "AFossilHuntDigSite.h"
#include "TNewDelete.h"

AFossilHuntGround::AFossilHuntGround()
    : m_pBackground(0), m_ePeriod(static_cast<ADinoConstants::Period>(0)), m_eLocation(static_cast<ADinoConstants::Location>(0)), m_aChosenDinos(10),
      m_aOptionalDinos(10), m_unk54(10), m_bEnabled(false), m_bUnlocked(false), m_bLinkedToGroundSet(false), m_unk78(0), m_iUnlockCost(0),
      m_iMaterialLibary(26)
{
}

AFossilHuntGround::~AFossilHuntGround()
{
    m_oDigSites.DeleteAll();
    if (m_bUnlocked)
    {
        UndoUnlockGround();
    }
}
