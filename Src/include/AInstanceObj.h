// AInstanceObj (SimJP.exe): a node of an intrusive list; only its construction and destruction are written so far.
#ifndef AINSTANCEOBJ_H
#define AINSTANCEOBJ_H

#include "TNodeList.h"

struct AInstanceObj : public Toshi::TNodeList<AInstanceObj>::TNode
{
public:
    ~AInstanceObj();

public:
    AInstanceObj();

public:
    /* 0x0C */ int m_unk0C;
    /* 0x10 */ int m_unk10;

    AInstanceObj& operator=(const AInstanceObj& other);
};

#endif
