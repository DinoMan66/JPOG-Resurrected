// AMoveAnimationSet (SimJP.exe): the names of the animations a unit moves with. The default names are set by the
// constructor; a visitor replaces the idle animation. The array names are guesses from those default names.
#ifndef AMOVEANIMATIONSET_H
#define AMOVEANIMATIONSET_H
#include "TCString.h"

class __declspec(dllexport) AMoveAnimationSet
{
public:
    AMoveAnimationSet(bool setDefaultNames = true);
    ~AMoveAnimationSet();

    /* 0x00 */ Toshi::TCString m_asTurn[3];         // "rt", "lt", "rt"
    /* 0x18 */ Toshi::TCString m_asSlope[3];        // "up", "dn", "up"
    /* 0x30 */ Toshi::TCString m_asWalkTurn[3];     // "w_rt", "w_lt", "w_rt"
    /* 0x48 */ Toshi::TCString m_asRunTurn[3];      // "r_rt", "r_lt", "r_rt"
    /* 0x60 */ Toshi::TCString m_asLoop[2];         // "lp", "bck_lp"
    /* 0x70 */ Toshi::TCString m_unk70[2];          // "lp", "bck_lp"
    /* 0x80 */ Toshi::TCString m_asInjuredLoop[2];  // "inj_lp", "bck_lp"
    /* 0x90 */ Toshi::TCString m_sIdle;             // "brth_lp"
    /* 0x98 */ Toshi::TCString m_sInjuredIdle;      // "inj_lp"
};

#endif
