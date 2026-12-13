// AAnimationRef (SimJP.exe): one animation in an animation list.
#ifndef AANIMATIONREF_H
#define AANIMATIONREF_H
#include "TNodeList.h"

class AAnimationRef : public Toshi::TNodeList<AAnimationRef>::TNode
{
public:
    /* 0x0C */ unsigned char m_unk0C[4];
    /* 0x10 */ unsigned int m_uiFlags;
    /* 0x14 */ unsigned int m_uiAnimationID;
};

#endif
