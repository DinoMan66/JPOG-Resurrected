// Skin shader base classes (platform independent part).
#include "TSkinShaderD3D.h"

namespace Toshi {

TSkinMaterial::TSkinMaterial()
{
    m_unk50 = 0;
    m_apTextures[0] = 0;
    m_apTextures[1] = 0;
    m_apTextures[2] = 0;
}

TSkinMaterial::~TSkinMaterial()
{
}

void TSkinMaterial::vf12(unsigned long value)
{
    vf13(value);
    Create();
}

void TSkinMaterial::vf13(unsigned long value)
{
    m_unk50 = value;
    m_uiFlags &= ~2;
    if (value != 0) {
        m_uiFlags |= 2;
    }
}

TSkinShader::TSkinShader()
{
    m_uiTextureStages = 0;
    m_uiTextureAlphas = 0x80;
    m_unk38 = 1.0f;
    m_unk40 = 0.5f;
}

TSkinShader::~TSkinShader()
{
}

TSkinMesh::TSkinMesh()
{
    m_unk38 = 0;
    m_unk3C = 0;
    m_unk3E = 0;
    m_unk40 = 0;
    m_unk44 = 0;
    m_unk48 = 0;
}

TSkinMesh::~TSkinMesh()
{
}

bool TSkinMesh::Render()
{
    if (TMesh::Render() != true) {
        return false;
    }
    return true;
}

} // namespace Toshi
