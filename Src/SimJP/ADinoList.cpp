// ADinoList: the list of dinosaur species and their populations.
#include "ADinoList.h"
#include "TNewDelete.h"

extern int g_8c54c0;

TOSHI_DEFINE_CLASS_FUNCTIONS(ADinoList)

const ADinoInfo* ADinoList::GetDinoInfo(int index) const
{
    return &m_aDinoInfo[index];
}

bool ADinoList::AtMaximumDinoCapacity() const
{
    return GetMaxDinoPop() <= m_iDinoPop;
}

int ADinoList::GetDinoPopForClass(ADinoConstants::DinoClass dinoClass) const
{
    return m_aiDinoPopForClass[dinoClass];
}

int ADinoList::GetDinoPop() const
{
    return m_iDinoPop;
}

int ADinoList::GetNumDinoTypes() const
{
    return m_iNumDinoTypes;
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
    m_aDinoInfo[item.m_iDinoIndex].AddCRP(item.m_iCRP);
}

int ADinoList::DinoCompareNameReverse(const ADinoInfo* a, const ADinoInfo* b)
{
    return -DinoCompareName(a, b);
}

int ADinoList::GetDinoPopForGroup(ADinoConstants::DinoClassSizeGroup group) const
{
    if (group == 0)
    {
        return m_aiDinoPopForClass[0] + m_aiDinoPopForClass[2];
    }
    if (group == 1)
    {
        return m_aiDinoPopForClass[1] + m_aiDinoPopForClass[3];
    }
    return 0;
}

int ADinoList::GetDinoPopForGroup(ADinoConstants::DinoClassEatGroup group) const
{
    if (group == 0)
    {
        return m_aiDinoPopForClass[0] + m_aiDinoPopForClass[1];
    }
    if (group == 1)
    {
        return m_aiDinoPopForClass[2] + m_aiDinoPopForClass[3];
    }
    return 0;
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
