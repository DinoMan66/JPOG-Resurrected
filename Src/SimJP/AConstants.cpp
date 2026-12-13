// AConstants: the game wide tuning constants.
#include "AConstants.h"
#include "TNewDelete.h"

int AConstants::GetIntConstant(AConstantTypes::eIntConstants constant)
{
    return ms_aiIntConstants[constant];
}

float AConstants::GetFloatConstant(AConstantTypes::eFloatConstants constant)
{
    return ms_afFloatConstants[constant];
}

int AConstants::ms_aiIntConstants[0x400];
float AConstants::ms_afFloatConstants[0x400];

const Toshi::TVector3& __stdcall AConstants::GetVector3Constant(AConstantTypes::eVector3Constants constant)
{
    return m_aVector3Constants[constant];
}

AConstants::~AConstants()
{
}

AConstants::AConstants()
{
}
