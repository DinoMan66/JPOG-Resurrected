// AWallBlockPath (SimJP.exe): a wall laid out on the block grid.
#ifndef AWALLBLOCKPATH_H
#define AWALLBLOCKPATH_H
#include "TObject.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

class AWallBlockPath : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AWallBlockPath)

public:
    const Toshi::TVector2& GetMaxPos();
    const Toshi::TVector2& GetMinPos();

private:
    /* 0x04 */ unsigned char m_unk04[0x3C];
    /* 0x40 */ Toshi::TVector2 m_oMinPos;
    /* 0x48 */ Toshi::TVector2 m_oMaxPos;

protected:
    virtual float SteepnessMultiplier();
};

#endif
