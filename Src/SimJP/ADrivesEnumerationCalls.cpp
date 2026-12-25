// ADrivesEnumeration: a drive's number from the name in a behaviour file.
#include "ABehavoirSimLOD.h"

int __stdcall ADrivesEnumeration::GetDriveEnum(const char* name)
{
    Toshi::TWString wideName(name);
    return GetID(wideName);
}
