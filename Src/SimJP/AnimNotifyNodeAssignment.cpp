// AnimNotifyNode (SimJP.exe): assignment.
#include "AnimNotifyNode.h"

AnimNotifyNode& AnimNotifyNode::operator=(const AnimNotifyNode& other)
{
    Toshi::TNodeList<AnimNotifyNode>::TNode::operator=(other);
    m_unk0C = other.m_unk0C;
    return *this;
}
