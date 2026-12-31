// Line shader, Direct3D version.
#include "TLineShaderD3D.h"
#include "TRenderInterface.h"
#include "TNewDelete.h"

namespace Toshi {

TLineShaderHAL::TLineShaderHAL()
{
}

bool TLineShaderHAL::Create()
{
    return TLineShader::Create();
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TLineMaterialHAL)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TLineMeshHAL)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TLineShaderHAL)

TLineShaderHAL* TLineMaterialHAL::GetShader()
{
    return static_cast<TLineShaderHAL*>(m_pShader);
}

TLineMaterialHAL* TLineMeshHAL::GetMaterial()
{
    return static_cast<TLineMaterialHAL*>(m_pMaterial);
}

TLineMesh* TLineShaderHAL::CreateMesh(const char*)
{
    return 0;
}

TLineMaterial* TLineShaderHAL::CreateMaterial(const char*)
{
    return 0;
}

void TLineShaderHAL::OnDestroy()
{
    TResource::OnDestroy();
}

void TLineShaderHAL::Render(TRenderPacket*)
{
}

void TLineShaderHAL::Invalidate()
{
}

bool TLineShaderHAL::Validate()
{
    return true;
}

void TLineShaderHAL::RenderLine(TVector3& from, TVector3& to, unsigned int fromColour, unsigned int toColour)
{
    struct LineVertex
    {
        TVector3     m_oPosition;
        unsigned int m_uiColour;
    };
    TRenderInterface* renderer = m_pRenderer;
    renderer->GetCurrentRenderContext();
    unsigned short indices[2];
    LineVertex vertices[2];
    indices[0] = 0;
    indices[1] = 1;
    vertices[0].m_oPosition = from;
    vertices[0].m_uiColour = fromColour;
    vertices[1].m_oPosition = to;
    vertices[1].m_uiColour = toColour;
    renderer->RenderIndexPrimitive(TRenderInterface::PRIMITIVETYPE_LINES, 2, 1, indices, vertices, sizeof(LineVertex));
}

TRenderD3DInterface* TLineShaderHAL::GetRenderer() const
{
    return (TRenderD3DInterface*)m_pRenderer;
}

} // namespace Toshi
