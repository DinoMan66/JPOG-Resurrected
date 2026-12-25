// AAnimRefPtr (SimJP.exe): assignment.
#include "AAnimRefPtr.h"

AAnimRefPtr& AAnimRefPtr::operator=(const AAnimRefPtr& other)
{
    Toshi::TNodeList<AAnimRefPtr>::TNode::operator=(other);
    m_unk0C = other.m_unk0C;
    return *this;
}
