// ASoundManager: starts the sound library.
#include "ASoundManager.h"
#include "AApplication.h"
#include "AOptions.h"
#include "ARootTask.h"
#include "FMODSound.h"
#include "TMSWindow.h"
#include "TNewDelete.h"
#include "TRenderD3DInterface.h"

extern AApplication g_oTheApp;

bool ASoundManager::OnCreate()
{
    m_oOptionLoadListener.Connect(AOptions::GetOptions()->GetOptionLoadEmitter(), this, OnOptionLoad, 0);
    DeserialiseOptions(*AOptions::GetOptions());
    if (!s_bUseHardware)
    {
        f72fbe4(0);
    }
    FSOUND_Init(44100, 32, 0);
    f72fbf0(2000);
    f72fbf6(100);
    Toshi::TRenderD3DInterface* renderer = static_cast<Toshi::TRenderD3DInterface*>(g_oTheApp.GetRootTask()->GetRenderInterface().Get());
    FSOUND_SetHWND(renderer->GetMSWindow()->GetHWND());
    FSOUND_SetSFXMasterVolume(255);
    s_aChannels = new AChannel[FSOUND_GetMaxChannels()];
    for (int i = 0; i < 770; i++)
    {
        s_aSamples[i] = 0;
    }
    LoadConfig("local:Data/Sound/Sound.ini");
    m_pMusicTask->Create();
    return Toshi::TTask::OnCreate();
}
