// Toshi::TD3DAdapter / Mode / Device (TRenderD3DInterface.dll, not exported) - the display adapters Direct3D finds.
// The layout follows TRenderD3DInterface::BuildAdapterDatabase (0x97f0), which builds them: an adapter is 0x6A8
// bytes, with its desktop mode (0x220 bytes) inside it, and each mode holds two devices of 0xFC bytes, built by
// the Device constructor (0x7690). The adapter and mode constructors are inline (BuildAdapterDatabase stores their
// vtables itself).
#ifndef TD3DADAPTER_H
#define TD3DADAPTER_H
#include "TRenderAdapter.h"
#include "TCString.h"
#include "d3d8min.h"

namespace Toshi {

class TRenderD3DInterface;

class TD3DAdapter : public TRenderAdapter
{
public:
    class Mode : public TRenderAdapter::Mode
    {
    public:
        class Device : public TRenderAdapter::Mode::Device
        {
        public:
            Device();                                                   // 0x7690

            virtual TRenderAdapter::Mode* GetMode() const;
            virtual unsigned int GetDeviceIndex() const;
            virtual const char* GetTypeString() const;
            virtual bool IsSoftware() const;
            virtual bool CanRenderWindowed() const;
            virtual bool SupportsHardwareTransfomations() const;
            virtual bool IsDepthStencilFormatSupported(unsigned int index) const;

            D3DCAPS8* GetD3DDeviceCaps();                               // name: guess (0x7740)
            DWORD GetD3DBehaviorFlags();                                // name: caller (0x7730, IDirect3D8::CreateDevice)

        private:
            /* 0x10 */ D3DCAPS8      m_oCaps;
            /* 0xE4 */ DWORD         m_uiBehaviorFlags;
            /* 0xE8 */ unsigned int  m_unkE8;
            /* 0xEC */ unsigned int  m_unkEC;
            /* 0xF0 */ bool          m_abUnkF0[10];                    // the constructor clears each one
        };

        Mode() {}

        virtual TRenderAdapter* GetAdapter() const;
        virtual unsigned int GetModeIndex() const;
        virtual unsigned int GetWidth() const;
        virtual unsigned int GetHeight() const;
        virtual bool Is32Bit() const;
        virtual bool Is16Bit() const;
        virtual unsigned int GetRefreshRate() const;
        virtual TRenderAdapter::Mode::Device* GetDevice(unsigned int index);

        _D3DFORMAT GetBackBufferFormat(unsigned int colourDepth);       // name: caller (0x77d0)
        D3DDISPLAYMODE* GetD3DDisplayMode();                            // name: guess (0x7810, returns +0x14)
        void SetD3DDisplayMode(const D3DDISPLAYMODE* displayMode);      // name: guess (0x7830)

    private:
        /* 0x10 */ unsigned int   m_unk10;
        /* 0x14 */ D3DDISPLAYMODE m_oDisplayMode;
        /* 0x24 */ unsigned int   m_unk24;
        /* 0x28 */ Device         m_aDevices[2];
    };

    TD3DAdapter() {}

    virtual unsigned int GetAdapterIndex() const;
    virtual const TCString& GetDriver() const;
    virtual const TCString& GetDriverDescription() const;
    virtual unsigned int GetProductID() const;
    virtual unsigned int GetVersion() const;
    virtual unsigned int GetSubVersion() const;
    virtual unsigned int GetBuild() const;
    virtual const DeviceIdentifier* GetDeviceIdentifier() const;
    virtual int GetNumSupportedDevices() const;

    D3DDEVTYPE GetD3DDeviceType(unsigned int index);   // name: guess (0x79b0)
    void SetDesktopDisplayMode(const D3DDISPLAYMODE* displayMode)
    {
        m_oDesktopMode.SetD3DDisplayMode(displayMode);
    }
    Mode* GetDesktopMode();                             // name: guess (0x7900, returns the mode at +0x44C)
    void EnumerateDevices(TRenderD3DInterface* renderer);  // name: guess (0x72f0)
    void EnumerateModes(TRenderD3DInterface* renderer);    // name: guess (0x7990; its body only calls an empty function)

    void SetAdapterIndex(unsigned int index) { m_uiAdapterIndex = index; }      // name: guess
    D3DADAPTER_IDENTIFIER8* GetD3DIdentifier() { return &m_oIdentifier; }     // name: guess

    // Keeps the identifier's names and numbers (BuildAdapterDatabase)
    void UpdateDriverInfo()                                             // name: guess
    {
        m_sDriver = m_oIdentifier.Driver;
        m_sDriverDescription = m_oIdentifier.Description;
        m_uiDriverVersionLowPart = m_oIdentifier.DriverVersionLowPart;
        m_uiDriverVersionHighPart = m_oIdentifier.DriverVersionHighPart;
        m_uiVendorId = m_oIdentifier.VendorId;
        m_uiDeviceId = m_oIdentifier.DeviceId;
        m_uiSubSysId = m_oIdentifier.SubSysId;
        m_uiRevision = m_oIdentifier.Revision;
        m_oDeviceIdentifier = m_oIdentifier.DeviceIdentifier;
    }

private:
    /* 0x020 */ D3DADAPTER_IDENTIFIER8 m_oIdentifier;
    /* 0x44C */ Mode                   m_oDesktopMode;                  // name: guess
    /* 0x66C */ unsigned int           m_uiAdapterIndex;
    /* 0x670 */ TCString               m_sDriver;
    /* 0x678 */ TCString               m_sDriverDescription;
    /* 0x680 */ DWORD                  m_uiDriverVersionLowPart;
    /* 0x684 */ DWORD                  m_uiDriverVersionHighPart;
    /* 0x688 */ DWORD                  m_uiVendorId;
    /* 0x68C */ DWORD                  m_uiDeviceId;
    /* 0x690 */ DWORD                  m_uiSubSysId;
    /* 0x694 */ DWORD                  m_uiRevision;
    /* 0x698 */ D3DGUIDMIN             m_oDeviceIdentifier;
};

} // namespace Toshi
#endif
