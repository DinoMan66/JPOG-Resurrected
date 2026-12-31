// TRenderD3DInterface: creation, the shader DLLs, a lost device and what the current device can do. Apart from the other
// members, which these call out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TRenderD3DInterface.h"
#include "TInputDXInterface.h"
#include "TKernelInterface.h"
#include "TDebugText.h"
#include "TNullFile.h"
#include "TResource.h"

extern "C" IDirect3D8* __stdcall Direct3DCreate8(UINT sdkVersion);
extern "C" const char* __stdcall DXGetErrorString8A(HRESULT result);
extern "C" const char* __stdcall DXGetErrorDescription8A(HRESULT result);

namespace Toshi {

static const UINT D3D_SDK_VERSION = 120;

// The renderer's text on the screen; not exported, so only what is called here is declared
class TDebugTextD3D : public TDebugText
{
public:
    void f10004ea0();
    void f10004ec0();
};

// By DEPTHSTENCILFORMAT
static _D3DFORMAT s_aeDepthStencilFormats[] =                           // 0x744c8
{
    D3DFMT_D16,
    D3DFMT_D15S1,
    D3DFMT_D24X8,
    D3DFMT_D24S8,
    D3DFMT_D32
};

static bool __stdcall ResetResource(TResource* resource, void* userData)        // name: callee
{
    resource->OnResetDevice();
    return true;
}

static bool __stdcall LoseResource(TResource* resource, void* userData)         // name: callee
{
    resource->OnLostDevice();
    return true;
}

bool TRenderD3DInterface::Create(TKernelInterface* kernel)
{
    if (TRenderInterface::Create(kernel))
    {
        m_pD3D = Direct3DCreate8(D3D_SDK_VERSION);
        if (!m_pD3D)
        {
            FailedD3DMessageBox();
            return false;
        }
        BuildAdapterDatabase();
        CreateAcceleratorTable();
        if (GetMSWindow()->Create(this, m_sClass.GetName()))
        {
            LoadShaders();
            CreateSystemResources();
            TWString(L"Created TRenderD3DInterface\n").Print();
            return true;
        }
    }
    return false;
}

TD3DAdapter::Mode::Device* TRenderD3DInterface::GetCurrentDevice() const
{
    return m_pCurrentDevice;
}

unsigned int TRenderD3DInterface::GetMaxTextureHeight()
{
    return GetCurrentDevice()->GetD3DDeviceCaps()->MaxTextureHeight;
}

unsigned int TRenderD3DInterface::GetMaxTextureWidth()
{
    return GetCurrentDevice()->GetD3DDeviceCaps()->MaxTextureWidth;
}

_D3DFORMAT TRenderD3DInterface::GetD3DDepthStencilFormat(TRenderAdapter::Mode::Device::DEPTHSTENCILFORMAT format)
{
    return s_aeDepthStencilFormats[format];
}

const char* TRenderD3DInterface::D3DGetErrorString(long result)
{
    return DXGetErrorString8A(result);
}

const char* TRenderD3DInterface::D3DGetErrorDescriptionString(long result)
{
    return DXGetErrorDescription8A(result);
}

// Whether the current device can use the format for its textures
bool TRenderD3DInterface::IsTextureFormatSupported(_D3DFORMAT format)
{
    TD3DAdapter* adapter = static_cast<TD3DAdapter*>(GetCurrentDevice()->GetMode()->GetAdapter());
    return SUCCEEDED(m_pD3D->CheckDeviceFormat(adapter->GetAdapterIndex(),
                                               adapter->GetD3DDeviceType(GetRenderer()->GetCurrentDevice()->GetDeviceIndex()),
                                               m_oPresentParams.BackBufferFormat, 0, D3DRTYPE_TEXTURE, format));
}

// Writes a failed call to the log and to the debugger
void TRenderD3DInterface::TD3DAssert(long result, const char* message)
{
    if (FAILED(result))
    {
        TCString text;
        if (!message)
        {
            message = "D3D Error";
        }
        text.Format("> %s: D3D Error [%s] : Description [%s] !\n", message, DXGetErrorString8A(result), DXGetErrorDescription8A(result));
        text.Print();
        OutputDebugStringA(text);
    }
}

// The game waits until the device is back
void TRenderD3DInterface::LostDevice()
{
    GetKernelInterface()->Pause(true);
    TInputInterface* input = TInputDXInterface::GetInterface();
    if (input)
    {
        input->UnacquireAll();
        input->FlushAll();
        input->StopAllRepeats();
    }
    if (!m_bDeviceLost)
    {
        m_bDeviceLost = true;
        GetResourceTree()->RecurseSimple(LoseResource, 0, 0);
        if (m_pDebugText)
        {
            static_cast<TDebugTextD3D*>(m_pDebugText)->f10004ec0();
        }
        FlushDyingResources();
        GetKernelInterface()->Pause(true);
    }
}

void TRenderD3DInterface::ResetDevice()
{
    if (m_bDeviceLost == true)
    {
        HRESULT result = m_pD3DDevice->Reset(&m_oPresentParams);
        TD3DAssert(result, "D3D Reset FAILED!!!");
        if (result == 0)
        {
            GetResourceTree()->RecurseSimple(ResetResource, 0, 0);
            if (m_pDebugText)
            {
                static_cast<TDebugTextD3D*>(m_pDebugText)->f10004ea0();
            }
            SetDefaultRenderStates();
            GetKernelInterface()->Pause(false);
            m_bDeviceLost = false;
        }
    }
    TInputInterface* input = TInputDXInterface::GetInterface();
    if (input)
    {
        input->UnacquireAll();
        input->FlushAll();
        input->StopAllRepeats();
    }
    GetKernelInterface()->Pause(false);
}

// Loads every DLL in the folder of the Direct3D shaders
bool TRenderD3DInterface::LoadShaders()
{
    TCString path;
    TCString pattern;
    TWString(L">Loading D3D Shaders...\n").Print();
    TFileSystem* localFiles = TFileManager::GetFileManager()->FindFileSystem("local");
    path = localFiles->GetPrefix();
    path += "\\Shaders\\D3D\\";
    pattern = path + "*.dll";
    TCString fileName;
    WIN32_FIND_DATAA data;
    HANDLE find = FindFirstFileA(pattern.GetString(0), &data);
    if (find != INVALID_HANDLE_VALUE)
    {
        do
        {
            fileName = path + data.cFileName;
        }
        while (!GetKernelInterface()->LoadInterface(fileName) || FindNextFileA(find, &data) == TRUE);
        FindClose(find);
    }
    return true;
}

// Handles the window's messages; stays here for as long as the game is paused
bool TRenderD3DInterface::Update(float deltaTime)
{
    MSG message;
    if (TRenderInterface::Update(deltaTime) == true)
    {
        while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE))
        {
            if (!TranslateAcceleratorA(GetMSWindow()->GetHWND(), GetAcceleratorTable(), &message))
            {
                TranslateMessage(&message);
                DispatchMessageA(&message);
            }
        }
    }
    while (GetKernelInterface()->IsPaused() == true)
    {
        Sleep(1);
        while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE))
        {
            if (!TranslateAcceleratorA(GetMSWindow()->GetHWND(), GetAcceleratorTable(), &message))
            {
                TranslateMessage(&message);
                DispatchMessageA(&message);
            }
        }
    }
    if (m_bExit == true)
    {
        return false;
    }
    return true;
}

} // namespace Toshi
