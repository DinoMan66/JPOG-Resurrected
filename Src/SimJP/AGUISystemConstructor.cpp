// AGUISystem: construction (the GUI interface, its texture and font factories and the error listener).
// The original has local out-of-line copies of the string assignment and destructors in this file
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AGUISystem.h"
#include "AGUIRenderClasses.h"
#include "AGameDialog.h"
#include "AHudElement.h"
#include "PGUIRenderer.h"
#include "TGUIInterface.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include "TRenderInterface.h"
#include "TScene.h"

extern AApplication g_oTheApp;

AGUISystem::AGUISystem()
    : m_pScreen(0),
      m_pHUDDialog(0),
      m_pContextMenu(0),
      m_apContextButtons(),
      m_apContextIcons(),
      m_pRadarDialog(0),
      m_pFeatureMessage(0),
      m_pStatusPanel(0),
      m_pStatusLabel(0),
      m_pMenu(0),
      m_pDisplayContext(0),
      m_pTextureFactory(0),
      m_pFontFactory(0),
      m_bHUDVisible(true),
      m_iHUDState(0),
      m_fHUDStateTime(0.0f),
      m_fHUDUpdateTime(0.0f),
      m_unk140(0),
      m_pShader(0),
      m_pDialogFieldManager(0),
      m_aUnk168(0, 10),
      m_aUnk178(0, 10),
      m_unk188(0),
      m_unk18C(0),
      m_bHintLocked(false)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_aMenuCommands[0] = pool->Get("ParkManager");
    m_aMenuCommands[1] = pool->Get("Start");
    m_pInterface = static_cast<Toshi::TGUIInterface*>(Toshi::TClass::Find("TGUIInterface", 0)->CreateObject());
    m_pInterface->SetKernelInterface(g_oTheApp.GetKernel());
    m_pTextureFactory = new AGUITextureFactory;
    m_pFontFactory = new PGUITRFontFactory;
    m_pInterface->SetTextureFactory(m_pTextureFactory);
    m_pInterface->SetFontFactory(m_pFontFactory);
    m_oErrorListener.Connect(&m_pInterface->GetErrorEmitter(), this, OnErrorEvent, 0);
}

// The two scenes are given back to the renderer; the members go away by themselves.
AGUISystem::~AGUISystem()
{
    Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    for (int i = 0; i < 2; i++)
    {
        if (m_apScenes[i])
        {
            renderer->DestroyResource(m_apScenes[i]);
            m_apScenes[i] = 0;
        }
    }
}
