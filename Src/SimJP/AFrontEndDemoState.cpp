// AFrontEndDemoState (SimJP.exe): the front end state that runs the demo.
#include "AStateClasses.h"
#include "AParticleSystem.h"
#include "AAnimationSystem.h"
#include "AModelRepos.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

AFrontEndDemoState::~AFrontEndDemoState()
{
}

void AFrontEndDemoState::OnInsertion()
{
    AFrontEndState::OnInsertion();
    m_oHUDState.ClearBackgroundPicture();
    m_oHUDState.SetBackgroundMatLib(sm_asImageNames[m_iImage]);
}

bool AFrontEndDemoState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    bool processed = true;
    if (command == 0xB || command == 0x27)
    {
        m_iImage++;
        m_fDisplayedTime = 0.0f;
        if (m_iImage >= 11)
        {
            RemoveSelf();
            return true;
        }
        if (m_iImage >= 2)
        {
            sm_fDisplayTime = 3.5f;
        }
        m_oHUDState.ClearBackgroundPicture();
        m_oHUDState.SetBackgroundMatLib(sm_asImageNames[m_iImage]);
    }
    else if (command == 4)
    {
        RemoveSelf();
        return true;
    }
    else
    {
        processed = false;
    }
    if (!processed)
    {
        return ARootState::ProcessCommand(command, widget);
    }
    return processed;
}

void AFrontEndDemoState::OnRemoval()
{
    g_oTheApp.GetRootTask()->GetParticleSystem()->DestroyModels();
    g_oTheApp.GetRootTask()->GetAnimationSystem()->GetModelRepos()->UnloadAllModels();
    g_oTheApp.Destroy();
    AFrontEndState::OnRemoval();
}
