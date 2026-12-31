// TLineShaderD3D.dll: the line shader, its mesh and material, and their Direct3D versions.
#ifndef TLINESHADERD3D_H
#define TLINESHADERD3D_H
#include "TShader.h"
#include "TVector.h"

namespace Toshi {

class TLineMesh;
class TLineMaterial;

class TLineShader : public TShader
{
public:
    TLineShader();
    virtual ~TLineShader();
    virtual bool Create();
};

class TLineShaderHAL;
class TRenderD3DInterface;

class __declspec(dllexport) TLineMaterial : public TMaterial
{
    TOSHI_DECLARE_CLASS(TLineMaterial)
public:
    void SetShader(TLineShader* shader);
    TLineShader* GetShader();
    virtual ~TLineMaterial();

protected:
    TLineMaterial();
};

// a class-level export: its implicit copy constructor is exported (0x1440) and TLineMeshHAL's copy constructor
// (0x1b30) has it inline, with TMesh's member copies and no call
class __declspec(dllexport) TLineMesh : public TMesh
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

// the original exports the implicit copy constructor and destructor too: a class-level export
// with no declared destructor (~TLineShaderHAL has no vptr store of its own)
class __declspec(dllexport) TLineShaderHAL : public TLineShader
{
    TOSHI_DECLARE_CLASS(TLineShaderHAL)
public:
    TLineShaderHAL();
    virtual bool Create();
    virtual TLineMesh* CreateMesh(const char* name);
    virtual TLineMaterial* CreateMaterial(const char* name);
    virtual void OnDestroy();
    virtual void Render(TRenderPacket* packet);
    virtual void Invalidate();
    virtual bool Validate();
    virtual void RenderLine(TVector3& from, TVector3& to, unsigned int fromColour, unsigned int toColour);   // slot 15
    TRenderD3DInterface* GetRenderer() const;
};

} // namespace Toshi
#endif
