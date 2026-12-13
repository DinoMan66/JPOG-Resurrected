// AAnimRefPtr (SimJP.exe): a node of an intrusive list; only its construction and destruction are written so far.
#ifndef AANIMREFPTR_H
#define AANIMREFPTR_H

#include "TNodeList.h"

struct AAnimRefPtr : public Toshi::TNodeList<AAnimRefPtr>::TNode
{
public:
    ~AAnimRefPtr();

public:
    AAnimRefPtr();

public:
    /* 0x0C */ int m_unk0C;

    AAnimRefPtr& operator=(const AAnimRefPtr& other);
};

#endif
