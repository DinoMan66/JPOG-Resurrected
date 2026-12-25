// AMusicManager: shuffling the ambient tracks.
#include "AMusicManager.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "FMODSound.h"

extern AApplication g_oTheApp;

void AMusicManager::CreateAmbientLoop()
{
    for (int i = 0; i < m_iNumAmbient; i++)
    {
        m_piAmbient[i] = i;
    }
    Toshi::TRandom& random = g_oTheApp.GetRootTask()->GetRandom();
    for (int swap = 0; swap < 100; swap++)
    {
        int first = random.GetInt(m_iNumAmbient);
        int second = random.GetInt(m_iNumAmbient);
        if (first != second)
        {
            int* tracks = m_piAmbient;
            int firstTrack = tracks[first];
            int secondTrack = tracks[second];
            tracks[first] = secondTrack;
            tracks[second] = firstTrack;
        }
    }
}

void AMusicManager::SetSurroundLevels(int level)
{
    if (m_iChannel != -1)
    {
        f72fb96(m_iChannel, level);
    }
}
