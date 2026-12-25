// AVisWasteComponent: small functions.
#include "AComponentClasses.h"
#include "AVisitorInterface.h"

bool AVisWasteComponent::IsPathAllowed(const AUnit& unit, int path)
{
    if (unit.IsA(AVisitorInterface::m_sClass))
    {
        switch (path)
        {
        case 0:
            return static_cast<const AVisitorInterface&>(unit).IsVisitorMale() ? true : false;
        case 1:
            return !static_cast<const AVisitorInterface&>(unit).IsVisitorMale();
        }
    }
    return true;
}

int AVisWasteComponent::GetPathCodeForName(const Toshi::TPCString& name)
{
    int code = -1;
    if (name->CompareNoCase("MaleOnly", -1) == 0)
    {
        code = 0;
    }
    else if (name->CompareNoCase("FemaleOnly", -1) == 0)
    {
        code = 1;
    }
    else if (name->CompareNoCase("Toilet", -1) == 0)
    {
        code = 2;
    }
    return code;
}
