// AWallManager: goes over the walls of an area.
#include "AWallManager.h"

AWallManager::AreaIterator AWallManager::AreaIteratorBegin(int left, int top, int right, int bottom)
{
    return AreaIterator(left, top, right, bottom, this);
}

const AWallManager::AreaIterator& AWallManager::AreaIteratorEnd() const
{
    return m_oAreaEnd;
}

// The walls of the 32 x 32 square with this point are drawn again
void AWallManager::SetRenderBufDirty(unsigned int x, unsigned int z)
{
    unsigned int index = ((x >> 5) & 0xF) + (((z >> 5) & 0xF) << 4);
    m_pRenderBufs[index].f5f1fd0(0xFFFFFFFF, 0xFFFFFFFF);
    m_pRenderBufs[index].f5f10c0();
}
