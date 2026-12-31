// AUnitHatcheryDialog: construction (the fields, the widgets and the preview of the chosen dinosaur).
// The original has local out-of-line copies of the string assignment and destructors in this file
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "UnitsClasses.h"
#include "PGUIDialog.h"
#include "TLightingNode.h"
#include "TMath.h"
#include "TSystem.h"

// The shown name of a dinosaur class, for the "Category" field.  name: guess
static void __stdcall TranslateCategory(const PPropertyValue& category, PPropertyValue& name)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    name = locale->Get(ADinoConstants::DinoClassNames[category.GetInteger()]);
}

AUnitHatcheryDialog::AUnitHatcheryDialog()
    : AUnitBuildingDialog("AUnitHatcheryDialog"),
      m_pShownDino(0)
{
    Toshi::TSystem::GetCStringPool();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    AUnitFactoryUnitType* type = AUnitManager::GetSingleton()->GetUnitFactory()->GetUnitType(Toshi::TSystem::GetCStringPool()->Get("hatchery"));
    SetUnitType(type);

    // The names of the numbers 0 to 5, for the "Number" field (TranslateNumber)
    for (int i = 0; i <= 5; i++)
    {
        char number[4];
        Toshi::TSystem::StringIntToString(i, number, 10);
        sm_aoNumberNames[i] = locale->GetTemporary(Toshi::TWString(number));
    }

    m_oFields.InsertTail(new ADialogCycleField("Category", TranslateCategory));
    m_oFields.InsertTail(new ADialogCycleField("Species"));
    m_oFields.InsertTail(new ADialogSliderField("Number", 0.0f, 5.0f, 1.0f, 0));
    m_oFields.InsertTail(new ADialogSliderField("Progress", 0.0f, 1.0f, 0.0f, 0));
    m_oFields.InsertTail(new ADialogSliderField("DinoRating", 0.0f, 5.0f, 0.5f, 0));

    m_pDinoInfoPanel = m_pDialog->FindNamedChild("DinoInfoPanel");
    m_pDinoCost = m_pDialog->FindNamedChild("DinoCost");
    m_pDinoDNA = m_pDialog->FindNamedChild("DinoDNA");
    m_pDinoLifespan = m_pDialog->FindNamedChild("DinoLifespan");
    m_pDinoPopulation = m_pDialog->FindNamedChild("DinoPopulation");
    m_pPreview = m_pDialog->FindNamedChild("Preview");
    m_pDinoRating = m_pDialog->FindNamedChild("DinoRating");
    m_pProgress = m_pDialog->FindNamedChild("Progress");
    m_pSpeciesLabel = m_pDialog->FindNamedChild("SpeciesLabel");
    m_pDinoCost->SetParameter(0, locale->GetVolatile(L""));
    m_pDinoDNA->SetParameter(0, locale->GetVolatile(L""));
    m_pDinoLifespan->SetParameter(0, locale->GetVolatile(L""));
    m_pDinoPopulation->SetParameter(0, locale->GetVolatile(L""));

    // The preview is lit like the park
    AGUIRenderModel* model = new AGUIRenderModel(false, true);
    m_pRenderObject = model;
    model->SetViewAngle(Toshi::TMath::PI / 180.0f * 30.0f);
    Toshi::TLightingNode* scene = g_oTheApp.GetRootTask()->GetGameController()->GetSceneGraphGroup(1);
    m_pRenderObject->GetLight(0)->SetAmbientColour(scene->GetAmbientColour());
    m_pRenderObject->GetLight(0)->SetLightDirectionMatrix(scene->GetLightDirectionMatrix());
    m_pRenderObject->GetLight(0)->SetLightColourMatrix(scene->GetLightColourMatrix());
    m_pPreview->AddWidget(m_pRenderObject, false);
    m_oFlushListener.Connect(&g_oTheApp.GetRootTask()->GetGameController()->GetFlushDinosaurModelsEmitter(), this, OnFlushDinosaurModelsResponse, 0);
}
