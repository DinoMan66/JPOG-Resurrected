// ADrivesEnumeration: the drives that move a dinosaur.
#include "ABehavoirSimLOD.h"

unsigned int __stdcall ADrivesEnumeration::GetLocaleID(unsigned char drive)
{
    return ms_auiLocaleIDs[drive];
}

const Toshi::TWString& __stdcall ADrivesEnumeration::GetName(unsigned char drive)
{
    return ms_aoNames[drive];
}
