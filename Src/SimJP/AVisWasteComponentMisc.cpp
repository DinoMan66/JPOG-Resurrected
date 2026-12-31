// AVisWasteComponent: small functions.
#include "AComponentClasses.h"
#include "AVisitorInterface.h"
#include "ACommonBuildingComponent.h"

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

void AVisWasteComponent::UnitExitedPath(AUnit& unit, int path)
{
    if (!unit.IsDying() && unit.IsVisitor() && path == 2)
    {
        AVisitorInterface& visitor = static_cast<AVisitorInterface&>(unit);
        ChargeFee(visitor);
        AddVisitorDirtiness();
        float satisfaction = visitor.VisitorAcceptsDriveBuildingAttraction(*this, static_cast<AVisitorInterface::VisitorDrive>(1), 1.0f);
        GetCommonBuildingComponent()->AddSatChange(satisfaction);
    }
}
