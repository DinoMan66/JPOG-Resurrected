// PGUITRDisplayContext: creates the factories, the root of the GUI's resources and the shader.
#include "PGUIRenderer.h"
#include "TSpriteShader.h"

void PGUITRDisplayContext::Create()
{
    m_pTextureFactory->Create(this);
    m_pFontFactory->Create(this);
    m_pRootResource = m_pRenderInterface->CreateResource(&Toshi::TNullResource::m_sClass, "GUIRoot", 0);
    Toshi::TRenderInterface* renderer = m_pRenderInterface.Get();
    m_pShader = static_cast<Toshi::TSpriteShader*>(renderer->FindResource("SHSPRITE", renderer->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(7))));
}
