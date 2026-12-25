// ATarget (SimJP.exe): constructor and destructor, kept apart from the class factories in ATarget.cpp so that they call
// the constructor out of line, as the original does.
#define TVECTOR_IMPLICIT_COPY
#include "ATarget.h"

ATarget::ATarget()
    : m_oPosition(Toshi::TVector3::VEC_ZERO), m_oDirection(Toshi::TVector3::VEC_POSX), m_oUnk3C(Toshi::TVector3::VEC_ZERO),
      m_bTargetIsUnit(false), m_iTargetType(0), m_pTargetController(0)
{
}

ATarget::~ATarget()
{
}
