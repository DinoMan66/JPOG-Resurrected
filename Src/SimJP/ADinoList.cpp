// ADinoList: the list of dinosaur species and their populations.
#include "ADinoList.h"
#include "ARandVector.h"
#include "TNewDelete.h"

extern int g_8c54c0;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinoList)

bool ADinoList::AtMaximumDinoCapacity() const
{
    return GetMaxDinoPop() <= m_iDinoPop;
}

int ADinoList::GetDinoPopForClass(ADinoConstants::DinoClass dinoClass) const
{
    return m_aiDinoPopForClass[dinoClass];
}

void ADinoList::CheatGiveValidInitialDNA()
{
    CheatGiveValidDNA(50);
}

void ADinoList::CheatGiveValidFullDNA()
{
    CheatGiveValidDNA(100);
}

void ADinoList::CheatGiveAllFullDNA()
{
    CheatGiveAllDNA(100);
}

void ADinoList::CheatGiveAllInitialDNA()
{
    CheatGiveAllDNA(g_8c5548);
}

void ADinoList::ProcessDNAItem(ADNAItem& item)
{
    m_aDinoInfo[item.GetDinoIndex()].AddCRP(item.GetCRP());
}

// Orders dinosaur types by their localised names
int ADinoList::DinoCompareName(const ADinoInfo* a, const ADinoInfo* b)
{
    return a->GetScreenName().GetLocalisedString().Compare(b->GetScreenName().GetLocalisedString(), -1);
}

int ADinoList::DinoCompareNameReverse(const ADinoInfo* a, const ADinoInfo* b)
{
    return -DinoCompareName(a, b);
}

int ADinoList::GetDinoPopForGroup(ADinoConstants::DinoClassSizeGroup group) const
{
    switch (group)
    {
    case 0:
        return m_aiDinoPopForClass[0] + m_aiDinoPopForClass[2];
    case 1:
        return m_aiDinoPopForClass[1] + m_aiDinoPopForClass[3];
    default:
        return 0;
    }
}

int ADinoList::GetDinoPopForGroup(ADinoConstants::DinoClassEatGroup group) const
{
    switch (group)
    {
    case 0:
        return m_aiDinoPopForClass[0] + m_aiDinoPopForClass[1];
    case 1:
        return m_aiDinoPopForClass[2] + m_aiDinoPopForClass[3];
    default:
        return 0;
    }
}

int ADinoList::GetMaxDinoPop() const
{
    return g_8c54c0;
}

void ADinoList::Create()
{
    LoadDinoList();
}

int __stdcall ADinoList::DinoCompareWorthReverse(ADinoInfo const* a, ADinoInfo const* b)
{
    return -(a->m_uiRating - b->m_uiRating);
}

int __stdcall ADinoList::DinoCompareWorth(ADinoInfo const* a, ADinoInfo const* b)
{
    return a->m_uiRating - b->m_uiRating;
}

void ADinoList::SetDNA(const Toshi::TPCString& name, int dna)
{
    int index = FindDinosaur(name);
    if (index != -1)
        m_aDinoInfo[index].SetDNA(dna);
}

// A new dinosaur appears at the origin facing along x
AUnit* ADinoList::SpawnNewDinosaur(int type)
{
    return SpawnNewDinosaur(type, Toshi::TVector3::VEC_ZERO, Toshi::TVector3::VEC_POSX);
}

int ADinoList::GetNumIncompleteDinoTypes() const
{
    // species chosen for the park whose DNA is not complete yet
    int count = 0;
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        if (m_aDinoInfo[i].IsSelectedSet() && m_aDinoInfo[i].GetDNALevel() < 100)
        {
            count++;
        }
    }
    return count;
}

int ADinoList::GetNumCanCreateDinoTypes() const
{
    // species with enough DNA (50%) to be hatched
    int count = 0;
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        if (!m_aDinoInfo[i].IsSpecial() && m_aDinoInfo[i].GetDNALevel() >= 50)
        {
            count++;
        }
    }
    return count;
}

int ADinoList::GetRandomDinoType()
{
    ARandVector<int> choice(40);
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        choice.Add(!m_aDinoInfo[i].m_uiSpecial && m_aDinoInfo[i].m_cAmountDNA >= 50 ? 1 : 0);
    }
    return choice.f4c93f0();
}
