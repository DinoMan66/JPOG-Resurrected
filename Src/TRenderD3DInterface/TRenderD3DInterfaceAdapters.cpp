// TRenderD3DInterface::BuildAdapterDatabase: one TD3DAdapter for each display adapter Direct3D reports, with its
// identifier, its desktop mode, its devices and its modes, added to the renderer's adapter list.
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TRenderD3DInterface.h"
#include "TD3DAdapter.h"

namespace Toshi {

void TRenderD3DInterface::BuildAdapterDatabase()
{
    UINT count = m_pD3D->GetAdapterCount();
    for (UINT i = 0; i < count; i++) {
        TD3DAdapter* adapter = new TD3DAdapter();
        adapter->SetAdapterIndex(i);
        m_pD3D->GetAdapterIdentifier(i, D3DENUM_NO_WHQL_LEVEL, adapter->GetD3DIdentifier());
        D3DDISPLAYMODE displayMode;
        m_pD3D->GetAdapterDisplayMode(i, &displayMode);
        adapter->UpdateDriverInfo();
        adapter->SetDesktopDisplayMode(&displayMode);
        adapter->EnumerateDevices(this);
        adapter->EnumerateModes(this);
        GetAdapterList()->InsertTail(adapter);
    }
}

} // namespace Toshi
