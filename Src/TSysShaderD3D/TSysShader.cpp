// System shader base class (platform independent part).
#include "TSysShaderD3D.h"

namespace Toshi {

TSysShader::TSysShader()
{
}

TSysShader::~TSysShader()
{
}

TSysMaterial::TSysMaterial()
{
    m_unk50 = 0;
    m_unk54[0] = 1.0f;
    m_unk54[1] = 1.0f;
    m_unk54[2] = 1.0f;
    m_unk54[3] = 1.0f;
    m_unk40[0] = 0;
    m_unk40[1] = 0;
    m_unk40[2] = 0;
    m_unk40[3] = 0;
}

TSysMaterial::~TSysMaterial()
{
}

TSysMesh::TSysMesh()
{
    m_unk38 = 0;
    m_unk3C = 0;
    m_unk3E = 0;
    m_unk48 = 0;
    m_unk4C = 0;
    m_unk50 = 0;
    m_unk51 = 0;
}

TSysMesh::~TSysMesh()
{
}

} // namespace Toshi
