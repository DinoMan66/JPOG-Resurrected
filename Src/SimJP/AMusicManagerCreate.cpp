// AMusicManager: starting the task.
#include "AMusicManager.h"
#include "AOptions.h"
#include "TNewDelete.h"

bool AMusicManager::OnCreate()
{
    m_oOptionLoadListener.Connect(AOptions::GetOptions()->GetOptionLoadEmitter(), this, OnOptionLoad, 0);
    LoadMusicConfig("local:Data/Music/Music.ini");
    int track = 0;
    while (track < 30 && s_aMusicAttribs[track].m_unk04 == 0)
    {
        track++;
    }
    m_iNumAmbient = track;
    m_piAmbient = new int[m_iNumAmbient];
    CreateAmbientLoop();
    return Toshi::TTask::OnCreate();
}
