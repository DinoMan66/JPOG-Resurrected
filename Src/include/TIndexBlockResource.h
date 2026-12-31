// Toshi::TIndexBlockResource (TRenderD3DInterface.dll, TD3DIndexBlockResource.cpp) - a Direct3D
// index buffer shared by the index pools attached to it. Size 0x54.
#ifndef TINDEXBLOCKRESOURCE_H
#define TINDEXBLOCKRESOURCE_H
#include "TResource.h"
#include "TIndexPoolResourceInterface.h"
#include "TFreeList.h"
#include "TRenderD3DAPI.h"
#include "d3d8min.h"

namespace Toshi {

class TIndexFactoryResource;
class TIndexPoolResource;

class TRENDERD3D_API TIndexBlockResource : public TResource
{
    TOSHI_DECLARE_CLASS(TIndexBlockResource)
    TOSHI_FREELIST_DECLARE()
public:
    // What the renderer needs to draw from a block: the Direct3D buffer and the first index of the pool in it.
    class HALBuffer
    {
    public:
        HALBuffer() : m_usIndexOffset(0), m_pD3DIndexBuffer(0) {}

        /* 0x0 */ unsigned short         m_usIndexOffset;       // name: guess (set by TIndexPoolResource::GetHAL)
        /* 0x4 */ IDirect3DIndexBuffer8* m_pD3DIndexBuffer;
    };

    TIndexBlockResource();
    virtual ~TIndexBlockResource();

    virtual bool Validate();
    virtual void Invalidate();
    virtual bool OnLostDevice();
    virtual bool OnResetDevice();

    bool Create(TIndexFactoryResource* factory, unsigned short maxIndices, unsigned int flags);
    bool AttachPool(TIndexPoolResource* pool);
    bool DetachPool(TIndexPoolResource* pool);
    bool CanFit(TIndexPoolResource* pool);
    bool GetHAL(HALBuffer* buffer);
    bool Lock(TIndexPoolResourceInterface::LockBuffer* buffer, unsigned short numIndices);
    void Unlock();
    bool IsLocked();
    void ChildIndexUsedChanged(int delta);
    unsigned int GetFlags();
    unsigned int GetIndicesUsed() const;
    unsigned short GetMaxIndices() const;
    TIndexFactoryResource* GetFactory();

    static int s_iHALMemoryUsage;

protected:
    bool CreateHAL();
    void DestroyHAL();

private:

    /* 0x30 */ TIndexFactoryResource* m_pFactory;
    /* 0x34 */ unsigned int           m_uiFlags;
    /* 0x38 */ unsigned short         m_usMaxIndices;
    /* 0x3C */ unsigned int                    m_uiNextIndex;     // name: caller (Lock): the first free index of a dynamic buffer
    /* 0x40 */ unsigned int           m_uiIndicesUsed;
    /* 0x44 */ unsigned int           m_uiLockCount;
    /* 0x48 */ int                    m_unk48;
    /* 0x4C */ HALBuffer              m_oHAL;
};

} // namespace Toshi
#endif
