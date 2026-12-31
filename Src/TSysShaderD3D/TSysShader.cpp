// System shader base class (platform independent part).
#include "TSysShaderD3D.h"
#include "TIndexFactoryResourceInterface.h"
#include "TRenderInterface.h"
#include "TVertexFactoryResourceInterface.h"

namespace Toshi {

TSysShader::TSysShader()
{
}

TSysShader::~TSysShader()
{
}

bool TSysShader::IsLightScattering()
{
    return false;
}

void TSysShader::SetLightScattering(bool enable)
{
}

TSysMaterial::TSysMaterial()
{
    m_iBlendMode = 0;
    m_oColour.x = 1.0f;
    m_oColour.y = 1.0f;
    m_oColour.z = 1.0f;
    m_oColour.w = 1.0f;
    m_apTextures[0] = 0;
    m_apTextures[1] = 0;
    m_apTextures[2] = 0;
    m_apTextures[3] = 0;
}

TSysMaterial::~TSysMaterial()
{
}

bool TSysMaterial::Create()
{
    return TMaterial::Create();
}

bool TSysMaterial::Create(unsigned int flags)
{
    return TMaterial::Create();
}

void TSysMaterial::SetBlendMode(int blendMode)
{
    m_iBlendMode = blendMode;
}

TSysMesh::TSysMesh()
{
    m_uiMeshFlags = 0;
    m_usMaxVertices = 0;
    m_usMaxIndices = 0;
    m_pVertexPool = 0;
    m_pIndexPool = 0;
    m_unk50 = 0;
    m_unk51 = 0;
}

TSysMesh::~TSysMesh()
{
}

bool TSysMesh::Create(unsigned int unused, const char* fileName)
{
    m_oFileName = fileName;
    return TMesh::Create();
}

bool TSysMesh::Create(unsigned int flags, unsigned short maxVertices, unsigned short maxIndices)
{
    m_uiMeshFlags = flags;
    m_usMaxVertices = maxVertices;
    m_usMaxIndices = maxIndices;
    if (!CreatePools())
    {
        return false;
    }
    return TMesh::Create();
}

bool TSysMesh::Validate()
{
    if (IsValid() == true)
    {
        return true;
    }
    if (m_oFileName.IsEmpty())
    {
        if (!m_pVertexPool || !m_pIndexPool)
        {
            return false;
        }
    }
    else if (!LoadFromFile())
    {
        return false;
    }
    m_pVertexPool->Validate();
    m_pIndexPool->Validate();
    return TMesh::Validate();
}

void TSysMesh::Invalidate()
{
    if (m_pVertexPool && m_pIndexPool)
    {
        DestroyPools();
    }
    if (IsValid() == true)
    {
        TMesh::Invalidate();
    }
}

bool TSysMesh::Lock(LockBuffer* buffer)
{
    if (m_pVertexPool->Lock(&buffer->m_oVertices) && m_pIndexPool->Lock(&buffer->m_oIndices))
    {
        m_uiMeshFlags |= FLAG_LOCKED;
        return true;
    }
    return false;
}

// A count of 0xFFFF keeps the number of vertices or indices as it is
void TSysMesh::Unlock(unsigned short numVertices, unsigned short numIndices)
{
    m_pVertexPool->Unlock(numVertices == 0xFFFF ? m_pVertexPool->GetNumVertices() : numVertices);
    m_pIndexPool->Unlock(numIndices == 0xFFFF ? m_pIndexPool->GetNumIndices() : numIndices);
    m_uiMeshFlags &= ~FLAG_LOCKED;
}

TVertexPoolResourceInterface* TSysMesh::GetVertexPool()
{
    return m_pVertexPool;
}

TIndexPoolResourceInterface* TSysMesh::GetIndexPool()
{
    return m_pIndexPool;
}

bool TSysMesh::CreatePools()
{
    unsigned int vertexFlags = 0;
    TVertexFactoryResourceInterface* vertexFactory = static_cast<TVertexFactoryResourceInterface*>(GetRenderer()->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(1)));
    if (m_uiMeshFlags & FLAG_STATIC_VERTICES)
    {
        vertexFlags = 1;
    }
    else if (m_uiMeshFlags & FLAG_DYNAMIC_VERTICES)
    {
        vertexFlags = 2;
    }
    else if (m_uiMeshFlags & FLAG_VERTICES_4)
    {
        vertexFlags = 4;
    }
    m_pVertexPool = vertexFactory->CreatePool(m_usMaxVertices, vertexFlags);

    unsigned int indexFlags = 0;
    TIndexFactoryResourceInterface* indexFactory = static_cast<TIndexFactoryResourceInterface*>(GetRenderer()->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(6)));
    unsigned int primitiveFlags = (m_uiMeshFlags & FLAG_TRIANGLE_LIST) ? 8 : 0x10;
    if (m_uiMeshFlags & FLAG_STATIC_INDICES)
    {
        indexFlags = 1;
    }
    else if (m_uiMeshFlags & FLAG_DYNAMIC_INDICES)
    {
        indexFlags = 2;
    }
    else if (m_uiMeshFlags & FLAG_INDICES_4)
    {
        indexFlags = 4;
    }
    m_pIndexPool = indexFactory->CreatePool(m_usMaxIndices, indexFlags | primitiveFlags);
    return true;
}

void TSysMesh::DestroyPools()
{
    if (m_pVertexPool)
    {
        GetRenderer()->DestroyResource(m_pVertexPool);
        m_pVertexPool = 0;
    }
    if (m_pIndexPool)
    {
        GetRenderer()->DestroyResource(m_pIndexPool);
        m_pIndexPool = 0;
    }
    m_uiMeshFlags = 0;
    m_usMaxVertices = 0;
    m_usMaxIndices = 0;
}

bool TSysMesh::LoadFromFile()
{
    return true;
}

} // namespace Toshi
