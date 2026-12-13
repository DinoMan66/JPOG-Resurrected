// ABalloonSteer: the steering of the park balloon.
#include "ABalloonSteer.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ABalloonSteer)

float ABalloonSteer::GetSwayModifier() const
{
    return m_fSwayModifier;
}

float ABalloonSteer::GetRadius() const
{
    return 10.0f;
}

float ABalloonSteer::GetMaxHeight() const
{
    return -20.0f;
}

float ABalloonSteer::GetMinHeight() const
{
    return 0.0f;
}

bool ABalloonSteer::Imp_HasArrived() const
{
    return m_bArrived;
}

bool ABalloonSteer::Imp_Command_StandStill()
{
    Command_Hover();
    return true;
}
