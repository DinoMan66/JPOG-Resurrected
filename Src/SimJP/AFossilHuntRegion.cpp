// AFossilHuntRegion: one region of the fossil hunting map.
#include "AFossilHuntRegion.h"
#include "TNewDelete.h"
#include "TSystem.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AFossilHuntRegion)

AFossilHuntRegion::AFossilHuntRegion()
{
}

void __stdcall AFossilHuntRegion::ConvertTextureName(Toshi::TCString& name)
{
    int slash = name.Find('/', 0);
    if (slash != -1)
    {
        name[slash] = '_';
    }
    int extension = name.Length() - 4;
    if (name[extension] == '.')
    {
        name.Truncate(extension);
    }
    if (Toshi::TSystem::StringCompare(name.GetString(0), "Fosl", 4) == 0)
    {
        name.Format("Fsl%s", name.GetString(4));
    }
}
