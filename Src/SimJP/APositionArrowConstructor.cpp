// APositionArrow: construction.
#include "APositionArrow.h"
#include "AAnimatableObject.h"
#include "AAnimatableObjectCreateData.h"
#include "AApplication.h"
#include "AGameController.h"
#include "ARootTask.h"
#include "TFile.h"
#include "TNewDelete.h"
#include "TLightingNode.h"

extern AApplication g_oTheApp;

APositionArrow::APositionArrow()
    : m_pAnimObject(0),
      m_oPosition(Toshi::TVector2::VEC_ZERO),
      m_fTerrainHeightOffset(2.0f),
      m_unk14(0.0f),
      m_unk18(0.0f),
      m_fWaveFreq(4.0f),
      m_fWaveAmplitude(1.5f)
{
    AAnimatableObjectCreateData data;
    Toshi::TCString fileName = Toshi::TFile::ConcatPath("Data/Models/", "arrow");
    data.SetModelName(fileName);
    Toshi::TLightingNode* sceneGroup = g_oTheApp.GetRootTask()->GetGameController()->GetSceneGraphGroup(3);
    m_pAnimObject = new AAnimatableObject;
    data.m_eFadeType = static_cast<AFadeDist::Type>(9);
    m_pAnimObject->Create(data, sceneGroup);
    m_pAnimObject->SetRender(false, false);
    m_pAnimObject->SetScaleDirect(3.5f);
}
