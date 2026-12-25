// ARoadAddonType: small functions.
#include "ARoadAddonType.h"
#include "AAnimationSystem.h"
#include "AModelRepos.h"
#include "TFile.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;
extern int g_8c565c;
extern int g_8c5660;
extern int g_8c5664;

void ARoadAddonType::LoadModelFile()
{
    AAnimationSystem* animationSystem = g_oTheApp.GetRootTask()->GetAnimationSystem();
    Toshi::TCString path = Toshi::TFile::ConcatPath("Data/Models/", *m_oModelName);
    m_pModelFile = animationSystem->LoadModel(path);
}

// The chances are kept as percentages
float ARoadAddonType::GetChanceForStyle(PositionStyle style)
{
    static float afChances[] = { 0.0f, g_8c565c / 100.0f, g_8c5660 / 100.0f, g_8c5664 / 100.0f };
    return afChances[style];
}
