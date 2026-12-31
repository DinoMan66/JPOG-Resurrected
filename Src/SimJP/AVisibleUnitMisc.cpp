// AVisibleUnit: components and the scene graph.
#include "AActiveUnit.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitNNPerception.h"
#include "TNewDelete.h"

void AVisibleUnit::GetComponents(const Toshi::TPCString&, Toshi::TNodeList<Toshi::TNodeWrapper<AUnitComponent> >&)
{
}

bool AVisibleUnit::OnCreate()
{
    AUnit::OnCreate();
    LoadAnimationModels(0);
    if (m_pAnimatableObject)
    {
        m_pAnimatableObject->SetVisible(true);
    }
    LoadBreakPointDataFromIni();
    SetAnimBreakpoints();
    bool sharedNetwork = false;
    unsigned int flags;
    if (m_pTypeInfo->GetUnitAttribute(flags, "UnitFlags", "Flags") == true)
    {
        sharedNetwork = (flags & 0x400000) ? true : false;
    }
    m_pNNPerception = new AUnitNNPerception;
    m_pNNPerception->Create(m_pTypeInfo->GetName(), sharedNetwork);
    InitialLoadSteeringObject(GetSteerClass());
    SetSpeedMode(static_cast<SetModeType>(0), 1.0f, false);
    LoadINX();
    CreateCollisionGeom();
    return true;
}
