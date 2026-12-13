// AInstanceObj (SimJP.exe): assignment.
#include "AInstanceObj.h"

AInstanceObj& AInstanceObj::operator=(const AInstanceObj& other)
{
    Toshi::TNodeList<AInstanceObj>::TNode::operator=(other);
    m_unk0C = other.m_unk0C;
    m_unk10 = other.m_unk10;
    return *this;
}
