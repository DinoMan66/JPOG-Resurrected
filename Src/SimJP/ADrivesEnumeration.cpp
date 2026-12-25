// ADrivesEnumeration: the drives that move a dinosaur.
#include "ABehavoirSimLOD.h"

unsigned int __stdcall ADrivesEnumeration::GetLocaleID(unsigned char drive)
{
    return scm_auDrivesLocale[drive];
}

const Toshi::TWString& __stdcall ADrivesEnumeration::GetName(unsigned char drive)
{
    return scm_aDrives[drive];
}

unsigned char __stdcall ADrivesEnumeration::GetID(const Toshi::TWString& name)
{
    for (unsigned int i = 0; i < NUM_DRIVES; i++)
    {
        if (scm_aDrives[i].CompareNoCase(name, -1) == 0)
        {
            return static_cast<unsigned char>(i);
        }
    }
    return DRIVE_INVALID;
}
