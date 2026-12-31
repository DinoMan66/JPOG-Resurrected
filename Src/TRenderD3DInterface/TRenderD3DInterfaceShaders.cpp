// TRenderD3DInterface: drawing with indices from memory, and assembling a shader from its source text.
#define TRENDERD3DINTERFACE_EXPORTS
#include "TRenderD3DInterface.h"
#include "TCString.h"
#include "TRenderAdapter.h"
#include "TRenderContextD3D.h"
#include <stdlib.h>

struct ID3DXBuffer : public IUnknown
{
    virtual void* __stdcall GetBufferPointer() = 0;
    virtual DWORD __stdcall GetBufferSize() = 0;
};

extern "C" HRESULT __stdcall D3DXAssembleShaderFromFileA(const char* fileName, DWORD flags, ID3DXBuffer** constants, ID3DXBuffer** shader, ID3DXBuffer** errors);

namespace Toshi {

extern const int g_10070300[];                 // the Direct3D primitive type of each PRIMITIVETYPE
extern unsigned long g_10070318;               // the vertex shader, 0xFFFFFFFF until the first call
extern const unsigned long g_10074630[];       // its declaration

void TRenderD3DInterface::RenderIndexPrimitive(PRIMITIVETYPE type, unsigned int numVertices, unsigned int numPrimitives, const unsigned short* indices,
                                               const void* vertices, unsigned short vertexSize)
{
    if (g_10070318 == 0xFFFFFFFF) {
        IDirect3DDevice8* device = m_pD3DDevice;
        device->CreateVertexShader(g_10074630, 0, &g_10070318,
                                   GetCurrentDevice()->SupportsHardwareTransfomations() ? 0 : D3DUSAGE_SOFTWAREPROCESSING);
    }
    if (g_10070318 != 0xFFFFFFFF) {
        TRenderContextD3D* context = static_cast<TRenderContextD3D*>(GetCurrentRenderContext());
        static TMatrix44 s_oIdentity(TMatrix44::IDENTITY);
        m_pD3DDevice->SetTransform(D3DTS_VIEW, reinterpret_cast<const D3DMATRIX*>(&s_oIdentity));
        m_pD3DDevice->SetTransform(D3DTS_PROJECTION, reinterpret_cast<const D3DMATRIX*>(&context->m_oViewProjectionMatrix));
        m_pD3DDevice->SetTransform(static_cast<D3DTRANSFORMSTATETYPE>(256), reinterpret_cast<const D3DMATRIX*>(&context->GetModelViewMatrix()));    // WORLD
        m_pD3DDevice->SetVertexShader(g_10070318);
        m_pD3DDevice->DrawIndexedPrimitiveUP(g_10070300[type], 0, numVertices, numPrimitives, indices, 101, vertices, vertexSize);     // INDEX16
    }
}

// The file lies in the folder of the module that the first argument names
HRESULT TRenderD3DInterface::LoadAndAssembleShader(char* moduleName, char* shaderName, ID3DXBuffer** shader)
{
    ID3DXBuffer* errors = 0;
    char path[MAX_PATH + 1];
    char directory[256];
    char drive[3];
    GetModuleFileNameA(GetModuleHandleA(moduleName), path, MAX_PATH);
    _splitpath(path, drive, directory, 0, 0);
    _makepath(path, drive, directory, shaderName, 0);
    HRESULT result = D3DXAssembleShaderFromFileA(path, 0, 0, shader, &errors);
    TD3DAssert(result, "Failure to assemble the vertex shader!");
    if (errors != 0) {
        TCString(static_cast<const char*>(errors->GetBufferPointer())).Print();
        errors->Release();
    }
    return result;
}

} // namespace Toshi
