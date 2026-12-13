// AInteriorAnimatingPathData (SimJP.exe): the settings of an animated path inside a building.
#ifndef AINTERIORANIMATINGPATHDATA_H
#define AINTERIORANIMATINGPATHDATA_H
#include "TObject.h"
#include "AInteriorAnimatingPath.h"

using Toshi::TClass;
using Toshi::TObject;

class AInteriorAnimatingPathData : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AInteriorAnimatingPathData)

public:
    virtual const TClass& GetPathClass();
};

#endif
