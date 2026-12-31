// AGUISystem::OnCreate: the shader, the contexts, the screen and the two scenes that the interface is drawn in.
// SimJP.exe calls the PGUIRenderer functions through the import table
#define PGUIRENDERER_API __declspec(dllimport)
// the string functions are calls in this file (MATCHING_NOTES #21)
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AGUISystem.h"
#include "ADialogClasses.h"
#include "AApplication.h"
#include "AGUIRenderClasses.h"
#include "ALocale.h"
#include "ARootTask.h"
#include "PGUIRenderer.h"
#include "TGUIInterface.h"
#include "TGUIMemory.h"
#include "TGUIScreen.h"
#include "TLString.h"
#include "TMath.h"
#include "TNewDelete.h"
#include "TResource.h"
#include "TRenderInterface.h"
#include "TScene.h"
#include "TSpriteShader.h"
#include "TSystem.h"
#include "TViewport.h"

extern AApplication g_oTheApp;
extern const int g_8420e0[12];              // the IDs of the texts that the system keeps

bool AGUISystem::OnCreate()
{
    ALocale::g_8b64a0.Create();
    m_pDialogFieldManager = new ADialogFieldManager;

    Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    m_unk140 = renderer->CreateResource(&Toshi::TNullResource::m_sClass, 0, 0);
    Toshi::TResource* parent = renderer->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(7));
    m_pShader = static_cast<Toshi::TSpriteShader*>(renderer->CreateResource(Toshi::TClass::Find("TSpriteShaderHAL", 0), "SHSPRITE", parent));
    m_pShader->Create();
    renderer->GetMaterialLibraryManager()->SetShader(4, m_pShader);

    Toshi::TSystem::GetCStringPool();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    for (int i = 0; i < 12; i++)
    {
        m_aoUnk74[i] = locale->Get(g_8420e0[i]);
    }
    m_pInterface->Create();
    m_pInterface->SetSoundFactory(m_pSoundFactory);
    m_pDisplayContext = new PGUITRDisplayContext;
    m_pDisplayContext->Create(g_oTheApp.GetRootTask()->GetRenderInterface(), m_pTextureFactory, m_pFontFactory);
    m_pSoundFactory = new AGUITempSoundFactory;
    m_pAudioContext = new AGUITempAudioContext;
    m_pInputContext = new AGUIInputContext;
    m_pTextureFactory->SetTextureRoot(Toshi::TCString("data/gui/textures"));
    m_pInterface->SetSoundFactory(m_pSoundFactory);

    Toshi::TManagedPtr<Toshi::TRenderInterface> renderInterface = g_oTheApp.GetRootTask()->GetRenderInterface();
    const Toshi::TRenderInterface::DisplayParams* params = renderInterface->GetCurrentDisplayParams();
    m_pScreen = new Toshi::TGUIScreen;
    m_pScreen->SetSize(Toshi::TMath::Min(800, params->iWidth), Toshi::TMath::Min(600, params->iHeight));
    m_pScreen->SetDisplayContext(m_pDisplayContext);
    m_pScreen->SetAudioContext(m_pAudioContext);
    m_pScreen->SetInputContext(m_pInputContext);
    m_pScreen->SetState(4u, 4u);
    m_oFocusListener.Connect(m_pScreen->GetFocusChangeEmitter(), this, OnFocusChange, 0);
    m_oPaintListener.Connect(m_pScreen->GetPaintEmitter(), this, OnScreenPaint, -0x8000);
    m_pInputContext->SetScreen(m_pScreen);
    m_pInterface->AddScreenInstance(m_pScreen);
    m_pMenu = new AGUIMenu;
    m_pMenu->SetInterface(m_pInterface);
    m_pMenu->SetScreen(m_pScreen);

    // The interface is drawn in two layers
    const Toshi::TClass* renderObjectClass = Toshi::TClass::Find("PGUITRRenderObject", 0);
    for (int scene = 0; scene < 2; scene++)
    {
        Toshi::TCString name;
        name.Format("Scene%d", scene);
        m_apScenes[scene] = static_cast<Toshi::TScene*>(renderInterface->CreateResource(&Toshi::TScene::m_sClass, name.GetString(0), 0));
        m_apScenes[scene]->Create();
        Toshi::TViewport* viewport = m_apScenes[scene]->CreateViewport("GUIViewport", 0, true);
        viewport->SetX(0.0f);
        viewport->SetY(0.0f);
        viewport->SetWidth(static_cast<float>(params->iWidth));
        viewport->SetHeight(static_cast<float>(params->iHeight));
        viewport->SetMinZ(0.0f);
        viewport->SetMaxZ(1.0f);
        viewport->SetBackgroundColour(0x96, 0, 0, 0xFF);
        viewport->AllowBackgroundClear(false);
        viewport->AllowDepthClear(true);
        PGUITRRenderObject* renderObject =
            static_cast<PGUITRRenderObject*>(g_oTheApp.GetRootTask()->GetRenderInterface()->CreateResource(renderObjectClass, "ScreenSet1", viewport));
        renderObject->Create(scene);
        renderObject->SetViewport(viewport);
        renderObject->SetScreen(m_pScreen);
    }
    m_pMatLibPicture = new AGUIMatLibPicture;
    m_pMatLibPicture->Create(m_pShader);
    LoadMain();
    return true;
}
