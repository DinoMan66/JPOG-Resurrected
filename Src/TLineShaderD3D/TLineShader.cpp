// Line shader base classes (platform independent part).
#include "TLineShaderD3D.h"

namespace Toshi {

TLineMesh::TLineMesh()
{
}

TLineMesh::~TLineMesh()
{
}

TLineMaterial::TLineMaterial()
{
}

TLineMaterial::~TLineMaterial()
{
}

void __stdcall TLineMaterial::DeinitialiseStatic()
{
}

void __stdcall TLineMaterial::InitialiseStatic()
{
}

TClass& TLineMaterial::GetClass() const
{
    return m_sClass;
}

TObject* __stdcall TLineMaterial::CreateObjectInPlace(void*)
{
    return 0;
}

TObject* __stdcall TLineMaterial::CreateObject()
{
    return 0;
}

void __stdcall TLineMesh::DeinitialiseStatic()
{
}

void __stdcall TLineMesh::InitialiseStatic()
{
}

TClass& TLineMesh::GetClass() const
{
    return m_sClass;
}

TLineShader::TLineShader()
{
}

bool TLineShader::Create()
{
    return TShader::Create();
}

TLineShader::~TLineShader()
{
}

TObject* __stdcall TLineMesh::CreateObjectInPlace(void*)
{
    return 0;
}

TObject* __stdcall TLineMesh::CreateObject()
{
    return 0;
}

bool TLineMesh::Render()
{
    return true;
}

void TLineMaterial::SetShader(TLineShader* shader)
{
    TMaterial::SetShader(shader);
}

void TLineMesh::SetShader(TLineShader* shader)
{
    TMesh::SetShader(shader);
}

TLineShader* TLineMesh::GetShader()
{
    return static_cast<TLineShader*>(m_pShader);
}

void TLineMesh::SetMaterial(TLineMaterial* material)
{
    TMesh::SetMaterial(material);
}

TLineMaterial* TLineMesh::GetMaterial()
{
    return static_cast<TLineMaterial*>(m_pMaterial);
}


TLineShader* TLineMaterial::GetShader()
{
    return static_cast<TLineShader*>(m_pShader);
}

} // namespace Toshi
