// Z:\Toshi\Source\TKernel\TNodeList.cpp - TGenericNodeList::IsEmpty.
// Own translation unit: the original's RemoveAll/RemoveHead/RemoveTail/DeleteHead/DeleteTail call it out of line.
#include "TGenericLists.h"

namespace Toshi {

bool TGenericNodeList::IsEmpty() const
{
    return m_oRoot.Next() == &m_oRoot ? true : false;
}

} // namespace Toshi
