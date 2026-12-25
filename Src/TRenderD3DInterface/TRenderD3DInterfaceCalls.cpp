// TRenderD3DInterface: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TRenderD3DInterface.h"
#include "TRenderCaptureD3D.h"
#include "TRenderContextD3D.h"
#include "TModelD3D.h"
#include "TTextureResource.h"
#include "TDebugText.h"
#include "TMath.h"

namespace Toshi {

void TRenderD3DInterface::CreateAcceleratorTable()
{
    DestroyAcceleratorTable();
    ACCEL accelerators[2];
    accelerators[0].fVirt = FVIRTKEY;
    accelerators[0].key = VK_ESCAPE;
    accelerators[0].cmd = 0;
    accelerators[1].fVirt = FALT;
    accelerators[1].key = VK_RETURN;
    accelerators[1].cmd = 1;
    m_hAccelTable = ::CreateAcceleratorTable(accelerators, 2);
}

} // namespace Toshi
