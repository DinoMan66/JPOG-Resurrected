// APrimBox: a box used for collision.
#include "APrimBox.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(APrimBox)

const Toshi::TVector3& APrimBox::GetSideDiv2() const
{
    return m_oSideDiv2;
}

const Toshi::TVector3& APrimBox::GetSide() const
{
    return m_oSide;
}
