// Minimal Direct3D 8 interface declarations (only what the game's renderer calls). The member
// order is the public IDirect3DDevice8 / IDirect3D8 vtable order of the DirectX 8 SDK, which the
// renderer's call sites (call [vtable + 4 * slot]) confirm. Parameter types that no code here
// uses are kept opaque.
#ifndef D3D8MIN_H
#define D3D8MIN_H

typedef long HRESULT;
typedef unsigned long DWORD;
typedef unsigned int UINT;

struct _D3DMATRIX
{
    float m[4][4];
};
typedef _D3DMATRIX D3DMATRIX;
enum
{
    D3DUSAGE_WRITEONLY = 0x00000008,
    D3DUSAGE_SOFTWAREPROCESSING = 0x00000010,
    D3DUSAGE_DYNAMIC = 0x00000200
};
enum
{
    D3DLOCK_READONLY = 0x00000010,
    D3DLOCK_NOSYSLOCK = 0x00000800,
    D3DLOCK_NOOVERWRITE = 0x00001000,
    D3DLOCK_DISCARD = 0x00002000
};
enum _D3DFORMAT
{
    D3DFMT_A8R8G8B8 = 21,
    D3DFMT_X8R8G8B8 = 22,
    D3DFMT_A1R5G5B5 = 25,
    D3DFMT_A4R4G4B4 = 26,
    D3DFMT_D32 = 71,
    D3DFMT_D15S1 = 73,
    D3DFMT_D24S8 = 75,
    D3DFMT_D24X8 = 77,
    D3DFMT_D16 = 80,
    D3DFMT_INDEX16 = 101
};
enum
{
    D3DPOOL_DEFAULT = 0,
    D3DPOOL_MANAGED = 1
};
// The layout of a GUID, which this header can't take from windows.h (not every file that includes it includes that)
struct D3DGUIDMIN
{
    DWORD          Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char  Data4[8];
};
// D3DADAPTER_IDENTIFIER8 (0x42C bytes), field names as in the DirectX 8 SDK (its non-Win32 form of DriverVersion).
struct D3DADAPTER_IDENTIFIER8
{
    /* 0x000 */ char  Driver[512];
    /* 0x200 */ char  Description[512];
    /* 0x400 */ DWORD DriverVersionLowPart;
    /* 0x404 */ DWORD DriverVersionHighPart;
    /* 0x408 */ DWORD VendorId;
    /* 0x40C */ DWORD DeviceId;
    /* 0x410 */ DWORD SubSysId;
    /* 0x414 */ DWORD Revision;
    /* 0x418 */ D3DGUIDMIN DeviceIdentifier;
    /* 0x428 */ DWORD WHQLLevel;
};
enum
{
    D3DENUM_NO_WHQL_LEVEL = 0x00000002
};
struct D3DDISPLAYMODE
{
    UINT Width;
    UINT Height;
    UINT RefreshRate;
    int  Format;
};
struct _D3DGAMMARAMP
{
    unsigned short red[256];
    unsigned short green[256];
    unsigned short blue[256];
};
struct IDirect3DBaseTexture8;
struct IDirect3DSurface8;
struct IDirect3DTexture8;
struct tagRECT;
struct _D3DLOCKED_RECT;

enum D3DTRANSFORMSTATETYPE
{
    D3DTS_VIEW = 2,
    D3DTS_PROJECTION = 3,
    D3DTS_WORLD = 256
};

enum D3DTEXTURESTAGESTATETYPE
{
    D3DTSS_COLOROP = 1,
    D3DTSS_COLORARG1 = 2,
    D3DTSS_COLORARG2 = 3,
    D3DTSS_ALPHAOP = 4,
    D3DTSS_ALPHAARG1 = 5,
    D3DTSS_ALPHAARG2 = 6,
    D3DTSS_ADDRESSU = 13,
    D3DTSS_ADDRESSV = 14,
    D3DTSS_MAGFILTER = 16,
    D3DTSS_MINFILTER = 17,
    D3DTSS_MIPFILTER = 18,
    D3DTSS_MIPMAPLODBIAS = 19
};

enum D3DBLEND
{
    D3DBLEND_ZERO = 1,
    D3DBLEND_ONE = 2,
    D3DBLEND_SRCCOLOR = 3,
    D3DBLEND_SRCALPHA = 5,
    D3DBLEND_INVSRCALPHA = 6
};

enum
{
    D3DCLEAR_TARGET = 1,
    D3DCLEAR_ZBUFFER = 2,
    D3DCLEAR_STENCIL = 4
};

// The macros of the Direct3D headers
#define D3DCOLOR_ARGB(a, r, g, b) ((DWORD)((((a) & 0xff) << 24) | (((r) & 0xff) << 16) | (((g) & 0xff) << 8) | ((b) & 0xff)))
#define D3DCOLOR_XRGB(r, g, b) D3DCOLOR_ARGB(0xff, r, g, b)

enum D3DRENDERSTATETYPE
{
    D3DRS_ZENABLE = 7,
    D3DRS_ZWRITEENABLE = 14,
    D3DRS_ALPHATESTENABLE = 15,
    D3DRS_SRCBLEND = 19,
    D3DRS_DESTBLEND = 20,
    D3DRS_CULLMODE = 22,
    D3DRS_ALPHAREF = 24,
    D3DRS_ALPHAFUNC = 25,
    D3DRS_ALPHABLENDENABLE = 27,
    D3DRS_FOGENABLE = 28,
    D3DRS_SPECULARENABLE = 29,
    D3DRS_FOGCOLOR = 34,
    D3DRS_FOGTABLEMODE = 35,
    D3DRS_FOGSTART = 36,
    D3DRS_FOGEND = 37,
    D3DRS_ZBIAS = 47,
    D3DRS_RANGEFOGENABLE = 48,
    D3DRS_LIGHTING = 137,
    D3DRS_FOGVERTEXMODE = 140
};

enum
{
    D3DTADDRESS_WRAP = 1,
    D3DTADDRESS_MIRROR = 2,
    D3DTADDRESS_CLAMP = 3,
    D3DTADDRESS_BORDER = 4,
    D3DTEXF_LINEAR = 2,
    D3DTA_DIFFUSE = 0,
    D3DTA_CURRENT = 1,
    D3DTA_TEXTURE = 2,
    D3DTOP_DISABLE = 1,
    D3DTOP_MODULATE = 4,
    D3DCMP_GREATER = 5,
    D3DCULL_NONE = 1,
    D3DCULL_CW = 2,
    D3DCULL_CCW = 3,
    D3DZB_TRUE = 1,
    D3DFOG_NONE = 0,
    D3DFOG_LINEAR = 3,
    D3DPT_LINELIST = 2,
    D3DPT_TRIANGLELIST = 4,
    D3DPT_TRIANGLESTRIP = 5,
    D3DFVF_XYZ = 0x002,
    D3DFVF_DIFFUSE = 0x040,
    D3DFVF_TEX1 = 0x100,
    D3DFVF_TEX2 = 0x200
};

struct IDirect3DDevice8;
struct IDirect3DIndexBuffer8;
struct IDirect3DVertexBuffer8;

struct IDirect3DDevice8
{
    virtual HRESULT __stdcall QueryInterface(const void* iid, void** object) = 0;       // 0
    virtual unsigned long __stdcall AddRef() = 0;                                       // 1
    virtual unsigned long __stdcall Release() = 0;                                      // 2
    virtual HRESULT __stdcall TestCooperativeLevel() = 0;                               // 3
    virtual UINT __stdcall GetAvailableTextureMem() = 0;                                // 4
    virtual HRESULT __stdcall ResourceManagerDiscardBytes(DWORD bytes) = 0;             // 5
    virtual HRESULT __stdcall GetDirect3D(void** d3d) = 0;                              // 6
    virtual HRESULT __stdcall GetDeviceCaps(void* caps) = 0;                            // 7
    virtual HRESULT __stdcall GetDisplayMode(void* mode) = 0;                           // 8
    virtual HRESULT __stdcall GetCreationParameters(void* parameters) = 0;              // 9
    virtual HRESULT __stdcall SetCursorProperties(UINT x, UINT y, IDirect3DSurface8* bitmap) = 0; // 10
    virtual void __stdcall SetCursorPosition(int x, int y, DWORD flags) = 0;            // 11
    virtual int __stdcall ShowCursor(int show) = 0;                                     // 12
    virtual HRESULT __stdcall CreateAdditionalSwapChain(void* params, void** chain) = 0; // 13
    virtual HRESULT __stdcall Reset(void* presentParameters) = 0;                       // 14
    virtual HRESULT __stdcall Present(const void* src, const void* dst, void* window, const void* dirty) = 0; // 15
    virtual HRESULT __stdcall GetBackBuffer(UINT index, int type, IDirect3DSurface8** buffer) = 0; // 16
    virtual HRESULT __stdcall GetRasterStatus(void* status) = 0;                        // 17
    virtual void __stdcall SetGammaRamp(DWORD flags, const _D3DGAMMARAMP* ramp) = 0;   // 18
    virtual void __stdcall GetGammaRamp(_D3DGAMMARAMP* ramp) = 0;                       // 19
    virtual HRESULT __stdcall CreateTexture(UINT width, UINT height, UINT levels, DWORD usage, int format, int pool, IDirect3DTexture8** texture) = 0; // 20
    virtual HRESULT __stdcall CreateVolumeTexture(UINT, UINT, UINT, UINT, DWORD, int, int, void**) = 0; // 21
    virtual HRESULT __stdcall CreateCubeTexture(UINT, UINT, DWORD, int, int, void**) = 0; // 22
    virtual HRESULT __stdcall CreateVertexBuffer(UINT length, DWORD usage, DWORD fvf, int pool, void** buffer) = 0; // 23
    virtual HRESULT __stdcall CreateIndexBuffer(UINT length, DWORD usage, int format, int pool, void** buffer) = 0; // 24
    virtual HRESULT __stdcall CreateRenderTarget(UINT, UINT, int, int, int, IDirect3DSurface8**) = 0; // 25
    virtual HRESULT __stdcall CreateDepthStencilSurface(UINT, UINT, int, int, IDirect3DSurface8**) = 0; // 26
    virtual HRESULT __stdcall CreateImageSurface(UINT, UINT, int, IDirect3DSurface8**) = 0; // 27
    virtual HRESULT __stdcall CopyRects(IDirect3DSurface8*, const void*, UINT, IDirect3DSurface8*, const void*) = 0; // 28
    virtual HRESULT __stdcall UpdateTexture(IDirect3DBaseTexture8*, IDirect3DBaseTexture8*) = 0; // 29
    virtual HRESULT __stdcall GetFrontBuffer(IDirect3DSurface8*) = 0;                   // 30
    virtual HRESULT __stdcall SetRenderTarget(IDirect3DSurface8*, IDirect3DSurface8*) = 0; // 31
    virtual HRESULT __stdcall GetRenderTarget(IDirect3DSurface8**) = 0;                 // 32
    virtual HRESULT __stdcall GetDepthStencilSurface(IDirect3DSurface8**) = 0;          // 33
    virtual HRESULT __stdcall BeginScene() = 0;                                         // 34
    virtual HRESULT __stdcall EndScene() = 0;                                           // 35
    virtual HRESULT __stdcall Clear(DWORD count, const void* rects, DWORD flags, DWORD colour, float z, DWORD stencil) = 0; // 36
    virtual HRESULT __stdcall SetTransform(D3DTRANSFORMSTATETYPE state, const D3DMATRIX* matrix) = 0; // 37
    virtual HRESULT __stdcall GetTransform(D3DTRANSFORMSTATETYPE state, D3DMATRIX* matrix) = 0; // 38
    virtual HRESULT __stdcall MultiplyTransform(D3DTRANSFORMSTATETYPE state, const D3DMATRIX* matrix) = 0; // 39
    virtual HRESULT __stdcall SetViewport(const void* viewport) = 0;                    // 40
    virtual HRESULT __stdcall GetViewport(void* viewport) = 0;                          // 41
    virtual HRESULT __stdcall SetMaterial(const void* material) = 0;                    // 42
    virtual HRESULT __stdcall GetMaterial(void* material) = 0;                          // 43
    virtual HRESULT __stdcall SetLight(DWORD index, const void* light) = 0;             // 44
    virtual HRESULT __stdcall GetLight(DWORD index, void* light) = 0;                   // 45
    virtual HRESULT __stdcall LightEnable(DWORD index, int enable) = 0;                 // 46
    virtual HRESULT __stdcall GetLightEnable(DWORD index, int* enable) = 0;             // 47
    virtual HRESULT __stdcall SetClipPlane(DWORD index, const float* plane) = 0;        // 48
    virtual HRESULT __stdcall GetClipPlane(DWORD index, float* plane) = 0;              // 49
    virtual HRESULT __stdcall SetRenderState(int state, DWORD value) = 0;               // 50
    virtual HRESULT __stdcall GetRenderState(int state, DWORD* value) = 0;              // 51
    virtual HRESULT __stdcall BeginStateBlock() = 0;                                    // 52
    virtual HRESULT __stdcall EndStateBlock(DWORD* token) = 0;                          // 53
    virtual HRESULT __stdcall ApplyStateBlock(DWORD token) = 0;                         // 54
    virtual HRESULT __stdcall CaptureStateBlock(DWORD token) = 0;                       // 55
    virtual HRESULT __stdcall DeleteStateBlock(DWORD token) = 0;                        // 56
    virtual HRESULT __stdcall CreateStateBlock(int type, DWORD* token) = 0;             // 57
    virtual HRESULT __stdcall SetClipStatus(const void* status) = 0;                    // 58
    virtual HRESULT __stdcall GetClipStatus(void* status) = 0;                          // 59
    virtual HRESULT __stdcall GetTexture(DWORD stage, IDirect3DBaseTexture8** texture) = 0; // 60
    virtual HRESULT __stdcall SetTexture(DWORD stage, IDirect3DBaseTexture8* texture) = 0; // 61
    virtual HRESULT __stdcall GetTextureStageState(DWORD stage, D3DTEXTURESTAGESTATETYPE type, DWORD* value) = 0; // 62
    virtual HRESULT __stdcall SetTextureStageState(DWORD stage, D3DTEXTURESTAGESTATETYPE type, DWORD value) = 0; // 63
    virtual HRESULT __stdcall ValidateDevice(DWORD* passes) = 0;                        // 64
    virtual HRESULT __stdcall GetInfo(DWORD id, void* info, DWORD size) = 0;            // 65
    virtual HRESULT __stdcall SetPaletteEntries(UINT number, const void* entries) = 0;  // 66
    virtual HRESULT __stdcall GetPaletteEntries(UINT number, void* entries) = 0;        // 67
    virtual HRESULT __stdcall SetCurrentTexturePalette(UINT number) = 0;                // 68
    virtual HRESULT __stdcall GetCurrentTexturePalette(UINT* number) = 0;               // 69
    virtual HRESULT __stdcall DrawPrimitive(int type, UINT start, UINT count) = 0;      // 70
    virtual HRESULT __stdcall DrawIndexedPrimitive(int type, UINT minIndex, UINT numVertices, UINT startIndex, UINT primCount) = 0; // 71
    virtual HRESULT __stdcall DrawPrimitiveUP(int type, UINT count, const void* data, UINT stride) = 0; // 72
    virtual HRESULT __stdcall DrawIndexedPrimitiveUP(int type, UINT minIndex, UINT numVertices, UINT primCount, const void* indices, int indexFormat, const void* vertices, UINT stride) = 0; // 73
    virtual HRESULT __stdcall ProcessVertices(UINT, UINT, UINT, IDirect3DVertexBuffer8*, DWORD) = 0; // 74
    virtual HRESULT __stdcall CreateVertexShader(const DWORD* declaration, const DWORD* function, DWORD* handle, DWORD usage) = 0; // 75
    virtual HRESULT __stdcall SetVertexShader(DWORD handle) = 0;                        // 76
    virtual HRESULT __stdcall GetVertexShader(DWORD* handle) = 0;                       // 77
    virtual HRESULT __stdcall DeleteVertexShader(DWORD handle) = 0;                     // 78
    virtual HRESULT __stdcall SetVertexShaderConstant(DWORD reg, const void* data, DWORD count) = 0; // 79
    virtual HRESULT __stdcall GetVertexShaderConstant(DWORD reg, void* data, DWORD count) = 0; // 80
    virtual HRESULT __stdcall GetVertexShaderDeclaration(DWORD handle, void* data, DWORD* size) = 0; // 81
    virtual HRESULT __stdcall GetVertexShaderFunction(DWORD handle, void* data, DWORD* size) = 0; // 82
    virtual HRESULT __stdcall SetStreamSource(UINT number, IDirect3DVertexBuffer8* data, UINT stride) = 0; // 83
    virtual HRESULT __stdcall GetStreamSource(UINT number, IDirect3DVertexBuffer8** data, UINT* stride) = 0; // 84
    virtual HRESULT __stdcall SetIndices(IDirect3DIndexBuffer8* data, UINT baseVertex) = 0; // 85
    virtual HRESULT __stdcall GetIndices(IDirect3DIndexBuffer8** data, UINT* baseVertex) = 0; // 86
    virtual HRESULT __stdcall CreatePixelShader(const DWORD* function, DWORD* handle) = 0; // 87
    virtual HRESULT __stdcall SetPixelShader(DWORD handle) = 0;                         // 88
    virtual HRESULT __stdcall GetPixelShader(DWORD* handle) = 0;                        // 89
    virtual HRESULT __stdcall DeletePixelShader(DWORD handle) = 0;                      // 90
    virtual HRESULT __stdcall SetPixelShaderConstant(DWORD reg, const void* data, DWORD count) = 0; // 91
};

enum
{
    D3DRTYPE_TEXTURE = 3
};

enum D3DDEVTYPE
{
    D3DDEVTYPE_HAL = 1,
    D3DDEVTYPE_REF = 2,
    D3DDEVTYPE_SW = 3
};

enum D3DMULTISAMPLE_TYPE
{
    D3DMULTISAMPLE_NONE = 0
};

enum D3DSWAPEFFECT
{
    D3DSWAPEFFECT_DISCARD = 1
};

enum D3DBACKBUFFER_TYPE
{
    D3DBACKBUFFER_TYPE_MONO = 0
};

// D3DPRESENT_PARAMETERS (0x34 bytes), field names as in the DirectX 8 SDK.
struct D3DPRESENT_PARAMETERS
{
    UINT BackBufferWidth;
    UINT BackBufferHeight;
    _D3DFORMAT BackBufferFormat;
    UINT BackBufferCount;
    int MultiSampleType;
    int SwapEffect;
    struct HWND__* hDeviceWindow;
    int Windowed;
    int EnableAutoDepthStencil;
    _D3DFORMAT AutoDepthStencilFormat;
    DWORD Flags;
    UINT FullScreen_RefreshRateInHz;
    UINT FullScreen_PresentationInterval;
};

// D3DCAPS8 (0xD4 bytes), field names as in the DirectX 8 SDK.
struct D3DCAPS8
{
    /* 0x00 */ D3DDEVTYPE DeviceType;
    /* 0x04 */ UINT AdapterOrdinal;
    /* 0x08 */ DWORD Caps;
    /* 0x0C */ DWORD Caps2;
    /* 0x10 */ DWORD Caps3;
    /* 0x14 */ DWORD PresentationIntervals;
    /* 0x18 */ DWORD CursorCaps;
    /* 0x1C */ DWORD DevCaps;
    /* 0x20 */ DWORD PrimitiveMiscCaps;
    /* 0x24 */ DWORD RasterCaps;
    /* 0x28 */ DWORD ZCmpCaps;
    /* 0x2C */ DWORD SrcBlendCaps;
    /* 0x30 */ DWORD DestBlendCaps;
    /* 0x34 */ DWORD AlphaCmpCaps;
    /* 0x38 */ DWORD ShadeCaps;
    /* 0x3C */ DWORD TextureCaps;
    /* 0x40 */ DWORD TextureFilterCaps;
    /* 0x44 */ DWORD CubeTextureFilterCaps;
    /* 0x48 */ DWORD VolumeTextureFilterCaps;
    /* 0x4C */ DWORD TextureAddressCaps;
    /* 0x50 */ DWORD VolumeTextureAddressCaps;
    /* 0x54 */ DWORD LineCaps;
    /* 0x58 */ DWORD MaxTextureWidth;
    /* 0x5C */ DWORD MaxTextureHeight;
    /* 0x60 */ DWORD MaxVolumeExtent;
    /* 0x64 */ DWORD MaxTextureRepeat;
    /* 0x68 */ DWORD MaxTextureAspectRatio;
    /* 0x6C */ DWORD MaxAnisotropy;
    /* 0x70 */ float MaxVertexW;
    /* 0x74 */ float GuardBandLeft;
    /* 0x78 */ float GuardBandTop;
    /* 0x7C */ float GuardBandRight;
    /* 0x80 */ float GuardBandBottom;
    /* 0x84 */ float ExtentsAdjust;
    /* 0x88 */ DWORD StencilCaps;
    /* 0x8C */ DWORD FVFCaps;
    /* 0x90 */ DWORD TextureOpCaps;
    /* 0x94 */ DWORD MaxTextureBlendStages;
    /* 0x98 */ DWORD MaxSimultaneousTextures;
    /* 0x9C */ DWORD VertexProcessingCaps;
    /* 0xA0 */ DWORD MaxActiveLights;
    /* 0xA4 */ DWORD MaxUserClipPlanes;
    /* 0xA8 */ DWORD MaxVertexBlendMatrices;
    /* 0xAC */ DWORD MaxVertexBlendMatrixIndex;
    /* 0xB0 */ float MaxPointSize;
    /* 0xB4 */ DWORD MaxPrimitiveCount;
    /* 0xB8 */ DWORD MaxVertexIndex;
    /* 0xBC */ DWORD MaxStreams;
    /* 0xC0 */ DWORD MaxStreamStride;
    /* 0xC4 */ DWORD VertexShaderVersion;
    /* 0xC8 */ DWORD MaxVertexShaderConst;
    /* 0xCC */ DWORD PixelShaderVersion;
    /* 0xD0 */ float MaxPixelShaderValue;
};

// D3DCAPS8::RasterCaps
#define D3DPRASTERCAPS_MIPMAPLODBIAS 0x00002000L

struct IDirect3D8
{
    virtual HRESULT __stdcall QueryInterface(const void* iid, void** object) = 0;       // 0
    virtual unsigned long __stdcall AddRef() = 0;                                       // 1
    virtual unsigned long __stdcall Release() = 0;                                      // 2
    virtual HRESULT __stdcall RegisterSoftwareDevice(void* initializeFunction) = 0;     // 3
    virtual UINT __stdcall GetAdapterCount() = 0;                                       // 4
    virtual HRESULT __stdcall GetAdapterIdentifier(UINT adapter, DWORD flags, void* identifier) = 0; // 5
    virtual UINT __stdcall GetAdapterModeCount(UINT adapter) = 0;                       // 6
    virtual HRESULT __stdcall EnumAdapterModes(UINT adapter, UINT mode, void* displayMode) = 0; // 7
    virtual HRESULT __stdcall GetAdapterDisplayMode(UINT adapter, void* displayMode) = 0; // 8
    virtual HRESULT __stdcall CheckDeviceType(UINT, D3DDEVTYPE, int, int, int) = 0;     // 9
    virtual HRESULT __stdcall CheckDeviceFormat(UINT, D3DDEVTYPE, int, DWORD, int, int) = 0; // 10
    virtual HRESULT __stdcall CheckDeviceMultiSampleType(UINT, D3DDEVTYPE, int, int, int) = 0; // 11
    virtual HRESULT __stdcall CheckDepthStencilMatch(UINT, D3DDEVTYPE, int, int, int) = 0; // 12
    virtual HRESULT __stdcall GetDeviceCaps(UINT adapter, D3DDEVTYPE deviceType, D3DCAPS8* caps) = 0; // 13
    virtual struct HMONITOR__* __stdcall GetAdapterMonitor(UINT adapter) = 0;           // 14
    virtual HRESULT __stdcall CreateDevice(UINT adapter, D3DDEVTYPE deviceType, struct HWND__* focusWindow, DWORD behaviorFlags,
                                           D3DPRESENT_PARAMETERS* presentParameters, IDirect3DDevice8** device) = 0; // 15
};

struct IDirect3DBaseTexture8
{
    virtual HRESULT __stdcall QueryInterface(const void* iid, void** object) = 0;       // 0
    virtual unsigned long __stdcall AddRef() = 0;                                       // 1
    virtual unsigned long __stdcall Release() = 0;                                      // 2
    virtual HRESULT __stdcall GetDevice(IDirect3DDevice8** device) = 0;                 // 3
    virtual HRESULT __stdcall SetPrivateData(const void*, const void*, DWORD, DWORD) = 0; // 4
    virtual HRESULT __stdcall GetPrivateData(const void*, void*, DWORD*) = 0;           // 5
    virtual HRESULT __stdcall FreePrivateData(const void*) = 0;                         // 6
    virtual DWORD __stdcall SetPriority(DWORD priority) = 0;                            // 7
    virtual DWORD __stdcall GetPriority() = 0;                                          // 8
    virtual void __stdcall PreLoad() = 0;                                               // 9
    virtual int __stdcall GetType() = 0;                                                // 10
    virtual DWORD __stdcall SetLOD(DWORD lod) = 0;                                      // 11
    virtual DWORD __stdcall GetLOD() = 0;                                               // 12
    virtual DWORD __stdcall GetLevelCount() = 0;                                        // 13
};

struct IDirect3DTexture8 : public IDirect3DBaseTexture8
{
    virtual HRESULT __stdcall GetLevelDesc(UINT level, void* desc) = 0;                 // 14
    virtual HRESULT __stdcall GetSurfaceLevel(UINT level, IDirect3DSurface8** surface) = 0; // 15
    virtual HRESULT __stdcall LockRect(UINT level, _D3DLOCKED_RECT* locked, const tagRECT* rect, DWORD flags) = 0; // 16
    virtual HRESULT __stdcall UnlockRect(UINT level) = 0;                               // 17
    virtual HRESULT __stdcall AddDirtyRect(const tagRECT* rect) = 0;                    // 18
};

// names: Direct3D 8
struct D3DVIEWPORT8
{
    DWORD X, Y;
    DWORD Width, Height;
    float MinZ, MaxZ;
};

struct D3DSURFACE_DESC
{
    int   Format;
    int   Type;
    DWORD Usage;
    int   Pool;
    UINT  Size;
    int   MultiSampleType;
    UINT  Width, Height;
};

struct IDirect3DSurface8
{
    virtual HRESULT __stdcall QueryInterface(const void* iid, void** object) = 0;       // 0
    virtual unsigned long __stdcall AddRef() = 0;                                       // 1
    virtual unsigned long __stdcall Release() = 0;                                      // 2
    virtual HRESULT __stdcall GetDevice(IDirect3DDevice8** device) = 0;                 // 3
    virtual HRESULT __stdcall SetPrivateData(const void*, const void*, DWORD, DWORD) = 0; // 4
    virtual HRESULT __stdcall GetPrivateData(const void*, void*, DWORD*) = 0;           // 5
    virtual HRESULT __stdcall FreePrivateData(const void*) = 0;                         // 6
    virtual HRESULT __stdcall GetContainer(const void* iid, void** container) = 0;      // 7
    virtual HRESULT __stdcall GetDesc(D3DSURFACE_DESC* desc) = 0;                       // 8
    virtual HRESULT __stdcall LockRect(_D3DLOCKED_RECT* locked, const tagRECT* rect, DWORD flags) = 0; // 9
    virtual HRESULT __stdcall UnlockRect() = 0;                                         // 10
};

struct IDirect3DIndexBuffer8
{
    virtual HRESULT __stdcall QueryInterface(const void* iid, void** object) = 0;       // 0
    virtual unsigned long __stdcall AddRef() = 0;                                       // 1
    virtual unsigned long __stdcall Release() = 0;                                      // 2
    virtual HRESULT __stdcall GetDevice(IDirect3DDevice8** device) = 0;                 // 3
    virtual HRESULT __stdcall SetPrivateData(const void*, const void*, DWORD, DWORD) = 0; // 4
    virtual HRESULT __stdcall GetPrivateData(const void*, void*, DWORD*) = 0;           // 5
    virtual HRESULT __stdcall FreePrivateData(const void*) = 0;                         // 6
    virtual DWORD __stdcall SetPriority(DWORD priority) = 0;                            // 7
    virtual DWORD __stdcall GetPriority() = 0;                                          // 8
    virtual void __stdcall PreLoad() = 0;                                               // 9
    virtual int __stdcall GetType() = 0;                                                // 10
    virtual HRESULT __stdcall Lock(UINT offset, UINT size, unsigned char** data, DWORD flags) = 0; // 11
    virtual HRESULT __stdcall Unlock() = 0;                                             // 12
    virtual HRESULT __stdcall GetDesc(void* desc) = 0;                                  // 13
};

struct D3DVERTEXBUFFER_DESC
{
    int Format;
    int Type;
    DWORD Usage;
    int Pool;
    UINT Size;
    DWORD FVF;
};

struct IDirect3DVertexBuffer8
{
    virtual HRESULT __stdcall QueryInterface(const void* iid, void** object) = 0;       // 0
    virtual unsigned long __stdcall AddRef() = 0;                                       // 1
    virtual unsigned long __stdcall Release() = 0;                                      // 2
    virtual HRESULT __stdcall GetDevice(IDirect3DDevice8** device) = 0;                 // 3
    virtual HRESULT __stdcall SetPrivateData(const void*, const void*, DWORD, DWORD) = 0; // 4
    virtual HRESULT __stdcall GetPrivateData(const void*, void*, DWORD*) = 0;           // 5
    virtual HRESULT __stdcall FreePrivateData(const void*) = 0;                         // 6
    virtual DWORD __stdcall SetPriority(DWORD priority) = 0;                            // 7
    virtual DWORD __stdcall GetPriority() = 0;                                          // 8
    virtual void __stdcall PreLoad() = 0;                                               // 9
    virtual int __stdcall GetType() = 0;                                                // 10
    virtual HRESULT __stdcall Lock(UINT offset, UINT size, unsigned char** data, DWORD flags) = 0; // 11
    virtual HRESULT __stdcall Unlock() = 0;                                             // 12
    virtual HRESULT __stdcall GetDesc(void* desc) = 0;                                  // 13
};


// original macro: the unconditional "if (p)" inside an already tested "if (p)" shows up the same way in
// TRenderD3DInterface::DestroyDisplay and in both block DestroyHAL functions (the usual DirectX sample macro).
#define SAFE_RELEASE(p) { if (p) { (p)->Release(); } }
// original macro: the doubled null test in TTerrainShaderHAL::OnLostDevice, whose second branch skips the store too
#define SAFE_RELEASE_CLEAR(p) { if (p) { (p)->Release(); (p) = 0; } }

#endif
