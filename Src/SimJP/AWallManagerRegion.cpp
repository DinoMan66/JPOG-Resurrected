// AWallManager: the walls of a region are drawn again.
#include "AWallManager.h"

void AWallManager::SetRenderBufDirty(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom)
{
    for (unsigned int x = left; x < right; x += 0x20)
    {
        for (unsigned int y = top; y < bottom; y += 0x20)
        {
            SetRenderBufDirty(x, y);
        }
    }
}
