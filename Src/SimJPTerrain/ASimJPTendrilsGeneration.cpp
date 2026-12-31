// Z:\Projects\SimJP\Source\world\ASimJPTendrilsGeneration.cpp - a tree of branching tendrils.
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

// A tendril of the given length from (x, y) along the direction, and depth - 1 levels of children from its end.
// With the chance branchChance a tendril has 1 to extraChildren children (at most maxChildren); each child
// turns away by a random part of spread, less the deeper it is, and gets a share of the chance and the length.
ASimJPTendrilsGeneration::ASimJPSingleTendril::ASimJPSingleTendril(float x, float y, float dirX, float dirY, float branchChance,
                                                                   int maxChildren, int extraChildren, float spread, int depth,
                                                                   float length)
{
    m_sNoOfChildren = 0;
    m_sCurChild = 0;
    m_ppChildren = 0;
    m_bVisited = false;
    int childLimit = maxChildren;
    if (depth > 0)
    {
        ASimJPHeightFieldGeneration::m_oRand.GetFloat();
        ASimJPHeightFieldGeneration::m_oRand.GetFloat();
        int children;
        if (ASimJPHeightFieldGeneration::m_oRand.GetFloat() < branchChance)
        {
            children = (short)(extraChildren * ASimJPHeightFieldGeneration::m_oRand.GetFloat() + 1.0f);
            if (children < maxChildren)
            {
                childLimit = maxChildren - children;
            }
            else
            {
                children = (short)maxChildren;
                childLimit = 1;
            }
        }
        else
        {
            children = 1;
        }
        m_fLength = (float)(depth * 2) * length;
        m_fX = x;
        m_fY = y;
        float scale = 1.0f / (float)sqrt(dirY * dirY + dirX * dirX);
        m_fDirX = scale * dirX;
        m_fDirY = dirY * scale;
        int i;
        if (depth - 1 > 0)
        {
            m_ppChildren = new ASimJPSingleTendril*[children];
            m_sNoOfChildren = children;
            for (i = 0; i < children; i++)
            {
                m_ppChildren[i] = 0;
            }
        }
        if (depth - 1 > 0)
        {
            float depthScale = 1.0f / depth;
            float childScale = 1.0f / children;
            for (i = 0; i < children; i++)
            {
                float randomX = ASimJPHeightFieldGeneration::m_oRand.GetFloat2();
                float randomY = ASimJPHeightFieldGeneration::m_oRand.GetFloat2();
                m_ppChildren[i] = new ASimJPSingleTendril(scale * dirX * m_fLength + x, m_fLength * dirY * scale + y,
                                                          ((1.0f - depthScale) * randomX * spread + dirX) * scale,
                                                          scale * ((1.0f - depthScale) * randomY * spread + dirY),
                                                          childScale * branchChance, childLimit, extraChildren, spread,
                                                          depth - 1, childScale * length);
            }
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
