// AUnitTornado: throwing a unit out.
#include "UnitsClasses.h"
#include "TScheduler.h"

// Gives a unit its speed when it leaves the tornado, and kills it.
void AUnitTornado::InitUnitForFling(AUnitNode& node, bool b)
{
    node.f10027f20(m_pSteer->GetPosition(), g_oTheApp.GetRootTask()->GetScheduler()->GetCurrentTimeDelta());
    node.m_unk0C = 0.0f;
    node.m_unk34.Set(node.m_oDirection.z, node.m_oDirection.y, node.m_oDirection.x);
    node.m_unk34.z = -node.m_unk34.z;
    node.m_unk40 = node.m_oDirection;
    node.m_unk28 = node.m_unk34;
    if (b)
    {
        node.m_unk28.Multiply(10.0f);
        node.m_unk34.Multiply(1.7f);
        node.m_unk34.y = -4.0f;
    }
    else
    {
        node.m_unk28.Multiply(30.0f);
        node.m_unk34.Multiply(5.0f);
        node.m_unk34.y = -4.0f;
    }
    node.m_oUnit->m_pUnit->HurtUnit(DAMAGE_INFINITE, static_cast<AUnit::UnitHurtType>(9), this);
    AParkManager::GetParkInfo()->HaveHadTornadoFatality();
}
