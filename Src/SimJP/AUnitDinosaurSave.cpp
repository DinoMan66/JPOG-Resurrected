// AUnitDinosaur: saving.
#include "AUnitDinosaur.h"
#include "ADinoList.h"
#include "ADNAManager.h"
#include "AParkManager.h"
#include "ASaveData.h"

bool AUnitDinosaur::Serialise(ASaveData& data)
{
    AActiveUnit::Serialise(data);
    data.StartSubSection("Dinos");
    data.PutValue("MaxSize", m_fMaxSize);
    data.PutValue("DNALevel", m_cDNA);
    data.PutValue("AgeCat", static_cast<unsigned int>(m_unk220));
    data.PutValue("Disease", m_uiDisease);
    data.PutValue("Severity", m_fSeverity);
    data.PutValue("NumVaccines", 7);
    for (int i = 0; i < 7; i++)
    {
        data.PutValue("VaccineEndTime", m_afVaccinationEndTime[i]);
    }
    data.PutValue("ExpScore", m_fKillExpScore);
    data.PutValue("Kills", m_iKillCount);
    data.PutValue("KillCause", m_uiKillCause);
    data.PutValue("Serum", m_uiCurrentSerum);
    data.PutValue("SerumEndTime", m_fSerumEndTime);
    m_oDNAMod.Serialise(data);
    m_ucDinoFlags &= ~0x20;
    data.PutValue("DinoFlags", m_ucDinoFlags);
    data.EndSubSection("Dinos");
    return true;
}

bool AUnitDinosaur::Deserialise(ASaveData& data)
{
    unsigned short version = data.GetClassVersionMajor(m_sClass);
    AActiveUnit::Deserialise(data);
    data.StartSubSection("Dinos");
    data.GetValue("MaxSize", m_fMaxSize);
    data.GetValue("DNALevel", m_cDNA);
    unsigned int age;
    data.GetValue("AgeCat", age);
    m_unk220 = age;
    data.GetValue("Disease", m_uiDisease);
    data.GetValue("Severity", m_fSeverity);
    int numVaccines;
    data.GetValue("NumVaccines", numVaccines);
    for (int i = 0; i < 7; i++)
    {
        data.GetValue("VaccineEndTime", m_afVaccinationEndTime[i]);
    }
    data.GetValue("ExpScore", m_fKillExpScore);
    data.GetValue("Kills", m_iKillCount);
    if (version > 0)
    {
        data.GetValue("KillCause", m_uiKillCause);
    }
    else
    {
        m_uiKillCause = 0;
    }
    data.GetValue("Serum", m_uiCurrentSerum);
    data.GetValue("SerumEndTime", m_fSerumEndTime);
    m_oDNAMod.Deserialise(data);
    if (version < 2)
    {
        if (!(GetVar(11) > 0.0f))
        {
            m_ucDinoFlags &= ~2;
            AParkManager::GetDNAManager()->GetDinoList()->HaveDestroyedDinosaur(this);
        }
    }
    else
    {
        data.GetValue("DinoFlags", m_ucDinoFlags);
        if (!(m_ucDinoFlags & 2))
        {
            AParkManager::GetDNAManager()->GetDinoList()->HaveDestroyedDinosaur(this);
        }
    }
    data.EndSubSection("Dinos");
    LoadBaseDriveRates();
    SetDNAModData(false);
    OnAgeChange(static_cast<EDINOAGECATEGORY>(0), static_cast<EDINOAGECATEGORY>(m_unk220));
    UpdateDinoSize();
    return true;
}
