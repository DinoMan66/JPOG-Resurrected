// AMoveAnimationSet: the names of the animations a unit moves with.
#include "AMoveAnimationSet.h"

AMoveAnimationSet::AMoveAnimationSet(bool setDefaultNames)
{
    if (setDefaultNames)
    {
        m_asTurn[0] = "rt";
        m_asTurn[1] = "lt";
        m_asTurn[2] = "rt";
        m_asSlope[0] = "up";
        m_asSlope[1] = "dn";
        m_asSlope[2] = "up";
        m_asWalkTurn[0] = "w_rt";
        m_asWalkTurn[1] = "w_lt";
        m_asWalkTurn[2] = "w_rt";
        m_asRunTurn[0] = "r_rt";
        m_asRunTurn[1] = "r_lt";
        m_asRunTurn[2] = "r_rt";
        m_asLoop[0] = "lp";
        m_asLoop[1] = "bck_lp";
        m_unk70[0] = "lp";
        m_unk70[1] = "bck_lp";
        m_asInjuredLoop[0] = "inj_lp";
        m_asInjuredLoop[1] = "bck_lp";
        m_sIdle = "brth_lp";
        m_sInjuredIdle = "inj_lp";
    }
}

AMoveAnimationSet::~AMoveAnimationSet()
{
}
