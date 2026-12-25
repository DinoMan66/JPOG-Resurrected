// ARandomAnimations: the list of the animations and their update.
#include "ARandomAnimations.h"
#include "TNewDelete.h"

ARandomAnimations::ARandomAnimations(AAnimatableObject& object)
    : m_rObject(object)
{
}

ARandomAnimations::~ARandomAnimations()
{
}

void ARandomAnimations::Update(float deltaTime)
{
    for (Toshi::TNodeList<ARANode>::Iterator it = m_oNodes.Begin(); it != m_oNodes.End(); ++it)
    {
        it->Update(m_rObject, deltaTime);
    }
}
