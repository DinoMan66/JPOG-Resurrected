// ADinoInfo: the research points, the selected set and the saved state.
#include "ADinoInfo.h"
#include "TRandom.h"
#include <stdio.h>
#include "AAnimationSystem.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASaveData.h"
#include "ASoundManager.h"
#include "AUnitFactoryUnitType.h"
#include "TMath.h"

extern AApplication g_oTheApp;

void ADinoInfo::AddCRP(int crp)
{
    m_iCRP += crp;
    int maxCRP = GetMaxCRP();
    m_iCRP = Toshi::TMath::Min(m_iCRP, maxCRP);
    UpdateDNAPercent();
}

void ADinoInfo::SetCRP(int crp)
{
    if (crp != m_iCRP)
    {
        m_iCRP = crp;
        m_iCRP = Toshi::TMath::Max(0, Toshi::TMath::Min(m_iCRP, GetMaxCRP()));
        UpdateDNAPercent();
    }
}

void ADinoInfo::PutInSelectedSet()
{
    if (!m_uiSelectedSet)
    {
        m_uiSelectedSet = 1;
        ASoundManager::GetInstance()->LoadSection(static_cast<ASample::SAMPLECLASS>(2), m_oTypeName->GetString(0));
    }
}

bool ADinoInfo::Serialise(ASaveData& save)
{
    save.PutValue("DinoTypeName", m_oTypeName);
    save.PutValue("DinoDNACRP", m_iCRP);
    int selected = m_uiSelectedSet;
    save.PutValue("Selected", selected);
    int exposed = m_uiExposed;
    save.PutValue("Exposed", exposed);
    save.PutValue("BeenInPark", m_bBeenInPark);
    m_oDNAMod.Serialise(save);
    return true;
}

bool ADinoInfo::Deserialise(ASaveData& save)
{
    RemoveFromSelectedSet();
    int version = save.GetClassVersionMajor(m_sClass);
    save.GetValue("DinoTypeName", m_oTypeName);
    LoadData(m_oTypeName);
    save.GetValue("DinoDNACRP", m_iCRP);
    int selected;
    save.GetValue("Selected", selected, 1);
    int exposed;
    save.GetValue("Exposed", exposed, 1);
    if (exposed)
    {
        m_uiExposed = 1;
    }
    if (version > 1)
    {
        save.GetValue("BeenInPark", m_bBeenInPark);
    }
    UpdateDNAPercent();
    m_oDNAMod.Deserialise(save);
    return true;
}

void ADinoInfo::PreCacheModel()
{
    AAnimationSystem* animationSystem = g_oTheApp.GetRootTask()->GetAnimationSystem();
    Toshi::TPCString modelName;
    m_pUnitTypeInfo->GetUnitAttribute(modelName, "Model", "Animations");
    if (!modelName.IsEmpty())
    {
        char path[] = "Data/Models/";
        Toshi::TCString fileName;
        fileName.Format("%s%s", path, modelName->GetString(0));
        m_unk3C = animationSystem->LoadModel(fileName);
    }
}

ADinoConstants::Location ADinoInfo::GetRandAcqLocation() const
{
    int chances[4];
    chances[0] = m_uiChanceLocation0;
    chances[1] = m_uiChanceLocation1;
    chances[2] = m_uiChanceLocation2;
    chances[3] = 100 - chances[0] - chances[1] - chances[2];
    int number = g_oTheApp.GetRootTask()->GetRandom().GetInt(1, 100);
    int location = 0;
    int total = chances[0];
    while (total < number)
    {
        location++;
        total += chances[location];
    }
    return static_cast<ADinoConstants::Location>(location);
}
