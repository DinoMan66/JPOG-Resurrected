// AVisitorTypeInfo
#define AVISITORTYPEINFO_FLAGS_NOT_INLINED
#include "AVisitorInterface.h"

AVisitorTypeInfo::AVisitorTypeInfo()
{
}

AVisitorTypeInfo::~AVisitorTypeInfo()
{
}

bool AVisitorTypeInfo::GetFlagConstant(AVisitorTypeInfo::FlagConstants flag) const
{
    return (m_ucFlags & flag) != 0;
}

AVisitorTypeInfo::VisitorExperienceType AVisitorTypeInfo::GetExperienceType() const
{
    return m_eExperienceType;
}

unsigned int AVisitorTypeInfo::GetFlags() const
{
    return m_ucFlags;
}
