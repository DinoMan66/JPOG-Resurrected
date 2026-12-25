// APrimBox: a box used for collision.
#define TVECTOR_IMPLICIT_COPY
#include "APrimBox.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(APrimBox)

APrimBox::APrimBox()
    : APrim(PRIMTYPE_BOX), m_oSide(Toshi::TVector3::VEC_ZERO), m_oSideDiv2(Toshi::TVector3::VEC_ZERO)
{
}

APrimBox::APrimBox(const Toshi::TVector3& side)
    : APrim(PRIMTYPE_BOX)
{
    m_oSide = side;
    m_oSideDiv2 = side / 2.0f;
}

const Toshi::TVector3& APrimBox::GetSideDiv2() const
{
    return m_oSideDiv2;
}

const Toshi::TVector3& APrimBox::GetSide() const
{
    return m_oSide;
}

void APrimBox::Set(const Toshi::TVector3& side)
{
    m_oSide = side;
    m_oSideDiv2 = m_oSide / 2.0f;
}
