// AEnclosureAnalyser: what the unit sees around it.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AEnclosureAnalyser.h"
#include "TMath.h"
#include "AUnitFactoryUnitType.h"
#include "ADinoInfo.h"
#include "ADNAManager.h"
#include "ADinoList.h"
#include "AParkManager.h"
#include "ASaveData.h"
#include "ASteer.h"
#include "AUnitDinosaur.h"
#include "AUnitManager.h"
#include "TNewDelete.h"

extern const char* g_83dc60;        // "PInput_Size"

AEnclosureAnalyser::AEnclosureAnalyser()
    : m_fPerceptionRadius(0.0f), m_fPerceptionRefreshTime(0.0f), m_fLocalTerrainScore(0.0f), m_iNameModifier(-1), m_ucFlags(0), m_unk5C(0),
      m_unk60(0.0f), m_iNumEventTexts(0), m_unk78(0.0f)
{
    m_aiDinoEraCounts[0] = 0;
    m_aiDinoEraCounts[1] = 0;
    m_oActionListener.Connect(&AUnitManager::GetUnitManager()->GetUnitActionEmitter(), this, OnAUnitActionEvent, 0);
    for (int i = 0; i < 4; i++)
    {
        m_aucClassCounts[i] = 0;
    }
}

AEnclosureAnalyser::~AEnclosureAnalyser()
{
    m_oActionListener.Disconnect();
}

bool AEnclosureAnalyser::Deserialise(ASaveData& data)
{
    m_oQualities.Deserialise(data);
    data.GetValue("PerceptionRadius", m_fPerceptionRadius);
    for (int i = 0; i < 4; i++)
    {
        int classCount;
        data.GetValue("ClassIndividualCount", classCount);
        m_aucClassCounts[i] = classCount;
    }
    data.GetValue("PerceptionRefreshTime", m_fPerceptionRefreshTime);
    data.GetValue("LocalTerrainScore", m_fLocalTerrainScore);
    data.GetValue("m_fMinQualityValue", m_fMinQualityValue);
    AUnitManager::GetUnitManager()->DeserialiseUnitProxy(data, m_oOwnerProxy);
    int version = data.GetClassVersionMajor(m_sClass);
    if (version >= 2)
    {
        data.GetValue("DinoEraCount", m_aiDinoEraCounts, 2);
        if (version > 2)
        {
            data.GetValue("PerceptionDirection", m_oPerceptionDirection);
            data.GetValue("NameModifier", m_iNameModifier);
            data.GetValue("Flags", m_ucFlags);
        }
    }
    if (version < 3)
    {
        m_ucFlags &= ~4;
    }
    m_unk78 = 0.0f;
    m_oLastEventText = Toshi::TLString();
    m_iNumEventTexts = 0;
    return true;
}

void AEnclosureAnalyser::GetClassSpeciesCount(int* const counts)
{
    counts[0] = 0;
    counts[1] = 0;
    counts[2] = 0;
    counts[3] = 0;
    unsigned int seen = m_oQualities.GetDinoSeenMask();
    ADinoList* dinosaurs = AParkManager::GetDNAManager()->GetDinoList();
    unsigned int mask = 1;
    int numDinoTypes = dinosaurs->GetNumDinoTypes();
    for (int i = 0; i < numDinoTypes; i++)
    {
        if (mask & seen)
        {
            counts[dinosaurs->GetDinoInfo(i)->GetDinoClass()]++;
        }
        mask <<= 1;
    }
}

int AEnclosureAnalyser::GetTotalWorthDinosaursDetected()
{
    ADinoList* dinosaurs = AParkManager::GetDNAManager()->GetDinoList();
    return dinosaurs->GetDinoInfo(0)->GetWorth() * m_aucClassCounts[0] + dinosaurs->GetDinoInfo(1)->GetWorth() * m_aucClassCounts[1]
        + dinosaurs->GetDinoInfo(2)->GetWorth() * m_aucClassCounts[2] + dinosaurs->GetDinoInfo(3)->GetWorth() * m_aucClassCounts[3];
}

void AEnclosureAnalyser::FixQualities(bool fix)
{
    if (fix)
    {
        m_ucFlags |= 1;
    }
    else
    {
        m_ucFlags &= ~1;
    }
    if (fix)
    {
        m_unk78 = 0.0f;
        m_oLastEventText = Toshi::TLString();
        m_iNumEventTexts = 0;
        m_oQualities.SetVisibleDinosaurs(0);
    }
}

bool AEnclosureAnalyser::Create(AUnit& unit, float perceptionRadius, float refreshTime)
{
    m_fPerceptionRadius = perceptionRadius;
    m_fMinQualityValue = refreshTime;
    m_oQualities.Smooth(1.0f, refreshTime);
    m_oOwnerProxy = unit.m_oProxy;
    if (!m_oOwnerProxy.IsValid())
    {
        return false;
    }
    return true;
}

void AEnclosureAnalyser::FindPerceivedUnits(AProxUnit*& units, unsigned int& count)
{
    AUnit* owner = m_oOwnerProxy->m_pUnit;
    units = AUnitManager::GetUnitManager()->VicinityHashCompare(owner->GetSteer().GetPosition(), m_fPerceptionRadius, count, false, 200,
        false, AUnitDinosaur::MatchIsLiveDinosaur);
}

float AEnclosureAnalyser::GetEventUnitSize(const AUnitManager::AUnitActionEvent& event) const
{
    if (event.m_pUnit)
    {
        float size;
        if (event.m_pUnit->GetTypeInfo()->GetUnitAttribute(size, g_83dc60, "PerceptionInputs") == true)
        {
            return size;
        }
    }
    return 0.0f;
}

// The highest score of the species whose bits are set
int AEnclosureAnalyser::GetBestDinoScore(unsigned int dinoFlags)
{
    int best = 0;
    ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
    unsigned int flag = 1;
    for (int i = 0; i < dinoList->GetNumDinoTypes(); i++, flag <<= 1)
    {
        if (dinoFlags & flag)
        {
            best = Toshi::TMath::Max<int>(best, dinoList->GetDinoInfo(i)->m_uiRating);
        }
    }
    return best;
}
