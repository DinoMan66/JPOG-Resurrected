// AInteriorAnimatingPathData: setting up and clearing the animation lists.
#include "AInteriorAnimatingPathData.h"
#include "TNewDelete.h"

AInteriorAnimatingPathData::AInteriorAnimatingPathData()
    : m_unk4C(0), m_unk50(Toshi::TVector3::VEC_POSX), m_unk5C(0.0f), m_ucFlags(0)
{
    m_unk7C = -1.0f;
    m_unk80 = -1.0f;
    m_unk84 = -1.0f;
    m_unk88 = 1.0f;
    m_unk8C = 1.0f;
    m_unk120 = 1.0f;
    m_unk124 = 1.0f;
    m_fStartTime = 0.0f;
    m_fEndTime = 0.0f;
    m_unk130 = 0.5f;
}

AInteriorAnimatingPathData::~AInteriorAnimatingPathData()
{
    AAnimationItem* item;
    while ((item = m_oAnimations64.RemoveTail()) != 0)
    {
        delete item;
    }
    while ((item = m_oAnimations6C.RemoveTail()) != 0)
    {
        delete item;
    }
    while ((item = m_oEnterAnimations.RemoveTail()) != 0)
    {
        delete item;
    }
}
