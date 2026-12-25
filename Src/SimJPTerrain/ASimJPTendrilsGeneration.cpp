// Z:\Projects\SimJP\Source\world\ASimJPTendrilsGeneration.cpp - a tree of branching tendrils.
// Not written yet: the ASimJPSingleTendril constructor.
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPTendrilsGeneration.h"
#include "ASimJPHeightFieldGeneration.h"
#include "TMath.h"
#include "TNewDelete.h"
#include <math.h>

// noOfTendrils tendrils start at the origin, spread round the circle from a random angle with a
// little random jitter; the second to eighth arguments are passed on to each tendril (the fifth
// float is not used)
ASimJPTendrilsGeneration::ASimJPTendrilsGeneration(short noOfTendrils, float a, int b, int c, float, float f, int g,
                                                   float h)
{
    int i;
    float angle;
    float step;

    m_ppTendrils = new ASimJPSingleTendril*[noOfTendrils];
    m_sNoOfTendrils = noOfTendrils;

    angle = ASimJPHeightFieldGeneration::m_oRand.GetInt(2000) * 0.001570796f;   // up to about PI
    step = 1.0f / m_sNoOfTendrils;

    for (i = 0; i < m_sNoOfTendrils; i++)
    {
        float dirX = sin(angle);
        float dirZ = cos(angle);
        m_ppTendrils[i] = new ASimJPSingleTendril(0.0f, 0.0f, dirX, dirZ, a, b, c, h, g, f);
        angle += 2.0f * Toshi::TMath::PI * step - 0.55f + ASimJPHeightFieldGeneration::m_oRand.GetFloat();
    }
}

ASimJPTendrilsGeneration::~ASimJPTendrilsGeneration()
{
    for (int i = 0; i < m_sNoOfTendrils; i++)
        delete m_ppTendrils[i];
    delete[] m_ppTendrils;
}

// scales the whole tree so that no tendril ends further than 1 from the origin along either axis
void ASimJPTendrilsGeneration::Normalize()
{
    int i;
    float maxExtent = 0.0f;
    float scale;
    ASimJPSingleTendril* pTendril;

    for (i = 0; i < m_sNoOfTendrils; i++)
        m_ppTendrils[i]->ResetTraversal();

    for (i = 0; i < m_sNoOfTendrils; i++)
    {
        while ((pTendril = m_ppTendrils[i]->GetNext()) != 0)
        {
            float endX = pTendril->m_fX + pTendril->m_fDirX * pTendril->m_fLength;
            float endY = pTendril->m_fY + pTendril->m_fDirY * pTendril->m_fLength;

            if (endX < 0.0f)
                endX = -endX;
            if (endY < 0.0f)
                endY = -endY;

            if (endX > endY)
            {
                if (endX > maxExtent)
                    maxExtent = endX;
            }
            else if (endY > maxExtent)
                maxExtent = endY;
        }
    }

    for (i = 0; i < m_sNoOfTendrils; i++)
        m_ppTendrils[i]->ResetTraversal();

    scale = 1.0f / maxExtent;

    for (i = 0; i < m_sNoOfTendrils; i++)
    {
        while ((pTendril = m_ppTendrils[i]->GetNext()) != 0)
        {
            pTendril->m_fX *= scale;
            pTendril->m_fY *= scale;
            pTendril->m_fLength *= scale;
        }
    }
}

ASimJPTendrilsGeneration::ASimJPSingleTendril::~ASimJPSingleTendril()
{
    for (int i = 0; i < m_sNoOfChildren; i++)
        delete m_ppChildren[i];
    delete[] m_ppChildren;
}

// depth-first walk: the children (each walked completely) first, then this tendril;
// NULL once this tendril has been returned
ASimJPTendrilsGeneration::ASimJPSingleTendril* ASimJPTendrilsGeneration::ASimJPSingleTendril::GetNext()
{
    for (;;)
    {
        if (m_sCurChild >= m_sNoOfChildren)
        {
            if (m_bVisited)
                return 0;
            m_bVisited = true;
        }
        if (m_bVisited)
            return this;

        ASimJPSingleTendril* pNext = m_ppChildren[m_sCurChild]->GetNext();
        if (pNext)
            return pNext;
        m_sCurChild++;
    }
}

void ASimJPTendrilsGeneration::ASimJPSingleTendril::ResetTraversal()
{
    m_bVisited = false;
    m_sCurChild = 0;
    for (int i = 0; i < m_sNoOfChildren; i++)
    {
        if (m_ppChildren[i])
            m_ppChildren[i]->ResetTraversal();
    }
}

ASimJPTendrilsGeneration::ASimJPSingleTendril* ASimJPTendrilsGeneration::GetTendril(int index)
{
    return m_ppTendrils[index];
}
