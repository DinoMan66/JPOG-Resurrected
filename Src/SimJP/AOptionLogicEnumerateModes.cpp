// AOptionLogic: the screen resolutions the player can choose from.
#include "AOptionLogic.h"
#include "TRenderAdapter.h"
#include "TRenderInterface.h"

// Modes of 4 : 3 from 640 x 480 that a hardware device supports, each colour depth once
void AOptionLogic::EnumerateModes()
{
    Toshi::TNodeList<Toshi::TRenderAdapter>* adapters = Toshi::TRenderInterface::GetRenderer()->GetAdapterList();
    for (Toshi::TNodeList<Toshi::TRenderAdapter>::Iterator adapter = adapters->Begin(); adapter != Toshi::TNodeList<Toshi::TRenderAdapter>::Iterator(adapters->End()); ++adapter)
    {
        for (Toshi::TNodeList<Toshi::TRenderAdapter::Mode>::Iterator mode = adapter->GetModeList()->Begin();
             mode != Toshi::TNodeList<Toshi::TRenderAdapter::Mode>::Iterator(adapter->GetModeList()->End()); ++mode)
        {
            for (int i = 0; i < adapter->GetNumSupportedDevices(); i++)
            {
                Toshi::TRenderAdapter::Mode::Device* device = mode->GetDevice(i);
                if (device->IsSoftware())
                {
                    continue;
                }
                unsigned int width = device->GetMode()->GetWidth();
                unsigned int height = device->GetMode()->GetHeight();
                if (width >= 640 && height >= 480 && width == height / 3 * 4)
                {
                    if (device->GetMode()->Is16Bit() == true && !ModeExists(width, height, 16))
                    {
                        AddMode(width, height, 16);
                    }
                    if (device->GetMode()->Is32Bit() == true && !ModeExists(width, height, 32))
                    {
                        AddMode(width, height, 32);
                    }
                }
            }
        }
    }
}
