// ABuildingAnimation: an animation a building plays; this base version does nothing.
#include "ABuildingAnimation.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ABuildingAnimation)

bool ABuildingAnimation::Serialise(ASaveData& data)
{
    return true;
}

bool ABuildingAnimation::Deserialise(ASaveData& data)
{
    return true;
}

void ABuildingAnimation::Update(float deltaTime)
{
}

bool ABuildingAnimation::DoesMatchAnimationName(const Toshi::TCString& name)
{
    return false;
}

void ABuildingAnimation::Play()
{
}

void ABuildingAnimation::Stop()
{
}

int ABuildingAnimation::GetPathCodeForName(Toshi::TPCString& name)
{
    return 0;
}

bool ABuildingAnimation::CanPathUserEnter(AUnit& user, int path)
{
    return true;
}

bool ABuildingAnimation::CanPathUserExit(AUnit& user, int path)
{
    return true;
}

void ABuildingAnimation::PathUserEnter(AUnit& user, int path)
{
}

void ABuildingAnimation::PathUserExit(AUnit& user, int path)
{
}

void ABuildingAnimation::SetLightingNode(Toshi::TLightingNode* node)
{
}

void ABuildingAnimation::OnRenderChange(bool visible)
{
}

int ABuildingAnimation::GetLocatorID()
{
    return m_iLocatorID;
}

const AUnitBuilding& ABuildingAnimation::GetOwnerBuilding() const
{
    return *reinterpret_cast<AUnitBuilding*>(m_pOwnerProxy->m_pUnit);
}

AUnitBuilding& ABuildingAnimation::GetOwnerBuilding()
{
    return *reinterpret_cast<AUnitBuilding*>(m_pOwnerProxy->m_pUnit);
}

bool ABuildingAnimation::DoesSerialise()
{
    return false;
}
