// AVisBalloonComponent: buying a balloon.
#include "AVisBalloonComponent.h"

void AVisBalloonComponent::OnPostCreate()
{
    if (m_iBalloonState != 0 && !m_oBalloon.IsValid())
    {
        SpawnBalloon();
    }
}
