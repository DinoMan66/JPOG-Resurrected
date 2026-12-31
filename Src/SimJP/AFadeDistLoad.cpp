// AFadeDist: the fade distances of a level of detail.
#include "AFadeDist.h"

struct FadeDistances            // name: guess
{
    float m_fNear;
    float m_fFar;
};

// One set for each level of detail. The last three of a set are not read here.
extern FadeDistances g_8c5338[3][11];

void AFadeDist::LoadFadeData(int detail)
{
    if (detail == 0)
    {
        sm_afFadeDistNear[0] = g_8c5338[0][2].m_fNear;
        sm_afFadeDistFar[0] = g_8c5338[0][2].m_fFar;
        sm_afFadeDistNear[1] = g_8c5338[0][5].m_fNear;
        sm_afFadeDistFar[1] = g_8c5338[0][5].m_fFar;
        sm_afFadeDistNear[2] = g_8c5338[0][0].m_fNear;
        sm_afFadeDistFar[2] = g_8c5338[0][0].m_fFar;
        sm_afFadeDistNear[3] = g_8c5338[0][4].m_fNear;
        sm_afFadeDistFar[3] = g_8c5338[0][4].m_fFar;
        sm_afFadeDistNear[4] = g_8c5338[0][1].m_fNear;
        sm_afFadeDistFar[4] = g_8c5338[0][1].m_fFar;
        sm_afFadeDistNear[5] = g_8c5338[0][6].m_fNear;
        sm_afFadeDistFar[5] = g_8c5338[0][6].m_fFar;
        sm_afFadeDistNear[6] = g_8c5338[0][3].m_fNear;
        sm_afFadeDistFar[6] = g_8c5338[0][3].m_fFar;
        sm_afFadeDistNear[7] = g_8c5338[0][7].m_fNear;
        sm_afFadeDistFar[7] = g_8c5338[0][7].m_fFar;
    }
    else if (detail == 1)
    {
        sm_afFadeDistNear[0] = g_8c5338[1][2].m_fNear;
        sm_afFadeDistFar[0] = g_8c5338[1][2].m_fFar;
        sm_afFadeDistNear[1] = g_8c5338[1][5].m_fNear;
        sm_afFadeDistFar[1] = g_8c5338[1][5].m_fFar;
        sm_afFadeDistNear[2] = g_8c5338[1][0].m_fNear;
        sm_afFadeDistFar[2] = g_8c5338[1][0].m_fFar;
        sm_afFadeDistNear[3] = g_8c5338[1][4].m_fNear;
        sm_afFadeDistFar[3] = g_8c5338[1][4].m_fFar;
        sm_afFadeDistNear[4] = g_8c5338[1][1].m_fNear;
        sm_afFadeDistFar[4] = g_8c5338[1][1].m_fFar;
        sm_afFadeDistNear[5] = g_8c5338[1][6].m_fNear;
        sm_afFadeDistFar[5] = g_8c5338[1][6].m_fFar;
        sm_afFadeDistNear[6] = g_8c5338[1][3].m_fNear;
        sm_afFadeDistFar[6] = g_8c5338[1][3].m_fFar;
        sm_afFadeDistNear[7] = g_8c5338[1][7].m_fNear;
        sm_afFadeDistFar[7] = g_8c5338[1][7].m_fFar;
    }
    else
    {
        sm_afFadeDistNear[0] = g_8c5338[2][2].m_fNear;
        sm_afFadeDistFar[0] = g_8c5338[2][2].m_fFar;
        sm_afFadeDistNear[1] = g_8c5338[2][5].m_fNear;
        sm_afFadeDistFar[1] = g_8c5338[2][5].m_fFar;
        sm_afFadeDistNear[2] = g_8c5338[2][0].m_fNear;
        sm_afFadeDistFar[2] = g_8c5338[2][0].m_fFar;
        sm_afFadeDistNear[3] = g_8c5338[2][4].m_fNear;
        sm_afFadeDistFar[3] = g_8c5338[2][4].m_fFar;
        sm_afFadeDistNear[4] = g_8c5338[2][1].m_fNear;
        sm_afFadeDistFar[4] = g_8c5338[2][1].m_fFar;
        sm_afFadeDistNear[5] = g_8c5338[2][6].m_fNear;
        sm_afFadeDistFar[5] = g_8c5338[2][6].m_fFar;
        sm_afFadeDistNear[6] = g_8c5338[2][3].m_fNear;
        sm_afFadeDistFar[6] = g_8c5338[2][3].m_fFar;
        sm_afFadeDistNear[7] = g_8c5338[2][7].m_fNear;
        sm_afFadeDistFar[7] = g_8c5338[2][7].m_fFar;
    }
}
