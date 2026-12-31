// The two HUD elements that draw into a texture of their own: destruction. Apart from the members, which they call out of line.
// SimJP.exe calls the PGUIRenderer functions through the import table
#define PGUIRENDERER_API __declspec(dllimport)
#include "AApplication.h"
#include "AGraphHudElement.h"
#include "AGUISystem.h"
#include "AMinimap.h"
#include "ARootTask.h"
#include "PGUIRenderer.h"
#include "TNewDelete.h"
#include "TShader.h"
#include "TTextureResource.h"
#include "TGUITextureSection.h"

extern AApplication g_oTheApp;

AMinimap::~AMinimap()
{
    OnChangeVisibility(false);
    delete m_unk20;
    if (m_sTexture != 0)
    {
        g_oTheApp.GetRootTask()->GetGUISystem()->GetTextureFactory()->DestroyTexture(m_sTexture);
    }
    if (m_pTexture)
    {
        m_pTexture->DestroyResource();
    }
    delete[] m_pusPixels;
}

AGraphHudElement::~AGraphHudElement()
{
    OnChangeVisibility(false);
    delete m_unk20;
    if (m_sTexture != 0)
    {
        g_oTheApp.GetRootTask()->GetGUISystem()->GetTextureFactory()->DestroyTexture(m_sTexture);
    }
    if (m_pTexture)
    {
        m_pTexture->DestroyResource();
    }
    delete[] m_unk14;
    if (m_unk58)
    {
        delete[] m_unk58;
    }
}
