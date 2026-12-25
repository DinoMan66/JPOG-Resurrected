// ACamera: the black margins of the wide screen view.
#include "ACamera.h"

float ACamera::GetWideScreenMarginInGuiCoords() const
{
    if (GetFlag(static_cast<FLAGS>(0x13)))
    {
        Toshi::TVector2 size;
        GetGuiScreenSize(size);
        return size.y / 10.0f;
    }
    return 0.0f;
}

float ACamera::GetWideScreenMargin() const
{
    if (GetFlag(static_cast<FLAGS>(0x13)))
    {
        Toshi::TVector2 size;
        GetRenderScreenSize(size);
        return size.y / 10.0f;
    }
    return 0.0f;
}

ACamera::ACamera(const ACamera& other)
{
    operator=(other);
}
