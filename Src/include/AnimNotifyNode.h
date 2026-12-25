// AnimNotifyNode (SimJP.exe): a node of an intrusive list; only its construction and destruction are written so far.
#ifndef ANIMNOTIFYNODE_H
#define ANIMNOTIFYNODE_H

#include "TNodeList.h"

struct AnimNotifyNode : public Toshi::TNodeList<AnimNotifyNode>::TNode
{
public:
    ~AnimNotifyNode();

public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AnimNotifyNode() {}

public:
    /* 0x0C */ int m_unk0C;

    AnimNotifyNode& operator=(const AnimNotifyNode& other);
};

#endif
