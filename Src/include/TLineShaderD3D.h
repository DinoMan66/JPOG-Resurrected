// TLineShaderD3D.dll: the line shader, its mesh and material, and their Direct3D versions.
#ifndef TLINESHADERD3D_H
#define TLINESHADERD3D_H
#include "TShader.h"

namespace Toshi {

class TLineMesh;
class TLineMaterial;

class TLineShader : public TShader
{
public:
    TLineShader();
};

class TLineShaderHAL;

class TLineMaterial : public TMaterial
{
    TOSHI_DECLARE_CLASS(TLineMaterial)
public:
    void SetShader(TLineShader* shader);
    virtual ~TLineMaterial();

protected:
    TLineMaterial();
};

class TLineMesh : public TMesh
{
    TOSHI_DECLARE_CLASS(TLineMesh)
public:
    void SetShader(TLineShader* shader);
    TLineShader* GetShader();
    void SetMaterial(TLineMaterial* material);
    TLineMaterial* GetMaterial();
    virtual ~TLineMesh();

protected:
    virtual bool Render();
    TLineMesh();
};

// the original exports the copy constructor too: a class-level export with inline ctor
class __declspec(dllexport) TLineMaterialHAL : public TLineMaterial
{
    TOSHI_DECLARE_CLASS(TLineMaterialHAL)
public:
    TLineMaterialHAL() {}
    TLineShaderHAL* GetShader();
};

// the original exports the copy constructor too: a class-level export with inline ctor
class __declspec(dllexport) TLineMeshHAL : public TLineMesh
{
    TOSHI_DECLARE_CLASS(TLineMeshHAL)
public:
    TLineMeshHAL() {}
    TLineMaterialHAL* GetMaterial();
};

class TLineShaderHAL : public TLineShader
{
    TOSHI_DECLARE_CLASS(TLineShaderHAL)
public:
    TLineShaderHAL();
    virtual TLineMesh* CreateMesh(const char* name);
    virtual TLineMaterial* CreateMaterial(const char* name);
    virtual void OnDestroy();
    virtual void Render(TRenderPacket* packet);
    virtual void Invalidate();
    virtual bool Validate();
};

} // namespace Toshi
#endif
