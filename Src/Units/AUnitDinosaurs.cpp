// Dinosaur unit classes that add only boilerplate on top of AUnitDinosaur.
#include "UnitsClasses.h"

static AAnimFnPtrWrapper s_oAlbertoRipCallback = { &AVisibleUnit::RipUnitAttach };
static AAnimFnPtrWrapper s_oCeratoRipCallback = { &AVisibleUnit::RipUnitAttach };

AUnitAlberto::AUnitAlberto()
{
}

AUnitAlberto::~AUnitAlberto()
{
}

bool AUnitAlberto::OnCreate()
{
    m_unk164 |= 0x10002000;
    return AUnitDinosaur::OnCreate();
}

// The unit uses the files of the Ceratosaurus and the flocking of the Gallimimus
void AUnitAlberto::OnLoadBehaviour()
{
    AUnitBehaviourMgr* behaviours = m_pUnitManager->GetBehaviourManager();
    LoadGenericBehaviours(GENERIC_BEHAVIOURS_CARNIVORE, Toshi::TCString(GetTypeInfo()->GetName()));
    behaviours->LoadBehaviourCallable(Toshi::TCString("Data/Units/Win/CeraEat.fsm"), Toshi::TCString("CeratoEat"));
    behaviours->LoadBehaviourCallable(Toshi::TCString("Data/Units/Win/CeraFenc.fsm"), Toshi::TCString("CeratoFence"));
    behaviours->LoadBehaviour(Toshi::TCString(GetTypeInfo()->GetName()), Toshi::TCString("Data/Units/Win/DinoFSM/H_Flee.fsm"),
                              Toshi::TCString("HGenFlee"), 11);
    behaviours->LoadBehaviour(Toshi::TCString(GetTypeInfo()->GetName()), Toshi::TCString("Data/Units/Win/CeraHngr.fsm"),
                              Toshi::TCString("CeratoHunger"), 5);
    behaviours->LoadBehaviour(Toshi::TCString(GetTypeInfo()->GetName()), Toshi::TCString("Data/Units/Win/GaliFlck.fsm"),
                              Toshi::TCString("GalliFlock"), 20);
    m_pBehaviour = new AUnitBehaviour;
    m_pBehaviour->Create(this);
}

// Two breakpoints call RipUnitAttach: one in the "lo_lp" animation, and one with the swallowing animation in "chew_lp"
void AUnitAlberto::SetAnimBreakpoints()
{
    AAnimBreakpoint breakpoint;
    AParams params;
    if (m_pAnimatableObject == 0)
    {
        return;
    }
    params.SetNumParams(5);
    params.SetParam(0, AParam(true));
    params.SetParam(1, AParam("al_st"));
    params.SetParam(2, AParam("meatpce"));
    params.SetParam(3, AParam(0.9f));
    params.SetParam(4, AParam(true));
    breakpoint.SetBPData(0, 1.2f, params, s_oAlbertoRipCallback);
    m_pAnimatableObject->AddAnimBreakpoint(static_cast<OBJECT_ANIM_STATES>(7), Toshi::TCString("lo_lp"), &breakpoint);
    params.SetParam(0, AParam(false));
    params.SetParam(1, AParam("al_swld"));
    breakpoint.SetBPData(0, 1.0f / 30.0f, params, s_oAlbertoRipCallback);
    m_pAnimatableObject->AddAnimBreakpoint(static_cast<OBJECT_ANIM_STATES>(4), Toshi::TCString("chew_lp"), &breakpoint);
}

AUnitCerato::AUnitCerato()
{
}

AUnitCerato::~AUnitCerato()
{
}

bool AUnitCerato::OnCreate()
{
    m_unk164 |= 0x2000;
    return AUnitDinosaur::OnCreate();
}

// The unit uses the files of the Ceratosaurus itself and the flocking of the Gallimimus
void AUnitCerato::OnLoadBehaviour()
{
    AUnitBehaviourMgr* behaviours = m_pUnitManager->GetBehaviourManager();
    LoadGenericBehaviours(GENERIC_BEHAVIOURS_CARNIVORE, Toshi::TCString(GetTypeInfo()->GetName()));
    behaviours->LoadBehaviourCallable(Toshi::TCString("Data/Units/Win/CeraEat.fsm"), Toshi::TCString("CeratoEat"));
    behaviours->LoadBehaviourCallable(Toshi::TCString("Data/Units/Win/CeraFenc.fsm"), Toshi::TCString("CeratoFence"));
    behaviours->LoadBehaviour(Toshi::TCString(GetTypeInfo()->GetName()), Toshi::TCString("Data/Units/Win/DinoFSM/H_Flee.fsm"),
                              Toshi::TCString("HGenFlee"), 11);
    behaviours->LoadBehaviour(Toshi::TCString(GetTypeInfo()->GetName()), Toshi::TCString("Data/Units/Win/CeraHngr.fsm"),
                              Toshi::TCString("CeratoHunger"), 5);
    behaviours->LoadBehaviour(Toshi::TCString(GetTypeInfo()->GetName()), Toshi::TCString("Data/Units/Win/GaliFlck.fsm"),
                              Toshi::TCString("GalliFlock"), 20);
    m_pBehaviour = new AUnitBehaviour;
    m_pBehaviour->Create(this);
}

// Two breakpoints call RipUnitAttach: one in the "lo_lp" animation, and one with the swallowing animation in "chew_lp"
void AUnitCerato::SetAnimBreakpoints()
{
    AAnimBreakpoint breakpoint;
    AParams params;
    if (m_pAnimatableObject == 0)
    {
        return;
    }
    params.SetNumParams(5);
    params.SetParam(0, AParam(true));
    params.SetParam(1, AParam("ce_st"));
    params.SetParam(2, AParam("meatpce"));
    params.SetParam(3, AParam(0.5f));
    params.SetParam(4, AParam(true));
    breakpoint.SetBPData(0, 1.0333333f, params, s_oCeratoRipCallback);
    m_pAnimatableObject->AddAnimBreakpoint(static_cast<OBJECT_ANIM_STATES>(7), Toshi::TCString("lo_lp"), &breakpoint);
    params.SetParam(0, AParam(false));
    params.SetParam(1, AParam("ce_swld"));
    breakpoint.SetBPData(0, 1.0f / 30.0f, params, s_oCeratoRipCallback);
    m_pAnimatableObject->AddAnimBreakpoint(static_cast<OBJECT_ANIM_STATES>(4), Toshi::TCString("chew_lp"), &breakpoint);
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitAlberto)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitCerato)
