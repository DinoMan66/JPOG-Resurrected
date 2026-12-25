// AGfxTuneStrata: a debug state that changes the 12 heights of the terrain's textures.
#include "ARegisteredClasses.h"

AGfxTuneStrata::AGfxTuneStrata()
{
    m_pNames = 0;
    m_pNames = new Toshi::TCString[12];
    m_pNames[0] = "Strata: m_fDeepWaterScale";
    m_pNames[1] = "Strata: m_fDeepWaterTranslate";
    m_pNames[2] = "Strata: m_fBeach";
    m_pNames[3] = "Strata: m_fHillScale";
    m_pNames[4] = "Strata: m_fHillTranslate";
    m_pNames[5] = "Strata: m_fMountainScale";
    m_pNames[6] = "Strata: m_fMountainTranslate";
    m_pNames[7] = "Detection: m_fDeepWaterEnd";
    m_pNames[8] = "Detection: m_fEndWaterBlend";
    m_pNames[9] = "Detection: m_fHillStartingHeight";
    m_pNames[10] = "Detection: m_fMountainStartingHeight";
    m_pNames[11] = "Detection: m_fPureMountainHeight";
}

AGfxTuneStrata::~AGfxTuneStrata()
{
    delete[] m_pNames;
    m_pNames = 0;
}
