// AnimNotifyNode (SimJP.exe): a node of an intrusive list; only its construction and destruction are written so far.
#ifndef ANIMNOTIFYNODE_H
#define ANIMNOTIFYNODE_H

#include "TNodeList.h"

struct __declspec(dllexport) AnimNotifyNode : public Toshi::TNodeList<AnimNotifyNode>::TNode
{
    AnimNotifyNode() {}
    ~AnimNotifyNode() {}

    /* 0x0C */ int m_unk0C;
};

#endif
