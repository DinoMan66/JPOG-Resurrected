// Hatchery, its power box, and the jeep.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "UnitsClasses.h"
#include "TGUIWidget.h"
#include "TMath.h"

AUnitHatchery::AUnitHatchery()
{
}

AUnitHatchery::~AUnitHatchery()
{
}

bool AUnitHatchery::OnCreate()
{
    AUnitBuilding::OnCreate();
    return true;
}

void AUnitHatchery::OnDestroy()
{
    AUnitBuilding::OnDestroy();
}

void AUnitHatchery::OnPostCreate()
{
    AVisibleUnit::OnPostCreate();
    CreatePowerBoxUnit();
}

bool AUnitHatchery::IsSerialiseable()
{
    return true;
}

void AUnitHatchery::InitUIFlags(bool)
{
}

AUnitHatcheryPowerBox::AUnitHatcheryPowerBox()
{
}

AUnitHatcheryPowerBox::~AUnitHatcheryPowerBox()
{
}

bool AUnitHatcheryPowerBox::IsSerialiseable()
{
    return true;
}

// Only one kind of hurt (type 3) damages the power box. Once its health is gone the
// hatchery stops making dinosaurs.
void AUnitHatcheryPowerBox::HurtUnit(float amount, AUnit::UnitHurtType type, AUnit* attacker)
{
    if (type != 3)
    {
        return;
    }
    AUnitBuilding::HurtUnit(amount, type, attacker);
    ASoundManager* soundSystem = g_oTheApp.GetRootTask()->GetSoundSystem();
    int sound = soundSystem->PlaySound3D(0x2C4, m_pSteer->GetPosition());
    soundSystem->SetPitch(sound, 5.0f);
    if (GetCommonBuildingComponent()->m_iHealth < Toshi::TMath::FLOATEPSILON)
    {
        AHatcheryComponent* hatchery = (AHatcheryComponent*)GetMasterBuilding()->GetComponentExactly(AHatcheryComponent::m_sClass);
        hatchery->SetDinoProductionEnabled(false);
    }
}

AUnitJeep::AUnitJeep()
{
}

AUnitJeep::~AUnitJeep()
{
}

void AUnitJeep::GetSceneGraphType(bool& flag, int& type)
{
    flag = true;
    type = 0;
}

AUnitCleanerDialog::AUnitCleanerDialog()
    : AUnitStaffDialog("AUnitCleanerDialog")
{
}

AUnitCleanerDialog::~AUnitCleanerDialog()
{
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitHatchery)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitHatcheryPowerBox)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitJeep)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitCleanerDialog)

bool AUnitHatchery::Serialise(ASaveData& data)
{
    AUnitBuilding::Serialise(data);
    AUnitManager::GetSingleton()->SerialiseUnitProxy(data, m_oPowerBox);
    return true;
}

// Older saves do not have the power box
bool AUnitHatchery::Deserialise(ASaveData& data)
{
    AUnitBuilding::Deserialise(data);
    if (data.GetClassVersionMajor(m_sClass) >= 2)
    {
        AUnitManager::GetSingleton()->DeserialiseUnitProxy(data, m_oPowerBox);
    }
    else
    {
        CreatePowerBoxUnit();
    }
    return true;
}

// The fields that show the chosen dinosaur are emptied before the dialog goes away
AUnitHatcheryDialog::~AUnitHatcheryDialog()
{
    if (m_pRenderObject != 0)
    {
        delete m_pRenderObject;
    }
    m_pDinoCost->SetParameter(0, Toshi::TLString());
    m_pDinoDNA->SetParameter(0, Toshi::TLString());
    m_pDinoLifespan->SetParameter(0, Toshi::TLString());
    m_pDinoPopulation->SetParameter(0, Toshi::TLString());
}

bool AUnitHatcheryDialog::OnActivate()
{
    AUnitBuildingDialog::OnActivate();
    g_oTheApp.GetRootTask()->GetRenderer()->AddRenderObject(m_pRenderObject, 0);
    UpdateFields();
    return true;
}

bool AUnitHatcheryDialog::OnDeactivate()
{
    g_oTheApp.GetRootTask()->GetRenderer()->RemoveRenderObject(m_pRenderObject);
    return AUnitBuildingDialog::OnDeactivate();
}

// The models of the dinosaurs are about to go away
bool __stdcall AUnitHatcheryDialog::OnFlushDinosaurModelsResponse(AUnitHatcheryDialog* dialog, AGameController*,
                                                                  AGameController::FlushDinosaurModelsEvent*)
{
    dialog->m_pRenderObject->Clear();
    dialog->m_pShownDino = 0;
    return true;
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitHatcheryDialog)
