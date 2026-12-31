// AWallBlockPath (SimJP.exe): a wall laid out on the block grid.
#ifndef AWALLBLOCKPATH_H
#define AWALLBLOCKPATH_H
#include "ABlockPath.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

enum eBlockDirEnum
{
};

class AWallBlockPath : public ABlockPath
{
    TOSHI_DECLARE_CLASS(AWallBlockPath)

public:
    virtual ~AWallBlockPath();

public:
    AWallBlockPath();

public:
    const Toshi::TVector2& GetMaxPos();
    const Toshi::TVector2& GetMinPos();

    static const unsigned int sm_uiWallBlockSize;

private:

    /* 0x40 */ Toshi::TVector2 m_oMinPos;
    /* 0x48 */ Toshi::TVector2 m_oMaxPos;

protected:
    virtual float SteepnessMultiplier();
public:
    virtual bool IsPositionObstructed(Toshi::TVector2 &, unsigned int, unsigned int, bool);

public:
    virtual bool IsDiagonalPositionValid(Toshi::TVector2 &);

protected:
    virtual float StraightLineDistance(Toshi::TVector2 const &, Toshi::TVector2 const &);

private:
    unsigned int GetExits(eBlockDirEnum direction);
};

#endif
