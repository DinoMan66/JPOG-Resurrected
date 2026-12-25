// ASoundManager: the constructor.
#define TVECTOR_IMPLICIT_COPY
#include "ASoundManager.h"
#include "AApplication.h"
#include "AMusicManager.h"
#include "ARootTask.h"
#include "FMODSound.h"
#include "TCString.h"
#include "TFile.h"
#include "TMap.h"
#include "TNewDelete.h"
#include "TScheduler.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

extern const char* g_8422cc;    // the name of the file system with the sounds

ASoundManager::ASoundManager()
    : m_fPanSeparation(1.0f), m_oListenerPosition(Toshi::TVector3::VEC_ZERO), m_oListenerVelocity(Toshi::TVector3::VEC_ZERO),
      m_oListenerForward(Toshi::TVector3::VEC_POSZ), m_oListenerUp(Toshi::TVector3::VEC_POSY), m_pMusicTask(0)
{
    m_pMusicTask = g_oTheApp.GetKernel()->GetScheduler()->CreateTask(AMusicManager::m_sClass, this);
    s_pFileSystem = Toshi::TFileManager::GetFileManager()->FindFileSystem(g_8422cc);
    s_pInstance = this;
}
