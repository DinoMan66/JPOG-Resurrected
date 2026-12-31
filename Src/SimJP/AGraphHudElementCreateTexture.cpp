// AGraphHudElement: makes the texture that the graph is drawn into.
// SimJP.exe calls the PGUIRenderer functions through the import table
#define PGUIRENDERER_API __declspec(dllimport)
#include "AApplication.h"
#include "AGUISystem.h"
#include "AGraphHudElement.h"
#include "ARootTask.h"
#include "PGUIRenderer.h"
#include "TGUITextureSection.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"
#include "TSystem.h"
#include "TTextureFactory.h"

extern AApplication g_oTheApp;

void AGraphHudElement::CreateTexture()
{
    m_unk14 = new unsigned int[m_iWidth * m_iHeight];
    for (unsigned int i = 0; i < (unsigned int)(m_iWidth * m_iHeight); i++)
    {
        m_unk14[i] = m_uiBackgroundColour;
    }
    Toshi::TTextureFactory* factory =
        static_cast<Toshi::TTextureFactory*>(g_oTheApp.GetRootTask()->GetRenderInterface()->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(18)));
    m_pTexture = factory->CreateEx(m_unk14, m_iWidth * 4 * m_iHeight, m_iWidth, m_iHeight, 0, static_cast<Toshi::TTEXTURERESOURCEFORMAT>(1), 2);
    m_pTexture->SetAddressModeMode(static_cast<Toshi::TTextureResource::ADDRESSMODE>(2));

    AGUISystem* guiSystem = g_oTheApp.GetRootTask()->GetGUISystem();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_sTexture = guiSystem->GetTextureFactory()->GetTextureID(m_pTexture);
    m_unk20 = new Toshi::TGUITextureSection(m_sTexture, pool->Get("AMiniMap"), 0, 0, m_iWidth, m_iHeight, 0, false, false, false);

    Refresh();
}
