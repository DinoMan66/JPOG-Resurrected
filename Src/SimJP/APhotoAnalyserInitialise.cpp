// APhotoAnalyser: the parts that score a photograph.
#include "APhotoAnalyser.h"
#include "AComponentClasses.h"
#include "ADinoAnalyserComponent.h"
#include "TNewDelete.h"

bool APhotoAnalyser::Initiliase(float range, APhotoAlbum* album)
{
    m_fAnalyserRange = range;
    m_pParentAlbum = album;
    m_apComponents[COMPONENT_TERRAIN] = new ATerrainAnalyserComponent(m_fAnalyserRange, this);
    static_cast<ATerrainAnalyserComponent*>(m_apComponents[COMPONENT_TERRAIN])->Initialise();
    m_apComponents[COMPONENT_DINOSAUR] = new ADinoAnalyserComponent(m_fAnalyserRange, this);
    static_cast<ADinoAnalyserComponent*>(m_apComponents[COMPONENT_DINOSAUR])->Initialise();
    m_apComponents[COMPONENT_TREE] = new ATreeAnalyserComponent(m_fAnalyserRange, this);
    static_cast<ATreeAnalyserComponent*>(m_apComponents[COMPONENT_TREE])->Initialise();
    m_apComponents[COMPONENT_WILDLIFE] = new AWildLifeAnalyserComponent(m_fAnalyserRange, this);
    static_cast<AWildLifeAnalyserComponent*>(m_apComponents[COMPONENT_WILDLIFE])->Initialise();
    SetDefaultScoreWeights();
    return true;
}
