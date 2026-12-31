// ADNAManager: the constructor. Apart from the functions it calls out of line (TU-split rule).
#include "ADNAManager.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "ARootTask.h"
#include "TGUIInterface.h"
#include "TPString.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

// Set from the constants file; names unknown.
extern float g_8c5304;      // the lowest price scale of the market
extern float g_8c5308;      // the highest one
extern int g_8c563c;
extern int g_8c5640;

ADNAManager::ADNAManager()
    : m_oAcquisitionEmitter(this), m_oMarketUpdateEmitter(this), m_oSequencingCompletedEmitter(this), m_pSequenceItem(0),
      m_fSequenceDuration(0.0f), m_fSequenceEndTime(0.0f), m_iMaxQueued(4), m_iMaxStored(g_8c5640), m_unkA88(g_8c563c), m_unkA8C(0)
{
    m_oDinoList.Create();
    Toshi::TRandom& random = g_oTheApp.GetRootTask()->GetRandom();
    float minScale = g_8c5304;
    float maxScale = g_8c5308;
    for (int i = 0; i < 5; i++)
    {
        m_afMarketPriceScale[i] = random.GetFloatMinMax(minScale, maxScale);
    }
    Toshi::TGUIInterface* gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_apFossilIcons[0][0] = gui->FindTextureSection(pool->Get("Fossil_Herbivore_Low"));
    m_apFossilIcons[0][1] = gui->FindTextureSection(pool->Get("Fossil_Herbivore_Medium"));
    m_apFossilIcons[0][2] = gui->FindTextureSection(pool->Get("Fossil_Herbivore_High"));
    m_apFossilIcons[1][0] = gui->FindTextureSection(pool->Get("Fossil_Carnivore_Low"));
    m_apFossilIcons[1][1] = gui->FindTextureSection(pool->Get("Fossil_Carnivore_Medium"));
    m_apFossilIcons[1][2] = gui->FindTextureSection(pool->Get("Fossil_Carnivore_High"));
    m_apAmberIcons[0] = gui->FindTextureSection(pool->Get("Fossil_Amber_1"));
    m_apAmberIcons[1] = gui->FindTextureSection(pool->Get("Fossil_Amber_2"));
    m_apAmberIcons[2] = gui->FindTextureSection(pool->Get("Fossil_Amber_3"));
    m_unkAC8 = gui->FindTextureSection(pool->Get("Fossil_Gold"));
    m_unkACC = gui->FindTextureSection(pool->Get("Fossil_Opals"));
    m_unkAD0 = gui->FindTextureSection(pool->Get("Fossil_Silver"));
}
