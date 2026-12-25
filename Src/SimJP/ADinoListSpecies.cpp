// ADinoList: counting, saving and creating dinosaurs.
#include "ADinoList.h"
#include "AParkManager.h"
#include "AParkStatistics.h"
#include "ASaveData.h"
#include "AUnitDinosaur.h"
#include "AUnitManager.h"
#include "TNewDelete.h"

ADinoList::ADinoList()
    : m_iNumDinoTypes(0), m_iDinoPop(0)
{
    for (int i = 0; i < 4; i++)
    {
        m_aiDinoPopForClass[i] = 0;
    }
}

bool ADinoList::Serialise(ASaveData& data)
{
    data.PutValue("NumDinoTypes", m_iNumDinoTypes);
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        data.f600190(&m_aDinoInfo[i]);
    }
    return true;
}

bool ADinoList::Deserialise(ASaveData& data)
{
    data.GetValue("NumDinoTypes", m_iNumDinoTypes);
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        data.f600100(&m_aDinoInfo[i]);
    }
    return true;
}

int ADinoList::GetTotalDNALevelOfAllDinos() const
{
    int total = 0;
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        total += m_aDinoInfo[i].m_cAmountDNA;
    }
    return total;
}

int ADinoList::FindDinosaur(const Toshi::TPCString& name)
{
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        if (m_aDinoInfo[i].m_oTypeName->CompareNoCase(name->GetString(0), -1) == 0)
        {
            return i;
        }
    }
    return -1;
}

AUnit* ADinoList::SpawnNewDinosaur(int type, const Toshi::TVector3& position, const Toshi::TVector3& facing)
{
    Toshi::TPCString typeName(m_aDinoInfo[type].m_oTypeName);
    return AUnitManager::GetUnitManager()->CreateUnit(typeName, position, facing);
}

void ADinoList::HaveDestroyedDinosaur(AUnit* unit)
{
    ADinoInfo& info = m_aDinoInfo[static_cast<AUnitDinosaur*>(unit)->GetDinoIndex()];
    ADinoConstants::DinoClass dinoClass = info.GetDinoClass();
    m_iDinoPop--;
    m_aiDinoPopForClass[dinoClass]--;
    info.DecreasePopulation(1);
}

void ADinoList::CheatGiveAllDNA(int amount)
{
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        m_aDinoInfo[i].PutInSelectedSet();
        m_aDinoInfo[i].SetDNA(amount);
    }
}

void ADinoList::CheatGiveValidDNA(int amount)
{
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        if (m_aDinoInfo[i].IsSelectedSet())
        {
            m_aDinoInfo[i].SetDNA(amount);
        }
    }
}

// Puts the smallest species first. The second function decides between species that the first one finds equal.
void ADinoList::SortDinoArray(Toshi::TArray<int>& types, int (__stdcall *compare)(const ADinoInfo*, const ADinoInfo*),
                              int (__stdcall *compareEqual)(const ADinoInfo*, const ADinoInfo*))
{
    int count = types.Count();
    for (int i = 0; i < count; i++)
    {
        int smallest = i;
        const ADinoInfo* smallestInfo = &m_aDinoInfo[types[i]];
        for (int j = i + 1; j < count; j++)
        {
            const ADinoInfo* info = &m_aDinoInfo[types[j]];
            int result = compare(info, smallestInfo);
            if (result == 0 && compareEqual)
            {
                result = compareEqual(info, smallestInfo);
            }
            if (result < 0)
            {
                smallestInfo = info;
                smallest = j;
            }
        }
        if (smallest != i)
        {
            int type = types[i];
            types[i] = types[smallest];
            types[smallest] = type;
        }
    }
}

inline int ADinoList::GetNumExistingPopulationDinoTypes() const
{
    int count = 0;
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        if (m_aDinoInfo[i].m_ucPopulation > 0)
        {
            count++;
        }
    }
    return count;
}

void ADinoList::RefreshDinoSpeciesCounts()
{
    AParkManager::GetParkStats()->SetStatistic(static_cast<AParkStatistics::StatisticType>(10), GetNumExistingPopulationDinoTypes());
}

int ADinoList::GetTotalDinoStarRatingInPark()
{
    int total = 0;
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        if (m_aDinoInfo[i].m_ucPopulation > 0)
        {
            total += m_aDinoInfo[i].GetWorth();
        }
    }
    return total;
}

void ADinoList::UnloadAllModels()
{
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        m_aDinoInfo[i].UnloadModel();
    }
}
