// ADinoList: looking up a dinosaur.
#include "TNewDelete.h"
#include "ADinoList.h"
#include "TSystem.h"

int ADinoList::FindDinosaur(const char* name)
{
    return FindDinosaur(Toshi::TSystem::GetCStringPool()->Get(name));
}

// Every bit of the mask stands for one type of dinosaur. False when there is none
bool ADinoList::ExpandDinoMask(unsigned int mask, Toshi::TArray<int>& dinoTypes)
{
    bool found = false;
    dinoTypes.Clear();
    unsigned int bit = 1;
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        if (bit & mask)
        {
            dinoTypes.Add(i);
            found = true;
        }
        bit <<= 1;
    }
    return found;
}
