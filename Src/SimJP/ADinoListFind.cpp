// ADinoList: looking up a dinosaur.
#include "ADinoList.h"
#include "TSystem.h"

int ADinoList::FindDinosaur(const char* name)
{
    return FindDinosaur(Toshi::TSystem::GetCStringPool()->Get(name));
}
